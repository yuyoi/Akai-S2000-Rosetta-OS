# Colour screen + phone panel: wiring

**Status 2026-12-19: one prototype, soldered and running** (screen, SCSI, power). Partially tested: see the README.

**The whole parts list: an ESP32-S3, the screen, an antenna, DuPont wires** (his rule 12-18: anyone must be able to
install it). No level shifters, no transistors. So: only connections that are 3.3 V safe by themselves.

Source: the S2000 service manual, MAIN 1/3 schematic, and his photo of the open S2000.
Firmware: `firmware/s2000_panel` (`build.ps1`), pins in its `config.h`.

**The whole build in pictures** (same colour = same wire): the screen + power first, then the two SCSI ribbons, then where the 5 V comes from.
30 wires in all: 8 to the screen, 2 for power, 2 x 10 for SCSI. No MIDI wires: everything the phone plays goes in over SCSI.

<p align="center"><img src="../../docs/img/wiring/s2000-panel-wiring-screen-power.png" width="900" alt="Wiring: the NV3007 screen and the Akai power on the ESP32-S3, every wire in its colour"></p>

## 1. Screen: NV3007 2.79" 142x428, SPI

| screen | ESP32-S3 | colour in the drawing |
|---|---|---|
| GND | GND (bottom left pin) | black |
| VDD | 3V3 (top left pin) | white |
| SCL | 14 | grey |
| SDA | 13 | purple |
| RES | 12 | blue |
| DC | 11 | green |
| CS | 10 | yellow |
| BL | 9 | orange |

Same order on both boards, so a flat ribbon goes straight across (colours: a 10-strand rainbow ribbon without its brown and red). The 5V pin sits between 14 and GND: leave it.
Go by the names printed on the module. Wires under ~15 cm, or lower `TFT_HZ`.

## 2. Phone -> S2000: no MIDI wires

Notes, controllers, the panel keys and the DATA wheel from the phone all go in over SCSI (Akai's remote command 20h, two MIDI
messages per call, since Rosetta 0.36), the same channel MESA uses. The MIDI IN jack stays free for your own keyboard, and both
play at the same time. Older notes here showed two wires from the DIN plug (pin 4 to 3V3, pin 5 to GPIO 1): not needed, the
firmware doesn't drive that pin.

## 3. S2000 <-> ESP: the internal SCSI holes (works on the prototype)

P9 (the LCD) is 5 V: not for an ESP pin. The LCD keeps its own cable there, untouched.

**The Akai does not start without the old LCD** (seen on hw 12-19: Gotek stays at T:00.0, no MIDI; plugged back in = boots). The OS
waits for "not busy" (port 62h bit 7) before every character, with no time limit, and the bus floats without an LCD. Three ways:
leave the old LCD plugged in and hide it inside; Rosetta 0.35+ with a patched boot chip (`tools/bootrom.py`, works on hw); or a small stand-in (NOT TESTED): 2N7000 gate = P9 pin 6 (E), source =
pin 1 (GND), drain -> 1k -> pin 14 (D7), so D7 reads 0 only while the LCD is addressed. No plain pull-down: D7 is the CPU's own bus.

The SCSI bus rests at **2.85 V** (IC19, through the 110 ohm packs IB3 / IB4) and is only ever pulled to 0.

- **P11**: the 50-hole internal SCSI footprint, empty on the S2000. A 2x25 pin header goes in, DuPont wires on it.
  Even pins are signals, odd pins are GND (except 25: empty): 2-16 = DB0-DB7, 18 = DBP, 32 = ATN, 36 = BSY, 38 = ACK, 40 = RST, 42 = MSG,
  44 = SEL, 46 = C/D, 48 = REQ, 50 = I/O. **Pin 26 is TPWR, about 4-5 V: never to an ESP pin.**
- **P21**, next to it: +5V (1) and GND (2), also empty. Power for the ESP's 5V pin.
- Pins (table in `config.h`), two 10-strand ribbons, nothing crosses:
  DB0-DB7 = 4 5 6 7 15 16 17 18, DBP = 8, GND (hole 1) = top right GND. ATN 2, BSY 42, ACK 41, RST 40, MSG 39, SEL 38, C/D 48, REQ 47, I/O 21,
  GND (hole 49) = the second right GND from the bottom. Check the joints on the panel's `/wires` page.
- With P11 wired the ESP must have power whenever the Akai is on, or it drags the SCSI lines down.
- The ESP calls the S2000 (ID 6) as ID 7 and asks for the text; it can also answer as a disk, ID 5 (works on hardware: the README's status table).
- Measure before you connect the ESP: (1) multimeter on P11 pin 2, S2000 on: about 2.85 V. (2) the scope on it during a SCSI scan: never
  above ~3.3 V. (3) the ESP has to sink ~26 mA per line, its limit is ~28: with a SCSI drive that has its own
  terminator on the back it would be double, so ESP + terminated drive together is NOT OK until tested.

<p align="center"><img src="../../docs/img/wiring/s2000-panel-wiring-scsi-1.jpg" width="440" alt="SCSI ribbon 1: P11 DB0-DB7 and DBP to the ESP32-S3 left side"> <img src="../../docs/img/wiring/s2000-panel-wiring-scsi-2.jpg" width="440" alt="SCSI ribbon 2: P11 ATN, BSY, ACK, RST, MSG, SEL, C/D, REQ, I/O to the ESP32-S3 right side"></p>

## 4. Power

5 V + GND into the ESP's 5V pin, from P21. It peaks at ~400-500 mA: measure the 5 V with it running. Not together with
a PC's USB.

<p align="center"><img src="../../docs/img/wiring/s2000-panel-wiring-power.jpg" width="700" alt="P21 inside the Akai S2000: +5V and GND for the ESP32-S3"></p>

## 5. Antenna on the back

Coax straight onto the module's antenna feed, shield to the GND next to it, the trace to the board antenna cut. Hole at
one end of the IB-208 plate (the output board clone's 8 jacks share it). The INFO view shows the phone's dBm.

## 6. USB port outside (later)

A panel-mount USB-A extension from the devkit's **USB-OTG** port (GPIO 19/20, kept free), USB-OTG pad bridged.
