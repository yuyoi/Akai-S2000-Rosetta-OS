# Wi-Fi OUT: the S2000's 8 individual outs into the DAW over Wi-Fi

> 💡 **Idea by JunksSmithWizard (yuyoi), 2026-12-28. NOT TESTED YET.** Nothing is built or measured:
> this page is the plan. Same idea as the Wi-Fi output on the SP-808 Rosetta work.
>
> **12-29: JunksSmithWizard's SP-808 Wi-Fi output WORKS on one ESP alone, no RP chip.** That is the proof this box needs no RP either. The S2000 side itself is still untested.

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

Effects on the main mix belong in the EB16 slot (J13), not here: see [ESP DSP](../esp_dsp/README.md) (a theoretical concept).

## What the chip spec says (PCM69A datasheet, Burr-Brown)
- Each word is **18 bits, two's complement, MSB first**. Bits shift in on the **rising edge of the bit clock**, and the DAC takes the last 18 bits on the **falling edge of its word clock**.
- All 4 DACs share the bit clock and the two data lines; only the word clock differs (I01, inverted I01, I23, inverted I23). So in one sample period each data line carries **4 words, one per DAC**, and each DAC grabs its own when its word clock falls. The other DAC of a pair takes its word at the opposite edge.
- From the IB-208P wiring: DL (left) <- ROUT, DR (right) <- LOUT.
- Still unknown: the bit clock speed (at least 4 x 18 x 44.1 kHz = 3.2 MHz; 4 x 24 or 4 x 32 slots would be 4.2 or 5.6 MHz) and which word clock edge feeds which out. The firmware measures both (see "The firmware tells what it sees").

## The box
- **One ESP32-S3 straight on P13, nothing else** (JunksSmithWizard's pick, 12-28). His SP-808 Wi-Fi output already runs this way on one ESP (tested 12-29), so no RP chip is needed.
- **Last resort only**: if LISTEN shows the ESP dropping frames on the S2000, an RP2350 (Pico 2) or RP2040 captures P13 with PIO and hands the words to the ESP. Not planned, not needed so far.
- **Capture**: the S3's LCD_CAM in camera mode, clocked BY the S2000: PCLK = 8BTCK (pin 18), D0 = LOUT (19), D1 = ROUT (20), D2 = I01WCK (22), D3 = I23WCK (23), D4-D7 tied to GND. DMA stores one byte per bit clock with all 4 lines in it, then the code finds each word clock's falling edge and reads the 18 bits before it. This works whatever the slot layout turns out to be, so no standard I2S format is needed.
- **5 V to 3.3 V: resistor dividers if needed** (JunksSmithWizard's pick). The ESP32-S3's pins are not 5 V tolerant, and P13 is 5 V logic. One divider per line, 5 lines: **1 k from P13, 2 k to GND, the ESP pin at the middle** (5 V -> 3.33 V). That draws 1.7 mA from each line and keeps edges fast (~7 ns with 10 pF), plenty for a few MHz. GND: P13 pin 15 or 17 to the ESP's GND. A 74LVC245 on 3.3 V does the same job if the dividers turn out marginal.
- **OPDETN (16)**: the S2000 may only send the stream when it sees an IB-208P (pin low). If the stream is silent without the board, tie 16 to GND.
- **Bandwidth**: 8 ch x 44.1 kHz x 16 bit = 5.6 Mbit/s (24-bit = 8.5). ESP32-S3 UDP does about 10-15 Mbit/s in clean air.
- **On the PC**: a small receiver that gives the DAW 8 inputs (or VBAN packets into VoiceMeeter, already a known path). Latency target 20-50 ms.

## Budget build: one ESP for the colour screen AND Wi-Fi OUT (JunksSmithWizard's idea, 12-29)
For people who'd rather not buy a second board: the colour screen's ESP32-S3 (N16R8) takes the 5 P13 lines too. It already uses 25 pins (screen 9-14, SCSI 2, 4-8, 15-18, 21, 38-42, 47, 48, BOOT 0), and 26-32 / 35-37 are its flash and PSRAM. Free for Wi-Fi OUT:
- **1, 3**: free.
- **9**: if the screen's backlight is wired straight to 3.3 V.
- **19, 20**: costs the native USB port. **43, 44**: costs the serial USB port. Keep ONE of the two for recovery; updates go over Wi-Fi (OTA with rollback already works).
- **45, 46**: boot-mode pins: never a clock on them (a live line at power-up can stop the ESP booting).
So 5 lines = 1, 3, 9 + one USB pair. Limit: that ESP also draws the screen, serves the web page and does SCSI, so capture (about 5.6 MB/s) + 7 Mbit/s Wi-Fi may be too much for it: LISTEN will show dropped frames if so. The two-ESP build stays the main plan.

## The firmware tells what it sees (and what it sends)
JunksSmithWizard's ask: no guessing. The firmware has a **LISTEN** view (its web page and USB serial) that shows what P13 really carries:
- the bit clock speed, both word clocks' rates and how far apart they are, and how many bit clocks one sample period takes;
- the slot map: where each of the 8 words sits, so which edge is which out;
- per out: a live level meter, "sound / silent", and a clip mark;
- if the decode looks wrong (words that don't line up, the clock outside 1 to 20 MHz), it says that plainly instead of sending noise.

Every Wi-Fi packet starts with a small header that says what it carries: format version, sample rate, bit depth, how many channels, **which outs have sound**, and a packet counter (so the PC sees lost packets). The PC receiver shows the same, so both ends tell you what is going over the air.

## Steps
1. Wire the dividers to P13 18 / 19 / 20 / 22 / 23 and run LISTEN with a note on an individual out: the firmware reports the bit clock rate, the slot map and which edge is which out. The scope is the cross-check. (Waits for the S2000 to be open.)
2. Capture to a buffer and dump it over USB as 8 WAVs: check the 8 outs sound right.
3. Wi-Fi + the PC receiver. Then mute/solo, sample rate follow, the phone page shows levels.
