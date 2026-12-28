# Wi-Fi OUT: the S2000's 8 individual outs into the DAW over Wi-Fi

> 💡 **Idea by JunksSmithWizard (yuyoi), 2026-12-28. NOT TESTED YET.** Nothing is built or measured:
> this page is the plan. Same idea as the Wi-Fi output on the SP-808 Rosetta work.

## Where the audio is
The IB-208P outputs board gets the 8 outs as one digital stream on P13 (main board, 34-pin ribbon, see ../ib208_clone/README.md):

| P13 pin | Signal | Notes |
|---|---|---|
| 18 | 8BTCK bit clock | expect a few MHz |
| 19 / 20 | LOUT / ROUT serial data | shared by all 4 DACs |
| 22 / 23 | I01WCK / I23WCK word clocks | 44.1 kHz expected; each DAC latches on its own edge (outs 1-2 / 3-4 on 22, 5-6 / 7-8 on 23, the inverted edge = the other DAC of the pair) |
| 16 | OPDETN | the S2000 sees an IB-208P when it is low: may need grounding without the board fitted |
| 15, 17 | GND | |

The 4 DACs are PCM69A (18-bit). Only voices whose program sends them to an individual out are in this stream; the main stereo mix is not.

## The box
- **Try first: ESP32-S3** (you have them). I2S in as slave on pin 18 / 22 / 19 + a second I2S unit on 23 / 20, or the LCD_CAM parallel capture at the bit clock. 3.3 V input: the S2000 side is 5 V HC logic, so a 74LVC245 (or resistor dividers) in between.
- **Fallback: RP2040** (JunksSmithWizard's pick if the S3 can't keep up): PIO samples BCK/data/both word clocks exactly, then an ESP32 (or the S3) does the Wi-Fi over UART/SPI.
- **Bandwidth**: 8 ch x 44.1 kHz x 16 bit = 5.6 Mbit/s (24-bit = 8.5). ESP32-S3 UDP does about 10-15 Mbit/s in clean air.
- **On the PC**: a small receiver that gives the DAW 8 inputs (or VBAN packets into VoiceMeeter, already a known path). Latency target 20-50 ms.

## Steps
1. Scope P13 18 / 19 / 22 / 23 (and 16) with a note on an individual out: bit clock rate, bits per word, which edge = which out. (Waits for the S2000 to be open.)
2. Capture on the S3 to a buffer and dump it over USB: check the 8 channels sound right.
3. Wi-Fi + the PC receiver. Then mute/solo, sample rate follow, the phone page shows levels.
