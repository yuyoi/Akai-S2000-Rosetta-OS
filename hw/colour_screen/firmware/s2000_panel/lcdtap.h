// Listens to the LCD bus. One task owns core 1 and reads all the pins in one go, again and again, while everything
// else (screen, Wi-Fi, MIDI) runs on core 0. An LCD write takes the LCD ~40 us, so right after one is the safe
// moment to let core 1's interrupts in.
#pragma once
#include <Arduino.h>
#include <soc/gpio_reg.h>
#include "config.h"

namespace lcdtap {
constexpr uint32_t RING = 4096;                      // power of two
static uint32_t ring[RING];
static volatile uint32_t head = 0, tail = 0;
static volatile uint32_t writes = 0, reads = 0, lost = 0, shortest = 0xFFFFFFFF;   // shortest E pulse, in samples
constexpr uint32_t E = 1u << PIN_LCD_E, RS = 1u << PIN_LCD_RS, RW = 1u << PIN_LCD_RW;
constexpr uint32_t DATA = 1u << PIN_LCD_D0 | 1u << PIN_LCD_D1 | 1u << PIN_LCD_D2 | 1u << PIN_LCD_D3 |
                          1u << PIN_LCD_D4 | 1u << PIN_LCD_D5 | 1u << PIN_LCD_D6 | 1u << PIN_LCD_D7;
constexpr uint32_t FLIP = LCD_INVERTED ? (E | RS | RW | DATA) : 0;

static void IRAM_ATTR task(void*) {
  static uint32_t s16[16];                           // samples taken while E is high, every `every`-th one
  uint32_t n = 0, k = 0, every = 1, idle = 0;
  portDISABLE_INTERRUPTS();
  for (;;) {
    uint32_t s = REG_READ(GPIO_IN_REG) ^ FLIP;
    if (s & E) {
      if (n % every == 0) {
        if (k == 16) { for (int i = 0; i < 8; i++) s16[i] = s16[i * 2]; k = 8; every *= 2; }
        if (n % every == 0) s16[k++] = s;
      }
      if (++n < 20000) continue;                     // a real pulse is far shorter: E is stuck high, let interrupts in
      n = k = 0; every = 1; idle = 0;
      portENABLE_INTERRUPTS();
      __asm__ __volatile__("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop");
      portDISABLE_INTERRUPTS();
      continue;
    }
    // E fell. Take the middle of the pulse: D0-D7 are the CPU's own bus, they change right after E, and a CD4049 at
    // 3.3 V passes rising and falling edges with different delays, so the last samples can already be the next data.
    if (n) {
      uint32_t v = s16[k / 2];
      if (n < shortest) shortest = n;
      n = k = 0; every = 1; idle = 0;
      if (v & RW) { reads = reads + 1; continue; }   // the S2000 reading the LCD back: not ours
      uint32_t h = head;
      if (h - tail < RING) { ring[h & (RING - 1)] = v; __sync_synchronize(); head = h + 1; }
      else lost = lost + 1;
      writes = writes + 1;
    } else if (++idle < 20000) continue;             // nothing for ~1 ms: a short window here too
    idle = 0;
    portENABLE_INTERRUPTS();
    __asm__ __volatile__("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop");
    portDISABLE_INTERRUPTS();
  }
}

static bool next(bool& rs, uint8_t& d) {
  if (tail == head) return false;
  uint32_t v = ring[tail & (RING - 1)];
  __sync_synchronize();
  tail = tail + 1;
  rs = v & RS;
  static const uint8_t pin[8] = {PIN_LCD_D0, PIN_LCD_D1, PIN_LCD_D2, PIN_LCD_D3, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7};
  d = 0;
  for (int i = 0; i < 8; i++) d |= ((v >> pin[i]) & 1) << i;
  return true;
}

static void begin() {
  static_assert(PIN_LCD_D0 < 32 && PIN_LCD_D7 < 32 && PIN_LCD_E < 32 && PIN_LCD_RS < 32 && PIN_LCD_RW < 32, "GPIO 0-31 only");
  for (int p = 0; p < 32; p++)                       // pulled to "nothing on the bus" when no cable is in
    if ((E | RS | RW | DATA) >> p & 1) pinMode(p, LCD_INVERTED ? INPUT_PULLUP : INPUT_PULLDOWN);
  xTaskCreatePinnedToCore(task, "lcdtap", 2048, nullptr, 20, nullptr, 1);
}
}
