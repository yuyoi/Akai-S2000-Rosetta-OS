// S2000 colour screen + phone panel: pins and settings. Board: ESP32-S3-DevKitC-1 N16R8.
#pragma once
#include <Arduino.h>

// ---- headless: 1 = no colour screen, the S2000 keeps its own one, and one light outside says how it goes (led.h). build.ps1 -Headless sets it.
#ifndef HEADLESS
#define HEADLESS      0
#endif
// The light, on the pins the colour screen would use. An RGB LED with common cathode, 330 ohm in each colour, the long leg to GND ...
#define PIN_LED_R     13
#define PIN_LED_G     12
#define PIN_LED_B     11
// ... or one plain LED with 330 ohm to GND: it blinks slow = waiting, steady = connected, fast = something is wrong
#define PIN_LED_PLAIN 14
#define LED_HIGH_IS_ON 1      // 0 = common anode (the long leg to 3.3 V)

// ---- screen: NV3007 2.79" 142x428, SPI, 3.3 V
// same order as the screen's pads (SCL SDA RES DC CS BL = 14 13 12 11 10 9): a flat ribbon, nothing crosses
#define PIN_TFT_SDA   13
#define PIN_TFT_SCL   14
#define PIN_TFT_CS    10
#define PIN_TFT_DC    11
#define PIN_TFT_RST   12
#define PIN_TFT_BL    9      // -1 if BL is wired straight to 3.3 V
#define TFT_HZ        40000000    // 20000000 if the ribbon is long
#define TFT_ROTATION  1       // 1 or 3: which way up it sits in the panel
#define TFT_INVERT    false   // true if black shows as white
#define TFT_RGB       true    // false if red and blue are swapped

// The build is an ESP, the screen, an antenna and DuPont wires: no other parts, so 3.3 V signals only.
// ---- LCD tap: OFF. P9 carries 5 V, an ESP pin can't take that without a level shifter. Kept for bench tests.
#define LCD_TAP       0
#define PIN_LCD_D0    4
#define PIN_LCD_D1    5
#define PIN_LCD_D2    6
#define PIN_LCD_D3    7
#define PIN_LCD_D4    15
#define PIN_LCD_D5    16
#define PIN_LCD_D6    17
#define PIN_LCD_D7    18
#define PIN_LCD_E     8
#define PIN_LCD_RS    21
#define PIN_LCD_RW    2
#define LCD_INVERTED  1       // 1 = through CD4049 (inverting), 0 = through a non-inverting buffer

// ---- SCSI: the empty holes P11 on the main board, how Rosetta will draw on the screen (scsi_1.png, scsi_2.png).
// 2.85 V bus, open drain: an ESP pin only ever pulls a line to 0 or lets go. Never P11 hole 26 (5 V).
// DB0-7 and DBP sit on GPIO 0-31, so one register read gets the whole byte.
struct ScsiPin { const char* name; uint8_t gpio, hole; const char* colour; };
static const ScsiPin SCSI[18] = {
  {"DB0", 4, 2, "white"}, {"DB1", 5, 4, "grey"}, {"DB2", 6, 6, "purple"}, {"DB3", 7, 8, "blue"}, {"DB4", 15, 10, "green"},
  {"DB5", 16, 12, "yellow"}, {"DB6", 17, 14, "orange"}, {"DB7", 18, 16, "red"}, {"DBP", 8, 18, "brown"},
  {"ATN", 2, 32, "brown"}, {"BSY", 42, 36, "red"}, {"ACK", 41, 38, "orange"}, {"RST", 40, 40, "yellow"}, {"MSG", 39, 42, "green"},
  {"SEL", 38, 44, "blue"}, {"C/D", 48, 46, "purple"}, {"REQ", 47, 48, "grey"}, {"I/O", 21, 50, "white"}};

#define MIDI_CHANNEL  1       // 1-16, the page can change it

// ---- Wi-Fi: the ESP makes its own network, open http://192.168.4.1 on the phone
#define WIFI_NAME     "S2000"
#define WIFI_PASS     ""      // "" = open network. 8+ characters to lock it

#define PIN_BUTTON    0       // the BOOT button: next view
