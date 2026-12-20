# Headless: keep the S2000's own screen

No colour screen and no bigger cut-out. The ESP32-S3 sits inside on the same 18 SCSI wires (P11), so the phone page, pads, knobs, 303, sound
library and updates over Wi-Fi are the same. Rosetta needs no other version for it: the colour line (0.36C and up) writes to the original screen as well.

One light on the outside, on pins the colour screen would have used:

| Light | RGB LED | one plain LED |
|---|---|---|
| waiting for the Akai | blue, slow blink | slow blink |
| connected | green, off for a moment at each note from the phone | steady, the same |
| something is wrong | red, fast blink | fast blink |

Red = the Akai was there and stopped answering, it runs no Rosetta 0.36 or newer, the Wi-Fi did not start, or the panel restarted after a crash or low
voltage (first minute only). `http://<panel>/led` says which, in words. At power-on it goes red, green, blue: the light itself works.

| ESP pin | to |
|---|---|
| GPIO 13 | 330 ohm, red |
| GPIO 12 | 330 ohm, green |
| GPIO 11 | 330 ohm, blue |
| GND | the LED's long leg (common cathode) |
| GPIO 14 | or just this one: 330 ohm, a plain LED, GND |

Common anode: long leg to 3.3 V and `LED_HIGH_IS_ON 0` in `config.h`.

Build: `build.ps1 -Headless` (goes to `firmware/build_headless`).

**State: compiles, and the light's logic passes on a PC (`firmware/test/led_host.cpp`). Not run on an ESP32 or in an S2000 yet.** Notes from the MIDI IN plug do not
make it blink: the ESP only sees what the phone sends.
