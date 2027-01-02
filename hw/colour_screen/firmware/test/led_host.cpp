// The outside light of the headless build (s2000_panel/led.h) on a PC: what does it show in each state?
// led_body.h = led.h without its #include lines:  grep -v '^#include "\|^#pragma once' s2000_panel/led.h > led_body.h ; g++ -std=c++17 -static -DHEADLESS=1 -I. test/led_host.cpp
#include <cstdint>
#include <cstdio>
#include <string>
struct String : std::string { String(const char* s = "") : std::string(s) {} String operator+(const char* o) const { String r = *this; r.append(o); return r; } };
static uint32_t now = 0; static int pin[64]; static int reason = 1;
static uint32_t millis() { return now; }
static void pinMode(int, int) {} static void digitalWrite(int p, int v) { pin[p] = v; }
#define OUTPUT 1
enum { ESP_RST_POWERON = 1, ESP_RST_PANIC, ESP_RST_BROWNOUT, ESP_RST_TASK_WDT, ESP_RST_INT_WDT, ESP_RST_WDT };
static int esp_reset_reason() { return reason; }
namespace akai { enum State : uint8_t { AWAY, OLD_OS, READY }; static volatile State state = AWAY; }
#define PIN_LED_R 13
#define PIN_LED_G 12
#define PIN_LED_B 11
#define PIN_LED_PLAIN 14
#define LED_HIGH_IS_ON 1
#include "led_body.h"
static int bad = 0;
static void is(const char* what, int r, int g, int b, int flips) {        // over 2.4 s: which colours were on at all, how often the plain one changed
  int on[3] = {}, n = 0, was = pin[14];
  for (uint32_t e = now + 2400; now < e; now += 2) { led::poll(); on[0] |= pin[13]; on[1] |= pin[12]; on[2] |= pin[11]; n += pin[14] != was; was = pin[14]; if (pin[13] + pin[12] + pin[11] > 1) bad++; }
  bool ok = on[0] == r && on[1] == g && on[2] == b && n >= flips - 1 && n <= flips + 1; bad += !ok;
  printf("%-34s red %d green %d blue %d, plain changes %2d | %s | %s\n", what, on[0], on[1], on[2], n, led::words().c_str(), ok ? "ok" : "WRONG");
}
int main() {
  led::begin(); int c = 0; for (; now < 1000; now++) { led::poll(); c |= pin[13] | pin[12] << 1 | pin[11] << 2; } printf("lamp test: all three colours %s\n", c == 7 ? "ok" : "WRONG"); bad += c != 7;
  is("waiting", 0, 0, 1, 4); akai::state = akai::READY; is("connected", 0, 1, 0, 0); led::note = now; is("one note", 0, 1, 0, 2);
  akai::state = akai::AWAY; for (uint32_t e = now + 4000; now < e; now += 2) led::poll(); printf("gone for 4 s: %s\n", led::words().c_str()); now += 2000; is("gone for longer", 1, 0, 0, 20);
  akai::state = akai::READY; is("back", 0, 1, 0, 0); akai::state = akai::OLD_OS; is("no Rosetta on the Akai", 1, 0, 0, 20); akai::state = akai::READY; led::wifi = false; is("no Wi-Fi", 1, 0, 0, 20);
  led::wifi = true; led::badStart = true; now = 5000; is("started after a crash", 1, 0, 0, 20); now = 61000; is("... a minute later", 0, 1, 0, 0);
  printf("%s\n", bad ? "FAILED" : "ALL OK"); return bad != 0;
}
