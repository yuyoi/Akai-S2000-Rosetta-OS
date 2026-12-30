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
| **12 / 13** | **F1OUT / F0OUT** | audio **into** the board (the effect send): main board -> the FX chip's SD1IN / SD0IN |
| **38 / 39** | **U1IN / U0IN** | audio **back** to the main board (the effect return): the FX chip's SD1OUT / SD0OUT -> the voice chip's U1IN / U0IN |
| **37** | **USYNC** | word sync for the U / F streams |
| **40** | **MCK** | master clock (the FX chip's pin is drawn FS768M: 768 x fs = 33.9 MHz at 44.1 kHz?) |

The names are the voice chip's (L7A1045 "DSP-A"): its U0OUT/U1OUT go out through an AC244 buffer as F0OUT/F1OUT,
and its U0IN/U1IN take the return. So the loop is voice chip -> F -> effects -> U -> voice chip -> main mix.
On the EB16, a TC74AC257 mux picks what goes back on U0IN/U1IN: the FX chip's outputs, or F0OUT/F1OUT straight
through (a bypass).

## How an ESP could do it
- **Audio:** read F0OUT/F1OUT with USYNC and a bit clock (I2S slave), run the effect, and send the result back
  on U0IN/U1IN in step with USYNC. ESP32-S3: 240 MHz, 2 cores, 8 MB PSRAM.
- **Settings:** the ESP can't answer the S2000's CPU bus in time (the stock OS talks to the L7A1414 FX chip
  directly over D0-D15 / FXCS / FXRDY). So the ESP would NOT pretend to be an EB16. The settings would come over
  Wi-Fi from the Rosetta panel / phone page, and Rosetta would set the voice chip's effect routing itself.
- **5 V:** J13 is 5 V logic. In: resistor dividers like Wi-Fi OUT. Out: a 74HCT buffer on 5 V, because a 3.3 V
  high is too low for 5 V AC-logic inputs.

## Unknown (all of it has to be measured first)
1. The serial format on F0OUT/F1OUT/U0IN/U1IN: bit clock, word length, slot layout, and which edge. J13 has no
   bit clock pin (only MCK and USYNC): the circuit below borrows P13 pin 18 (8BTCK), a guess to be checked.
2. Whether MCK really is 33.9 MHz, and whether an ESP32-S3 I2S slave can follow it. If not, an RP2350 (PIO)
   or a small CPLD does the clocking and the ESP does the maths.
3. Whether the voice chip sends anything on F0OUT/F1OUT when no EB16 is fitted (FXP / the OS's own check).
4. What the stock OS does when it finds no FX chip answering on FXCS (and if Rosetta has to hide that).
5. Whether the return replaces the dry sound or is added to it, and how many samples late it may come back.

## First steps (when the S2000 is open)
1. Scope J13 pins 12 / 13 / 37 / 40 and P13 pin 18 with a note playing and an effect send up: clock rate, word
   sync, data, and whether 8BTCK clocks the F lines too.
2. Same "LISTEN" view as Wi-Fi OUT: the ESP reports what it sees before it sends anything back.
3. Only then: pass the audio straight through (F = U) and check the S2000 sounds the same. Effects come after that.

## Circuit (theory, through-hole)
One ESP32-S3 N16R8 DevKitC-1 and a small perfboard: 4 dividers (4 x 1k + 4 x 2k) and 2 x 47R. No chips.

- **In, 5 V -> 3.3 V:** a 1k from the Akai line, a 2k to GND, the ESP pin in the middle (3.33 V).
  - J13 13 F0OUT -> GPIO 4. J13 12 F1OUT -> GPIO 5. J13 37 USYNC -> GPIO 6. P13 18 8BTCK -> GPIO 7.
- **Out: no level shifter.** GPIO 15 -> 47R -> J13 39 U0IN. GPIO 16 -> 47R -> J13 38 U1IN.
  The manual's pin table shows U0IN/U1IN go straight into the voice chip (L7A1045 pins 108/109), but gives no
  thresholds. A 5 V CMOS input is only promised to see a high from 3.5 V; most switch near 2.5 V, so 3.3 V will very
  likely do, with a small margin. It can't hurt the chip. While the ESP boots its pins float, the same as an empty
  slot. **Plan B**, only if the pass-through test crackles: a 74HCT125 on +5 V between GPIO 15/16 and the 47Rs.
- **Power:** J13 2 (+5 V) -> ESP 5V, J13 3 (GND) -> ESP GND, 470uF at the ESP. Wi-Fi peaks are ~0.5 A: check the
  Akai's 5 V can spare it (an EB16 draws a few hundred mA too).
- Both I2S units of the S3 as slaves on the same bit clock and USYNC: I2S0 = F0 in / U0 out, I2S1 = F1 in / U1 out.

## The numbers
| | |
|---|---|
| fs | 44.1 kHz |
| MCK (FX chip pin "FS768M") | 768 fs = 33.87 MHz |
| 8BTCK, if it is MCK / 8 | 96 fs = 4.23 MHz, bit 236 ns |
| 1k/2k divider into ~10 pF | 3.33 V high (ESP needs 2.48), 1.7 mA, tau 6.7 ns: 4.23 MHz is fine (17 tau per half bit). At 33.9 MHz only 89 %: MCK would need 330/680 |
| Out, straight | 3.3 V high into a 5 V input: promised high is 3.5 V, typical switch point ~2.5 V |
| ESP time | 240 MHz / 44.1 kHz = 5,442 cycles per sample frame on the free core |
| Delay memory | ~2.3 s mono in SRAM (float), ~91 s mono in the 8 MB PSRAM (16-bit) |
| Latency | 32-sample DMA blocks: in 0.73 + out 0.73 + work = ~2.2 ms, fixed |
| Data | 4.23 Mbit/s per line: easy for DMA |
