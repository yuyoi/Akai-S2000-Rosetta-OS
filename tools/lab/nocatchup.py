"""0.38's click fix in a RUNNING 0.37C, over Wi-Fi, on and off while you listen. A restart takes it out again.
A moving tap that comes late (the OS is busy with notes) no longer catches up in one jump.
  py -3 -I tools/lab/nocatchup.py PANEL_ADDRESS state | on | off"""
import os, re, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.dirname(H))
HI = 0x4000
img = open(os.path.join(H, "..", "..", "build", "S2K_ROSETTA_037C.img"), "rb").read()[273 * 1024:][:0x3800]
m = list(re.finditer(rb"\x2E\xC6\x06(..)\x00\x1E\xB8\xA0\x3E\x8E\xD8", img, re.S)); assert len(m) == 1, "not the 0.37C I know"
AT, OLD = m[0].start(), m[0].group()[:6]                              # .now: mov byte [cs:tap_acc], 0
FREE = len(img.rstrip(b"\0")) + 2 & ~1; assert FREE + 16 <= 0x3800
CODE = OLD + bytes([0x80, 0xF9, 1, 0x76, 2, 0xB1, 1, 0xE9]) + (AT + 6 - (FREE + 16) & 0xFFFF).to_bytes(2, "little")   # cmp cl,1 / jbe / mov cl,1 / jmp back
JMP = b"\xE9" + (FREE - AT - 3 & 0xFFFF).to_bytes(2, "little")
def state(lab):
    a, c, h = lab.peek(HI, AT, 6), lab.peek(HI, FREE, 16), lab.peek(HI, 0, 6)
    if h != img[:6]: return "this S2000 does not run 0.37C"
    return "off" if a == OLD else "on" if a == JMP + OLD[3:] and c == CODE else "unknown " + a.hex()
def on(lab):
    s = state(lab)
    if s == "on": return
    assert s == "off" and lab.peek(HI, FREE, 16) == bytes(16), s
    lab.poke(HI, FREE, CODE); assert lab.peek(HI, FREE, 16) == CODE, "the patch did not arrive whole: nothing switched"
    lab.poke(HI, AT, JMP); assert state(lab) == "on", state(lab)
def off(lab):
    if state(lab) == "off": return
    assert state(lab) == "on", state(lab); lab.poke(HI, AT, OLD[:3]); lab.poke(HI, FREE, bytes(16)); assert state(lab) == "off"
if __name__ == "__main__":
    from wifilab import Wifi
    with Wifi(sys.argv[1]) as lab:
        {"on": on, "off": off}.get(sys.argv[2], lambda l: 0)(lab); print("0.38 fix:", state(lab))
