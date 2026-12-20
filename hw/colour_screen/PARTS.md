# Parts list: Akai S2000 colour screen + phone panel

Two ways to build it. Same firmware, same wiring ([WIRING.md](WIRING.md)), same screen. Only the antenna is different.
The S2000's case is metal, so the antenna should end up on the outside.

## Pick one ESP32

| | A: the easy one | B: the cheap one |
|---|---|---|
| **Board** | ESP32-S3 **N16R8** devkit **with an antenna socket** | ESP32-S3 **N16R8** devkit, the normal one with the antenna printed on it |
| **Search for** | `ESP32-S3-DevKitC-1U N16R8` or `ESP32-S3 N16R8 IPEX` | `ESP32-S3-DevKitC-1 N16R8` |
| **Antenna** | 2.4 GHz antenna with an IPEX / u.FL cable. It clicks on. Many sellers include one | 2.4 GHz antenna with a thin coax. You solder it to the module ([how](WIRING.md#5-antenna-on-the-back)) |
| **Price** | about $13-20 | about $6 each in a 5-pack |

Not sure? Take A.

It has to say **N16R8** (16 MB flash, 8 MB PSRAM) and have **2 rows of 22 pins**. Small "mini" and "zero" boards don't have the pins.

## Both builds also need

| Part | Search for | Price |
|---|---|---|
| **Screen**, 2.79", 142x428, SPI, 8 pins | `NV3007 2.79 142x428 8 pin` | about $3-10 |
| **Pin header 2x25**, 2.54 mm, for the empty SCSI holes (P11) | `2x25 pin header 2.54` | under $1 |
| **DuPont wires**, female to female, 10-15 cm, about 30 | `dupont female female 10cm` | $1-2 |
| **2 wires** for 5 V and GND from P21 | - | - |
| **USB-C cable**, for the first flash | - | - |

The screen must say **NV3007**. The same size with another chip will not work with this firmware. Get the module with 8 pins, not the bare glass with a flat cable.

Prices are rough, seen in December 2026, without shipping.

## You also need

- A soldering iron, and a multimeter for the checks in [WIRING.md](WIRING.md).
- Your own S2000 OS 2.0 disk, and a Gotek (or a real floppy drive) to boot Rosetta OS.

**No EPROM programmer needed.** Leave the old LCD plugged in and tuck it away inside, insulated so it can't short anything.
Only if you want the old LCD gone do you need a patched boot chip, made from a dump of your own (`tools/bootrom.py`).

## Read before you solder

- **P11 pin 26 carries about 5 V.** It must never touch an ESP pin.
- Set your own Wi-Fi password (`WIFI_PASS` in `config.h`). Without one, anyone nearby can join and flash the panel.
- One prototype exists so far, and the outside antenna has not been tested on it yet.
