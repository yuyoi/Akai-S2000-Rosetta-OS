"""A little more of the sound chip for the emulator, so notes keep sounding: the OS reads back a voice's position (reg 0), its level (reg 3) and its
cutoff (reg 5). Without this they echo the last port write and the OS ends every note after ~0.15 s. Import it before the emulator is started;
set livechip.ON = True once the OS is up (its start-up test reads the chip too).
Here a voice stays at the start of its sample, and levels and cutoffs are at their targets at once."""
import s2k_emu as E
ON = False
_i, _o = E.S2K._in, E.S2K._out
def _out(self, uc, port, size, value, ud):
    r = self.__dict__.setdefault("chip", {})
    if port == 0x80: self.chipsel = value & 0xFFFF
    elif port in (0x82, 0x84, 0x86): r[getattr(self, "chipsel", 0), port] = value & 0xFFFF
    return _o(self, uc, port, size, value, ud)
def _in(self, uc, port, size, ud):
    s = getattr(self, "chipsel", 0); g, v = s >> 8, s & 0xFF
    if ON and v < 32 and port in (0x82, 0x84, 0x86):
        r = self.__dict__.setdefault("chip", {})
        if g == 0: return 0
        if g == 3 and port == 0x84: return r.get((0x400 | v, 0x84), 0) >> 1
        if g == 5 and port == 0x84: return (r.get((0x600 | v, 0x84), 0) & 0x7FF0) >> 1
    return _i(self, uc, port, size, ud)
E.S2K._in, E.S2K._out = _in, _out
