"""A SCSI disk for the emulators: the S2000's MB89352 (ports 00h-1Ch) with a drive behind it.

Used by s2k_emu.S2K(os, hd={5: Disk(image)}) and rom_emu.py (--hd IMAGE). Written from what the boot chip and the OS do
with the chip: initiator only, command / status / message bytes by hand through DREG, data by V53 DMA channel 0.
An ID with nothing on it never answers (the OS programs no selection timeout and counts its own ticks).
"""
import collections

GOOD, CHECK = 0x00, 0x02
DATA_OUT, DATA_IN, COMMAND, STATUS, MSG_IN = 0, 1, 2, 3, 7


class Disk:
    """A plain hard disk: 512-byte blocks, the commands an old sampler sends. log = [(command, first block, blocks)]"""

    def __init__(self, image, block=512, unit_attention=True, vendor=b"ROSETTA ", product=b"EMULATED DISK   "):
        self.mem, self.block, self.ua = bytearray(image), block, unit_attention
        self.vendor, self.product = vendor.ljust(8)[:8], product.ljust(16)[:16]
        self.sense, self.log, self.wrote = (0, 0), collections.Counter(), []
        self.reads = []                     # (first block, blocks) of every read

    def blocks(self):
        return len(self.mem) // self.block

    def fail(self, key, asc):
        self.sense = (key, asc)
        return CHECK, b"", 0

    def command(self, c):
        """-> status, bytes for the host, number of bytes the host has to send"""
        op = c[0]
        self.log[op] += 1
        if self.ua and op not in (0x03, 0x12):       # power on / bus reset: the first real command is told so
            self.ua = False
            return self.fail(6, 0x29)
        if op == 0x03:                               # REQUEST SENSE
            key, asc = self.sense
            self.sense = (0, 0)
            return GOOD, (bytes([0x70, 0, key, 0, 0, 0, 0, 10, 0, 0, 0, 0, asc]) + bytes(5))[:c[4] or 4], 0
        if op == 0x12:                               # INQUIRY
            return GOOD, (bytes([0, 0, 2, 2, 31, 0, 0, 0]) + self.vendor + self.product + b"1.0 ")[:c[4]], 0
        if op == 0x25:                               # READ CAPACITY
            return GOOD, (self.blocks() - 1).to_bytes(4, "big") + self.block.to_bytes(4, "big"), 0
        if op == 0x1A:                               # MODE SENSE(6): header + block descriptor only
            d = bytes([11, 0, 0, 8, 0]) + self.blocks().to_bytes(3, "big") + b"\0" + self.block.to_bytes(3, "big")
            return GOOD, d[:c[4]], 0
        if op == 0x15:                               # MODE SELECT(6)
            return GOOD, b"", c[4]
        if op in (0x08, 0x0A, 0x28, 0x2A):           # READ / WRITE, 6 and 10 bytes
            if op < 0x20:
                at, n = (c[1] & 0x1F) << 16 | c[2] << 8 | c[3], c[4] or 256
            else:
                at, n = int.from_bytes(c[2:6], "big"), int.from_bytes(c[7:9], "big")
            if at + n > self.blocks():
                return self.fail(5, 0x21)
            if op in (0x0A, 0x2A):
                self.at = at
                self.wrote.append((at, n))
                return GOOD, b"", n * self.block
            self.reads.append((at, n))
            return GOOD, bytes(self.mem[at * self.block:(at + n) * self.block]), 0
        if op in (0x00, 0x01, 0x04, 0x0B, 0x1B, 0x1E, 0x2B, 0x2F, 0x35):   # ready / rezero / format / seek / start / lock / verify
            return GOOD, b"", 0
        return self.fail(5, 0x20)

    def store(self, data):
        self.mem[self.at * self.block:self.at * self.block + len(data)] = data


