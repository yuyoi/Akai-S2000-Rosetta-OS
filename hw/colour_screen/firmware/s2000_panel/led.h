// One light on the outside (headless build). An RGB LED, or a plain one: both always run, the colours say the same as the blinking.
//   waiting for the Akai   blue    slow blink
//   connected              green   steady; every note from the phone switches it off for a moment
//   something is wrong     red     fast blink (the link was there and is gone, no Rosetta on the Akai, no Wi-Fi, a crash or low voltage at the start: first minute)
// At power-on: red, green, blue, a third of a second each = the light itself works. http://.../led says it in words.
// With the colour screen there is no light (its pins are the screen's): why() only picks the error screen there.
#pragma once
#include "config.h"
#include "akai.h"

namespace led {
enum What : uint8_t { WAIT, GOOD, BAD };
static volatile uint32_t note = 0; static bool linked = false, badStart = false; static uint32_t gone = 0; static bool wifi = true;

static void put(int pin, bool on) { if (pin >= 0) digitalWrite(pin, on ^ !LED_HIGH_IS_ON); }
static const char* why() {                                            // nullptr = nothing is wrong
  if (!wifi) return "the Wi-Fi did not start";
  if (akai::state == akai::OLD_OS) return "the Akai answers, but it does not run Rosetta 0.36 or newer";
  if (linked && gone && millis() - gone > 5000) return "the Akai was there and stopped answering";
  if (badStart && millis() < 60000) return "the panel restarted after a crash or low voltage";
  return nullptr;
}
static What what() { return why() ? BAD : akai::state == akai::READY ? GOOD : WAIT; }
static void show(bool r, bool g, bool b, bool plain) { put(PIN_LED_R, r); put(PIN_LED_G, g); put(PIN_LED_B, b); put(PIN_LED_PLAIN, plain); }

static void begin() {
  if (HEADLESS) for (int p : {PIN_LED_R, PIN_LED_G, PIN_LED_B, PIN_LED_PLAIN}) if (p >= 0) { pinMode(p, OUTPUT); put(p, false); }
  auto r = esp_reset_reason(); badStart = r == ESP_RST_PANIC || r == ESP_RST_BROWNOUT || r == ESP_RST_TASK_WDT || r == ESP_RST_INT_WDT || r == ESP_RST_WDT;
}
static void poll() {                                                  // main loop
  uint32_t t = millis();
  if (akai::state != akai::AWAY) { linked = true; gone = 0; } else if (linked && !gone) gone = t | 1;
  if (!HEADLESS) return;
  static uint32_t t0 = t; uint32_t a = t - t0;
  if (a < 1000) { show(a < 333, a >= 333 && a < 666, a >= 666, true); return; }
  What w = what(); bool slow = t % 1200 < 600, fast = t % 240 < 120, dark = note && t - note < 40;
  show(w == BAD && fast, w == GOOD && !dark, w == WAIT && slow, w == BAD ? fast : w == GOOD ? !dark : slow);
}
static String words() { const char* y = why(); What w = what(); return w == BAD ? String("red, fast: ") + y : w == GOOD ? String("green: connected to the Akai") : String("blue, slow: waiting for the Akai"); }
}  // namespace led
