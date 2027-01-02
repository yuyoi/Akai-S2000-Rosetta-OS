// http://192.168.4.1/wires: are the 18 SCSI wires soldered right? With the Akai on, its terminators hold every line at
// 2.85 V, so a line that reads low is an open joint. The touch test pulls one line down for a moment and sees who follows.
#pragma once
#include <WebServer.h>
#include "config.h"

namespace wires {
static bool high(int i) { return digitalRead(SCSI[i].gpio); }

// The pins are set up in scsi.h. Weak pull-down: an open wire reads 0, a good one is held up by 110 ohm. Needs to read high every time, the bus may be in use.
static uint32_t rest() {
  uint32_t seen = 0;
  for (int n = 0; n < 200; n++) { for (int i = 0; i < 18; i++) if (high(i)) seen |= 1u << i; delayMicroseconds(50); }
  return seen;
}

static const char* name(int i) { return SCSI[i].name; }

static String check(bool touch) {
  uint32_t up = rest(); int n = __builtin_popcount(up); String s;
  if (!n) return "Nothing on the SCSI wires. Is the Akai on, and is P11 soldered?";
  s = String(n) + " of 18 wires are connected.\n";
  for (int i = 0; i < 18; i++) if (!(up >> i & 1))
    s += String("OPEN: ") + name(i) + ", " + SCSI[i].colour + ", ESP pin " + SCSI[i].gpio + " to P11 hole " + SCSI[i].hole + "\n";
  if (!touch) return s;
  if (scsi::on) return s + "The SCSI drive is on: switch it off first (/scsi?off=1).\n";
  int bad = 0;
  for (int i = 0; i < 18; i++) {
    if (!(up >> i & 1) || !strcmp(name(i), "RST")) continue;       // RST would restart the Akai's SCSI chip
    for (int j = 0; j < 18; j++) if (!high(j) && (up >> j & 1)) return s + "The SCSI bus is busy right now, try the touch test again.\n";
    gpio_set_level((gpio_num_t)SCSI[i].gpio, 0);
    delayMicroseconds(10);
    bool self = !high(i); uint32_t with = 0;
    for (int j = 0; j < 18; j++) if (j != i && (up >> j & 1) && !high(j)) with |= 1u << j;
    gpio_set_level((gpio_num_t)SCSI[i].gpio, 1);
    if (!self) { s += String("STUCK HIGH: ") + name(i) + "\n"; bad++; }
    for (int j = 0; j < 18; j++) if (with >> j & 1) { s += String("TOUCHING: ") + name(i) + " and " + name(j) + "\n"; bad++; }
    delay(2);
  }
  return s + (bad ? "" : "No wires touch each other.\n");
}

static void begin(WebServer& http) {
  http.on("/wires", [&http] {
    String r = check(http.hasArg("touch")); Serial.println(r); r.replace("\n", "<br>");
    http.send(200, "text/html", "<!doctype html><meta name=viewport content='width=device-width,initial-scale=1'><title>S2000 wires</title>"
      "<body style='margin:0;padding:20px;background:#15171c;color:#e8e6e0;font:20px system-ui'><h2>SCSI wires</h2><p>" + r +
      "</p><p><a style='color:#5adc8c' href='/wires'>Check again</a></p><p><a style='color:#5adc8c' href='/wires?touch=1'>Touch test (no disk loading meanwhile)</a></p>");
  });
}
}