class SPC:
    def __init__(self, emu, disks):
        self.emu, self.disks = emu, disks
        self.reg = {}
        self.trace = None                            # a list: every command goes in as (id, cdb, status)
        self.free()
        self.ints = 0
        self.own = 7

    def free(self):
        self.disk = self.phase = self.xfer = None
        self.cdb, self.status, self.data, self.want, self.got = b"", 0, b"", 0, b""
        self.dreg = []

    def tc(self):
        return self.reg.get(12, 0) << 16 | self.reg.get(13, 0) << 8 | self.reg.get(14, 0)

    def set_tc(self, n):
        self.reg[12], self.reg[13], self.reg[14] = n >> 16 & 255, n >> 8 & 255, n & 255

    # ---- the CPU's side
    def read(self, port):
        r = port >> 1
        if r == 0:
            return 1 << self.own
        if r == 4:
            return self.ints
        if r == 5:                                   # PSNS: REQ, BSY and the phase lines
            return 0 if self.disk is None else 0x88 | (self.phase or 0)
        if r == 6:                                   # SSTS: INIT, SPC busy, transfer running, TC = 0, DREG empty
            return ((0x80 if self.disk is not None else 0) | (0x30 if self.xfer else 0) | (0x04 if self.tc() == 0 else 0)
                    | (0 if self.dreg else 0x01))
        if r == 10:                                  # DREG
            v = self.dreg.pop(0) if self.dreg else 0xFF
            if self.xfer in (STATUS, MSG_IN) and not self.dreg:
                self.phase, self.xfer = MSG_IN if self.xfer == STATUS else MSG_IN, None
                self.done = True
                self.ints |= 0x10
            return v
        if r in (3, 7, 9):
            return 0
        return self.reg.get(r, 0)

    def write(self, port, v):
        r = port >> 1
        self.reg[r] = v
        if r == 0:
            self.own = v & 7
        elif r == 1:
            if v & 0x80:
                self.free()
                self.ints = 0
        elif r == 2:
            self.go(v)
        elif r == 4:
            self.ints &= ~v & 0xFF
        elif r == 10 and self.xfer == COMMAND:
            self.cdb += bytes([v])
            self.set_tc(self.tc() - 1)
            if self.tc() == 0:
                self.run()

    def go(self, v):
        """SCMD"""
        if v & 0x10:                                 # RST on the bus
            self.free()
            for d in self.disks.values():
                d.sense = (0, 0)
        op = v >> 5
        if op == 1:                                  # select the ID in TEMP
            ids = [i for i in range(8) if self.reg.get(11, 0) >> i & 1 and i != self.own]
            if len(ids) == 1 and ids[0] in self.disks:
                self.free()
                self.id, self.disk, self.phase = ids[0], self.disks[ids[0]], COMMAND
                self.ints |= 0x10
        elif op == 4 and self.disk is not None:      # transfer
            want = self.reg.get(8, 0) & 7
            if want != self.phase:
                self.ints |= 0x08                    # the drive is in another phase: service required
            elif want == COMMAND:
                self.cdb, self.xfer = b"", COMMAND
            elif want in (STATUS, MSG_IN):
                self.dreg, self.xfer, self.done = [self.status if want == STATUS else 0], want, False
                self.set_tc(0)
            else:
                self.dma(want)
        elif op == 6 and self.disk is not None and self.phase == MSG_IN and self.reg.get(8, 0) & 7 == MSG_IN:
            self.free()                              # ACK of the last message byte: the drive lets go of the bus
            self.ints |= 0x20

    # ---- the drive's side
    def run(self):
        self.xfer = None
        self.status, self.data, self.want = self.disk.command(self.cdb)
        if self.trace is not None:
            self.trace.append((self.id, self.cdb.hex(), self.status))
        self.got = b""
        self.phase = DATA_IN if self.data else DATA_OUT if self.want else STATUS
        self.ints |= 0x10

    def dma(self, want):
        d, n = self.emu.dma.get(0, {}), self.tc()
        at = ((d.get("hi", 0) & 0x0F) << 16) | (d.get("lo", 0) & 0xFFFF)
        assert n <= (d.get("n", 0) & 0xFFFF) + 1, f"SCSI transfer of {n} bytes, DMA set for {(d.get('n', 0) & 0xFFFF) + 1}"
        if want == DATA_IN:
            part, self.data = self.data[:n], self.data[n:]
            self.emu.mu.mem_write(at, part)
            left = len(self.data)
        else:
            part = bytes(self.emu.mu.mem_read(at, min(n, self.want - len(self.got))))
            self.got += part
            left = self.want - len(self.got)
            if not left and self.cdb[0] in (0x0A, 0x2A):
                self.disk.store(self.got)
        d["lo"], d["n"] = (d.get("lo", 0) + len(part)) & 0xFFFF, (d.get("n", 0) - len(part)) & 0xFFFF
        self.set_tc(n - len(part))
        if not left:
            self.phase = STATUS
        self.ints |= 0x10 if len(part) == n else 0x08
