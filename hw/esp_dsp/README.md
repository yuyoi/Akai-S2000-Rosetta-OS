# ESP DSP: an ESP32-S3 in the S2000's effects slot (J13)

> 💡 **Idea by JunksSmithWizard (yuyoi), 2026-12-30. THEORETICAL CONCEPT, NOT TESTED.**
> Nothing is built, wired or measured. This page is what the service manual says and what is still unknown.
> Do not wire anything from it yet.

## The idea
The S2000 has a slot for Akai's optional **EB16** multi-effects board. The EB16 sits in the voice chip's own
digital effects loop, so whatever it returns ends up in the **main stereo mix**. The idea: put an ESP32-S3 in that
slot instead, running effects with Espressif's ESP-DSP library (EQ, compressor, delay, chorus, reverb...).

Don't mix up the two headers:
- **P13** (34 pins, ribbon) goes to the **IB-208P outputs board**: only the 8 individual outs. That's where
  [Wi-Fi OUT](../wifi_out/PLAN.md) listens. Effects there could only go into the Wi-Fi stream, never the main mix.
- **J13** (44 pins) is the **EB16 effects slot**. This page is about J13.

## From the service manual
`akai_s2000_s3000xl_s3200xl_eb16_ib-208p_service_manual.pdf` (Akai's, not in this repo).
PDF page 74 = "EB16 (OPTION) schematic, L603803M". The EB16's plug P1 is drawn "TO MAIN PCB J13 (S2000/S3000XL)".

### J13 / EB16 P1, 44 pins (names as drawn)
| Pin | Signal | What it is (from the drawings, to be confirmed) |
|---|---|---|
| 1 | FXP | FX present? (the board tells the main board it's fitted) |
| 2, 41, 42 | VCC | +5 V |
| 3-6, 43, 44 | GND | |
| 7 NFCS, 9 FXCS, 36 NSCS | chip selects | CPU picks the FX chip |
| 8 A4, 33-35 A1-A3 | address | CPU bus |
| 10 FXRDY, 11 FRDY | ready lines | FX chip makes the CPU wait |
| 14 RST | reset | |
| 15 IOWR, 16 IORD | I/O write / read | CPU bus |
| 17-32 | D0-D15 | 16-bit CPU data bus |
| **38 / 39** | **U1IN / U0IN** | audio **into** the board: serial words from the voice chip's effect outputs |
| **12 / 13** | **F1OUT / F0OUT** | audio **back** to the main board: the effect return |
| **37** | **USYNC** | word sync for the U / F streams |
| **40** | **MCK** | master clock (the FX chip's pin is drawn FS768M: 768 x fs = 33.9 MHz at 44.1 kHz?) |

On the main board, the voice chip (L7A1045 "DSP-A") has the matching pins: U0OUT/U1OUT out, U0IN/U1IN in, USYNC.
So the loop is voice chip -> J13 -> effects -> J13 -> voice chip -> main mix.
On the EB16, a TC74AC257 mux picks between the FX chip's outputs and the plain U inputs (a bypass).

## How an ESP could do it
- **Audio:** read U0IN/U1IN with USYNC and the clock (I2S slave or LCD_CAM capture, like Wi-Fi OUT), run the
  effect, and send the result out on F0OUT/F1OUT in step with USYNC. ESP32-S3: 240 MHz, 2 cores, 8 MB PSRAM.
- **Settings:** the ESP can't answer the S2000's CPU bus in time (the stock OS talks to the L7A1414 FX chip
  directly over D0-D15 / FXCS / FXRDY). So the ESP would NOT pretend to be an EB16. The settings would come over
  Wi-Fi from the Rosetta panel / phone page, and Rosetta would set the voice chip's effect routing itself.
- **5 V:** J13 is 5 V logic. In: resistor dividers like Wi-Fi OUT. Out: a 74HCT buffer on 5 V, because a 3.3 V
  high is too low for 5 V AC-logic inputs.

## Unknown (all of it has to be measured first)
1. The serial format on U0IN/U1IN/F0OUT/F1OUT: bit clock, word length, slot layout, and which edge.
2. Whether MCK really is 33.9 MHz, and whether an ESP32-S3 I2S slave can follow it. If not, an RP2350 (PIO)
   or a small CPLD does the clocking and the ESP does the maths.
3. Whether the voice chip sends anything to the U outputs when no EB16 is fitted (FXP / the OS's own check).
4. What the stock OS does when it finds no FX chip answering on FXCS (and if Rosetta has to hide that).
5. Whether the return replaces the dry sound or is added to it, and how many samples late it may come back.

## First steps (when the S2000 is open)
1. Scope J13 pins 37 / 38 / 39 / 40 with a note playing and an effect send up: clock rate, word sync, data.
2. Same "LISTEN" view as Wi-Fi OUT: the ESP reports what it sees before it sends anything back.
3. Only then: pass the audio straight through (F = U) and check the S2000 sounds the same. Effects come after that.
