// The house router, next to the panel's own network. Logins live in the ESP's settings memory, never in the code.
// Set over USB serial: home<TAB>1 or 2<TAB>name<TAB>password   ("home<TAB>clear" forgets both)
#pragma once
#include <WiFi.h>
#include <ESPmDNS.h>
#include <Preferences.h>

namespace home {
static String ssid[2], pass[2]; static int at = 0, tried = 0;
static bool up = false, trying = false; static uint32_t since = 0;

static void load() {
  Preferences p; p.begin("home", true);
  for (int i = 0; i < 2; i++) { ssid[i] = p.getString(i ? "s1" : "s0", ""); pass[i] = p.getString(i ? "p1" : "p0", ""); }
  p.end();
}
static bool any() { return ssid[0].length() || ssid[1].length(); }
static void connect() {
  if (!ssid[at].length()) at ^= 1;
  trying = true; since = millis(); tried++;
  WiFi.begin(ssid[at].c_str(), pass[at].c_str());
}
static void begin() {                                // after softAP
  WiFi.setAutoReconnect(false);                      // its endless scanning would make the phone's notes stutter
  if (any()) connect();
}
static String address() { return up ? WiFi.localIP().toString() : String(""); }

static void poll(bool phoneOn) {
  if (!any()) return;
  bool now = WiFi.status() == WL_CONNECTED;
  if (now && !up) {
    up = true; trying = false; tried = 0;
    MDNS.end(); MDNS.begin("s2000"); MDNS.addService("http", "tcp", 80);
    Serial.println("home: connected, http://" + address() + "  http://s2000.local");
  }
  if (!now && up) { up = false; trying = false; since = millis(); Serial.println("home: lost"); }
  if (!now && trying && millis() - since > 12000) {
    Serial.printf("home: network %d did not answer (status %d)\n", at + 1, (int)WiFi.status());
    WiFi.disconnect(false); trying = false; since = millis();
    if (tried < 2) { at ^= 1; connect(); }
  }
  if (!now && !trying && millis() - since > 60000 && !phoneOn) { tried = 0; at = 0; connect(); }
}

static void serial() {
  static String line;
  while (Serial.available()) {
    char c = Serial.read();
    if (c != '\n') { if (c != '\r' && line.length() < 160) line += c; continue; }
    if (line.startsWith("home\t")) {
      Preferences p; p.begin("home", false);
      int a = line.indexOf('\t', 5), b = a < 0 ? -1 : line.indexOf('\t', a + 1);
      if (line == "home\tclear") { p.clear(); Serial.println("home: forgotten"); }
      else if (b > 0 && (line[5] == '1' || line[5] == '2')) {
        bool two = line[5] == '2';
        p.putString(two ? "s1" : "s0", line.substring(a + 1, b)); p.putString(two ? "p1" : "p0", line.substring(b + 1));
        Serial.printf("home: network %d saved\n", two ? 2 : 1);
      } else Serial.println("home: not understood");
      p.end(); load(); up = false; tried = 0; at = 0; WiFi.disconnect(false); if (any()) connect();
    }
    line = "";
  }
}
}
