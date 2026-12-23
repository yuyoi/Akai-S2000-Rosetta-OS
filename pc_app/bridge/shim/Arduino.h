// Rosetta PC: just enough of Arduino for the colour panel's own code to build on a PC (Windows XP .. 11, Linux).
// Threads, locks and clocks are plain Win32 (nothing newer than XP) or POSIX: no std::thread, no std::mutex.
#pragma once
#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include <winsock2.h>
#include <windows.h>
#undef IN                     // windef.h makes these empty words; the panel code uses them as names
#undef OUT
#undef OPTIONAL
#else
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <string>

#define PROGMEM
#define F(s) (s)
#define FPSTR(s) ((const char*)(s))

// ---- clocks ----
static inline int64_t pcMicros() {
#ifdef _WIN32
  static LARGE_INTEGER f, t0; LARGE_INTEGER n;
  if (!f.QuadPart) { QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0); }
  QueryPerformanceCounter(&n);
  return (int64_t)((n.QuadPart - t0.QuadPart) * 1000000.0 / f.QuadPart);
#else
  static int64_t t0 = 0; struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  int64_t u = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000; if (!t0) t0 = u; return u - t0;
#endif
}
static inline uint32_t millis() { return (uint32_t)(pcMicros() / 1000); }
static inline uint32_t micros() { return (uint32_t)pcMicros(); }
static inline void pcSleepMs(uint32_t ms) {
#ifdef _WIN32
  Sleep(ms);
#else
  usleep(ms * 1000);
#endif
}
static inline void delay(uint32_t ms) { pcSleepMs(ms); }
static inline void delayMicroseconds(uint32_t us) { int64_t t = pcMicros() + us; while (pcMicros() < t) {} }
static inline void yield() { pcSleepMs(0); }

template <class T, class L, class H> static inline T constrain(T x, L lo, H hi) { return x < (T)lo ? (T)lo : x > (T)hi ? (T)hi : x; }
#ifndef min
template <class A, class B> static inline A min(A a, B b) { return a < (A)b ? a : (A)b; }
template <class A, class B> static inline A max(A a, B b) { return a > (A)b ? a : (A)b; }
#endif

// ---- String ----
class String {
  std::string s;
 public:
  String() {}
  String(const char* c) : s(c ? c : "") {}
  String(const std::string& c) : s(c) {}
  String(char c) : s(1, c) {}
  String(const char* c, size_t n) : s(c, n) {}
  String(unsigned char v) : s(std::to_string((unsigned)v)) {}
  String(int v) : s(std::to_string(v)) {}
  String(unsigned v) : s(std::to_string(v)) {}
  String(long v) : s(std::to_string(v)) {}
  String(unsigned long v) : s(std::to_string(v)) {}
  String(long long v) : s(std::to_string(v)) {}
  String(unsigned long long v) : s(std::to_string(v)) {}
  String(double v, int d = 2) { char b[48]; snprintf(b, sizeof b, "%.*f", d, v); s = b; }
  String(float v, int d = 2) { char b[48]; snprintf(b, sizeof b, "%.*f", d, (double)v); s = b; }
  const char* c_str() const { return s.c_str(); }
  unsigned length() const { return (unsigned)s.size(); }
  bool isEmpty() const { return s.empty(); }
  void reserve(unsigned n) { s.reserve(n); }
  long toInt() const { return atol(s.c_str()); }
  float toFloat() const { return (float)atof(s.c_str()); }
  char operator[](unsigned i) const { return i < s.size() ? s[i] : 0; }
  char charAt(unsigned i) const { return (*this)[i]; }
  String substring(unsigned a) const { return a < s.size() ? String(s.substr(a)) : String(); }
  String substring(unsigned a, unsigned b) const { return a < s.size() && b > a ? String(s.substr(a, b - a)) : String(); }
  int indexOf(char c, unsigned from = 0) const { size_t p = s.find(c, from); return p == std::string::npos ? -1 : (int)p; }
  int indexOf(const String& t, unsigned from = 0) const { size_t p = s.find(t.s, from); return p == std::string::npos ? -1 : (int)p; }
  bool startsWith(const String& t) const { return s.compare(0, t.s.size(), t.s) == 0; }
  bool endsWith(const String& t) const { return s.size() >= t.s.size() && s.compare(s.size() - t.s.size(), t.s.size(), t.s) == 0; }
  void replace(const String& a, const String& b) {
    if (a.s.empty()) return; size_t p = 0;
    while ((p = s.find(a.s, p)) != std::string::npos) { s.replace(p, a.s.size(), b.s); p += b.s.size(); }
  }
  void trim() { size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n"); s = a == std::string::npos ? "" : s.substr(a, b - a + 1); }
  void toLowerCase() { for (auto& c : s) if (c >= 'A' && c <= 'Z') c += 32; }
  void toUpperCase() { for (auto& c : s) if (c >= 'a' && c <= 'z') c -= 32; }
  String& operator+=(const String& o) { s += o.s; return *this; }
  String& operator+=(const char* o) { s += o ? o : ""; return *this; }
  String& operator+=(char c) { s += c; return *this; }
  String& operator+=(int v) { s += std::to_string(v); return *this; }
  String& operator+=(unsigned v) { s += std::to_string(v); return *this; }
  String& operator+=(long v) { s += std::to_string(v); return *this; }
  String& operator+=(unsigned long v) { s += std::to_string(v); return *this; }
  bool concat(const String& o) { s += o.s; return true; }
  bool operator==(const String& o) const { return s == o.s; }
  bool operator==(const char* o) const { return s == (o ? o : ""); }
  bool operator!=(const String& o) const { return s != o.s; }
  bool operator!=(const char* o) const { return !(*this == o); }
  bool operator<(const String& o) const { return s < o.s; }
  const std::string& str() const { return s; }
  friend String operator+(String a, const String& b) { a += b; return a; }
  friend String operator+(String a, const char* b) { a += b; return a; }
  friend String operator+(const char* a, const String& b) { String r(a); r += b; return r; }
  friend String operator+(String a, char b) { a += b; return a; }
  friend String operator+(String a, int b) { a += b; return a; }
  friend String operator+(String a, unsigned b) { a += b; return a; }
  friend String operator+(String a, long b) { a += b; return a; }
  friend String operator+(String a, unsigned long b) { a += b; return a; }
};

// ---- Serial: the console ----
struct PcSerial {
  void begin(unsigned long) {}
  void printf(const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); fflush(stdout); }
  void println(const String& s = String()) { puts(s.c_str()); fflush(stdout); }
  void print(const String& s) { fputs(s.c_str(), stdout); fflush(stdout); }
};
static PcSerial Serial;

#include "freertos_pc.h"
