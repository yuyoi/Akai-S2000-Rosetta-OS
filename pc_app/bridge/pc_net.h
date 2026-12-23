// Rosetta PC: the web server and the websocket server the panel's pages talk to, on a PC.
// select() and blocking sockets only (Winsock 2 on XP and up, or POSIX). One thread for each server; the websocket's news is
// handed to loop() the way the ESP's WebSockets library does it, so the panel code sees the same events in the same thread.
#pragma once
#include "Arduino.h"
#include <functional>
#include <vector>
#include <deque>
#ifdef _WIN32
typedef int socklen_t;
#define CLOSESOCK closesocket
#else
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
typedef int SOCKET;
#define INVALID_SOCKET (-1)
#define CLOSESOCK close
#endif

static inline void netStart() {
#ifdef _WIN32
  static int up = 0; if (!up) { WSADATA w; WSAStartup(MAKEWORD(2, 0), &w); up = 1; }
#else
  signal(SIGPIPE, SIG_IGN);
#endif
}
static inline SOCKET netListen(int port, bool anyone) {
  netStart();
  SOCKET s = socket(AF_INET, SOCK_STREAM, 0); if (s == INVALID_SOCKET) return s;
  int one = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, sizeof one);
  sockaddr_in a; memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port);
  a.sin_addr.s_addr = htonl(anyone ? INADDR_ANY : INADDR_LOOPBACK);
  if (bind(s, (sockaddr*)&a, sizeof a) || listen(s, 8)) { CLOSESOCK(s); return INVALID_SOCKET; }
  return s;
}
static inline bool sendAll(SOCKET s, const char* p, size_t n) {
  while (n) { int k = send(s, p, (int)(n > 65536 ? 65536 : n), 0); if (k <= 0) return false; p += k; n -= (size_t)k; }
  return true;
}
static inline bool canWrite(SOCKET s) {
  fd_set w; FD_ZERO(&w); FD_SET(s, &w); timeval no = {0, 0};
  return select((int)s + 1, NULL, &w, NULL, &no) > 0;
}

// =================================== HTTP ===================================
enum HTTPMethod { HTTP_ANY, HTTP_GET, HTTP_POST };

class WebServer {
  struct Route { std::string path; HTTPMethod m; std::function<void()> fn; };
  std::vector<Route> routes; std::function<void()> missing;
  SOCKET ls = INVALID_SOCKET, c = INVALID_SOCKET; int port; bool anyone = false;
  std::string method, path, body; std::vector<std::pair<std::string, std::string>> args, heads, outHeads;
  long clen = -1; bool sentHead = false;
  static std::string decode(const std::string& s) {
    std::string o; for (size_t i = 0; i < s.size(); i++) {
      if (s[i] == '+') o += ' ';
      else if (s[i] == '%' && i + 2 < s.size()) { o += (char)strtol(s.substr(i + 1, 2).c_str(), NULL, 16); i += 2; }
      else o += s[i];
    } return o;
  }
  void parseArgs(const std::string& q) {
    size_t a = 0; while (a < q.size()) {
      size_t e = q.find('&', a); if (e == std::string::npos) e = q.size();
      std::string kv = q.substr(a, e - a); size_t eq = kv.find('=');
      if (!kv.empty()) args.push_back({decode(kv.substr(0, eq)), eq == std::string::npos ? "" : decode(kv.substr(eq + 1))});
      a = e + 1;
    }
  }
 public:
  WebServer(int p) : port(p) {}
  void listenAnyone(bool a) { anyone = a; }
  int portNo() const { return port; }
  void on(const char* p, std::function<void()> f) { routes.push_back({p, HTTP_ANY, f}); }
  void on(const char* p, HTTPMethod m, std::function<void()> f) { routes.push_back({p, m, f}); }
  void onNotFound(std::function<void()> f) { missing = f; }
  bool begin() { ls = netListen(port, anyone); return ls != INVALID_SOCKET; }
  String arg(const char* n) const { for (auto& a : args) if (a.first == n) return String(a.second); if (!strcmp(n, "plain")) return String(body); return String(); }
  String arg(const String& n) const { return arg(n.c_str()); }
  bool hasArg(const char* n) const { for (auto& a : args) if (a.first == n) return true; return !strcmp(n, "plain") && !body.empty(); }
  String header(const char* n) const { for (auto& h : heads) if (!strcasecmp(h.first.c_str(), n)) return String(h.second); return String(); }
  String uri() const { return String(path); }
  void sendHeader(const char* k, const String& v) { outHeads.push_back({k, v.str()}); }
  void setContentLength(size_t n) { clen = (long)n; }
  void send(int code, const char* type, const String& b) { send(code, type, b.c_str(), b.length()); }
  void send(int code, const char* type, const char* b) { send(code, type, b, strlen(b)); }
  void send_P(int code, const char* type, const char* b) { send(code, type, b, strlen(b)); }
  void send(int code, const char* type, const char* b, size_t n) {
    std::string h = "HTTP/1.0 " + std::to_string(code) + (code == 200 ? " OK" : code == 302 ? " Found" : " Error") + "\r\nContent-Type: " + type + "\r\n";
    for (auto& o : outHeads) h += o.first + ": " + o.second + "\r\n";
    h += "Content-Length: " + std::to_string(clen >= 0 ? (size_t)clen : n) + "\r\nConnection: close\r\nAccess-Control-Allow-Origin: *\r\n\r\n";
    sendAll(c, h.data(), h.size()); if (n) sendAll(c, b, n); sentHead = true;
  }
  void sendContent(const char* b, size_t n) { sendAll(c, b, n); }
  void handleClient() {                                  // one request (blocks up to 50 ms waiting for one)
    if (ls == INVALID_SOCKET) { pcSleepMs(50); return; }
    fd_set r; FD_ZERO(&r); FD_SET(ls, &r); timeval t = {0, 50000};
    if (select((int)ls + 1, &r, NULL, NULL, &t) <= 0) return;
    c = accept(ls, NULL, NULL); if (c == INVALID_SOCKET) return;
    { int one = 1; setsockopt(c, IPPROTO_TCP, TCP_NODELAY, (const char*)&one, sizeof one); }
#ifdef _WIN32
    { DWORD to = 5000; setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to); }
#else
    { timeval to = {5, 0}; setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to); }
#endif
    std::string in; char buf[4096]; size_t he;
    while ((he = in.find("\r\n\r\n")) == std::string::npos && in.size() < 65536) { int k = recv(c, buf, sizeof buf, 0); if (k <= 0) break; in.append(buf, (size_t)k); }
    if (he == std::string::npos) { CLOSESOCK(c); return; }
    args.clear(); heads.clear(); outHeads.clear(); body.clear(); clen = -1; sentHead = false;
    size_t e1 = in.find("\r\n"), sp1 = in.find(' '), sp2 = in.find(' ', sp1 + 1);
    method = in.substr(0, sp1); std::string target = in.substr(sp1 + 1, sp2 - sp1 - 1);
    size_t qm = target.find('?'); path = target.substr(0, qm); if (qm != std::string::npos) parseArgs(target.substr(qm + 1));
    for (size_t a = e1 + 2; a < he;) { size_t e = in.find("\r\n", a); std::string l = in.substr(a, e - a); size_t col = l.find(':');
      if (col != std::string::npos) { std::string v = l.substr(col + 1); while (!v.empty() && v[0] == ' ') v.erase(0, 1); heads.push_back({l.substr(0, col), v}); } a = e + 2; }
    body = in.substr(he + 4); long want = atol(header("Content-Length").c_str());
    while ((long)body.size() < want) { int k = recv(c, buf, sizeof buf, 0); if (k <= 0) break; body.append(buf, (size_t)k); }
    if (header("Content-Type").indexOf("x-www-form-urlencoded") >= 0) parseArgs(body);
    HTTPMethod m = method == "POST" ? HTTP_POST : HTTP_GET; bool done = false;
    for (auto& rt : routes) if (rt.path == path && (rt.m == HTTP_ANY || rt.m == m)) { rt.fn(); done = true; break; }
    if (!done) { if (missing) missing(); else send(404, "text/plain", "not here"); }
    CLOSESOCK(c); c = INVALID_SOCKET;
  }
};

// ================================ websockets ================================
enum WStype_t { WStype_ERROR, WStype_DISCONNECTED, WStype_CONNECTED, WStype_TEXT, WStype_BIN };
#define WEBSOCKETS_SERVER_CLIENT_MAX 8

static void sha1(const uint8_t* d, size_t n, uint8_t out[20]) {
  uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
  std::vector<uint8_t> m(d, d + n); m.push_back(0x80); while (m.size() % 64 != 56) m.push_back(0);
  uint64_t bits = (uint64_t)n * 8; for (int i = 7; i >= 0; i--) m.push_back((uint8_t)(bits >> (i * 8)));
  for (size_t o = 0; o < m.size(); o += 64) {
    uint32_t w[80];
    for (int i = 0; i < 16; i++) w[i] = (uint32_t)m[o + 4 * i] << 24 | m[o + 4 * i + 1] << 16 | m[o + 4 * i + 2] << 8 | m[o + 4 * i + 3];
    for (int i = 16; i < 80; i++) { uint32_t x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]; w[i] = x << 1 | x >> 31; }
    uint32_t a = h[0], b = h[1], c = h[2], dd = h[3], e = h[4];
    for (int i = 0; i < 80; i++) {
      uint32_t f, k;
      if (i < 20) { f = (b & c) | (~b & dd); k = 0x5A827999; } else if (i < 40) { f = b ^ c ^ dd; k = 0x6ED9EBA1; }
      else if (i < 60) { f = (b & c) | (b & dd) | (c & dd); k = 0x8F1BBCDC; } else { f = b ^ c ^ dd; k = 0xCA62C1D6; }
      uint32_t t = (a << 5 | a >> 27) + f + e + k + w[i]; e = dd; dd = c; c = b << 30 | b >> 2; b = a; a = t;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += dd; h[4] += e;
  }
  for (int i = 0; i < 5; i++) for (int j = 0; j < 4; j++) out[4 * i + j] = (uint8_t)(h[i] >> (24 - 8 * j));
}
static std::string b64(const uint8_t* d, size_t n) {
  static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; std::string o;
  for (size_t i = 0; i < n; i += 3) {
    uint32_t v = d[i] << 16 | (i + 1 < n ? d[i + 1] << 8 : 0) | (i + 2 < n ? d[i + 2] : 0);
    o += T[v >> 18 & 63]; o += T[v >> 12 & 63]; o += i + 1 < n ? T[v >> 6 & 63] : '='; o += i + 2 < n ? T[v & 63] : '=';
  }
  return o;
}

// The same calls as the panel's Phones (phones.h): several pages at once, nobody waited for.
class Phones {
  struct Cl { SOCKET s = INVALID_SOCKET; bool up = false; std::string in; PcSig out; uint32_t heard = 0; };
  struct Ev { uint8_t id; WStype_t t; std::vector<uint8_t> d; };
  Cl cl[WEBSOCKETS_SERVER_CLIENT_MAX]; SOCKET ls = INVALID_SOCKET; int port; bool anyone = false;
  PcSig evLock; std::deque<Ev> evs; std::function<void(uint8_t, WStype_t, uint8_t*, size_t)> cb;
  void post(uint8_t id, WStype_t t, const uint8_t* p = NULL, size_t n = 0) { evLock.lock(); evs.push_back({id, t, std::vector<uint8_t>(p, p + n)}); evLock.unlock(); }
  void drop(int i) { if (cl[i].s != INVALID_SOCKET) { CLOSESOCK(cl[i].s); cl[i].s = INVALID_SOCKET; } if (cl[i].up) { cl[i].up = false; post((uint8_t)i, WStype_DISCONNECTED); } cl[i].in.clear(); }
  bool frame(int i, uint8_t op, const uint8_t* p, size_t n) {
    uint8_t h[10]; size_t hn = 2; h[0] = 0x80 | op;
    if (n < 126) h[1] = (uint8_t)n; else if (n < 65536) { h[1] = 126; h[2] = (uint8_t)(n >> 8); h[3] = (uint8_t)n; hn = 4; }
    else { h[1] = 127; for (int k = 0; k < 8; k++) h[2 + k] = (uint8_t)((uint64_t)n >> (56 - 8 * k)); hn = 10; }
    cl[i].out.lock(); bool ok = cl[i].s != INVALID_SOCKET && sendAll(cl[i].s, (const char*)h, hn) && (!n || sendAll(cl[i].s, (const char*)p, n)); cl[i].out.unlock();
    return ok;
  }
  void handshake(int i) {
    size_t e = cl[i].in.find("\r\n\r\n"); if (e == std::string::npos) { if (cl[i].in.size() > 8192) drop(i); return; }
    std::string req = cl[i].in.substr(0, e); cl[i].in.erase(0, e + 4);
    size_t k = req.find("Sec-WebSocket-Key:"); if (k == std::string::npos) k = req.find("sec-websocket-key:");
    if (k == std::string::npos) { drop(i); return; }
    size_t a = k + 18, b = req.find("\r\n", a); std::string key = req.substr(a, b - a); while (!key.empty() && key[0] == ' ') key.erase(0, 1);
    key += "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"; uint8_t d[20]; sha1((const uint8_t*)key.data(), key.size(), d);
    std::string r = "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + b64(d, 20) + "\r\n\r\n";
    cl[i].out.lock(); bool ok = sendAll(cl[i].s, r.data(), r.size()); cl[i].out.unlock();
    if (!ok) { drop(i); return; }
    cl[i].up = true; post((uint8_t)i, WStype_CONNECTED);
  }
  void frames(int i) {
    std::string& b = cl[i].in;
    while (b.size() >= 2) {
      uint8_t b0 = (uint8_t)b[0], b1 = (uint8_t)b[1]; size_t n = b1 & 127, at = 2;
      if (n == 126) { if (b.size() < 4) return; n = (uint8_t)b[2] << 8 | (uint8_t)b[3]; at = 4; }
      else if (n == 127) { if (b.size() < 10) return; n = 0; for (int k = 0; k < 8; k++) n = n << 8 | (uint8_t)b[2 + k]; at = 10; }
      bool masked = b1 & 0x80; if (b.size() < at + (masked ? 4 : 0) + n) return;
      std::vector<uint8_t> p(n); const uint8_t* mk = (const uint8_t*)b.data() + at; size_t d = at + (masked ? 4 : 0);
      for (size_t k = 0; k < n; k++) p[k] = (uint8_t)b[d + k] ^ (masked ? mk[k & 3] : 0);
      b.erase(0, d + n);
      uint8_t op = b0 & 15;
      if (op == 1) post((uint8_t)i, WStype_TEXT, p.data(), n);
      else if (op == 2) post((uint8_t)i, WStype_BIN, p.data(), n);
      else if (op == 8) { frame(i, 8, NULL, 0); drop(i); return; }
      else if (op == 9) frame(i, 10, p.data(), n);
    }
  }
  static void run(void* me) { ((Phones*)me)->serve(); }
  void serve() {
    char buf[8192];
    for (;;) {
      fd_set r; FD_ZERO(&r); int top = 0;
      if (ls != INVALID_SOCKET) { FD_SET(ls, &r); top = (int)ls; }
      for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (cl[i].s != INVALID_SOCKET) { FD_SET(cl[i].s, &r); if ((int)cl[i].s > top) top = (int)cl[i].s; }
      timeval t = {0, 100000};
      if (select(top + 1, &r, NULL, NULL, &t) < 0) { pcSleepMs(10); continue; }
      if (ls != INVALID_SOCKET && FD_ISSET(ls, &r)) {
        SOCKET s = accept(ls, NULL, NULL); int i;
        for (i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX && cl[i].s != INVALID_SOCKET; i++) {}
        if (s != INVALID_SOCKET && i < WEBSOCKETS_SERVER_CLIENT_MAX) { int one = 1; setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (const char*)&one, sizeof one); cl[i].s = s; cl[i].in.clear(); cl[i].heard = millis(); }
        else if (s != INVALID_SOCKET) CLOSESOCK(s);
      }
      for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) {
        if (cl[i].s == INVALID_SOCKET || !FD_ISSET(cl[i].s, &r)) continue;
        int k = recv(cl[i].s, buf, sizeof buf, 0);
        if (k <= 0) { drop(i); continue; }
        cl[i].in.append(buf, (size_t)k); cl[i].heard = millis();
        if (!cl[i].up) handshake(i);
        if (cl[i].up) frames(i);
      }
    }
  }
 public:
  uint32_t drums = 0, basses = 0, scopes = 0, dropped = 0; bool behind[WEBSOCKETS_SERVER_CLIENT_MAX] = {};
  Phones(int p) : port(p) {}
  void listenAnyone(bool a) { anyone = a; }
  int portNo() const { return port; }
  bool start() { ls = netListen(port, anyone); xTaskCreatePinnedToCore(run, "ws", 0, this, 1, NULL, 0); return ls != INVALID_SOCKET; }
  void onEvent(std::function<void(uint8_t, WStype_t, uint8_t*, size_t)> f) { cb = f; }
  void loop() {                                       // the main loop: what came in, in order
    for (;;) {
      evLock.lock(); if (evs.empty()) { evLock.unlock(); return; } Ev e = evs.front(); evs.pop_front(); evLock.unlock();
      if (cb) cb(e.id, e.t, e.d.empty() ? NULL : e.d.data(), e.d.size());
    }
  }
  bool here(int i) { return cl[i].up && cl[i].s != INVALID_SOCKET; }
  bool takes(int i) { return here(i) && canWrite(cl[i].s); }
  int connectedClients() { int n = 0; for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) n += here(i); return n; }
  bool sendTXT(uint8_t i, const String& s) { return here(i) && frame(i, 1, (const uint8_t*)s.c_str(), s.length()); }
  bool sendTXT(uint8_t i, const char* s) { return here(i) && frame(i, 1, (const uint8_t*)s, strlen(s)); }
  bool sendBIN(uint8_t i, const uint8_t* b, size_t n) { return here(i) && frame(i, 2, b, n); }
  void screen(uint8_t* b, size_t n) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (here(i)) { behind[i] = !takes(i); if (!behind[i]) sendBIN((uint8_t)i, b, n); } }
  void tell(const String& s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (here(i) && takes(i)) sendTXT((uint8_t)i, s); }
  void tellBass(const String& s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (basses >> i & 1 && here(i) && takes(i)) sendTXT((uint8_t)i, s); }
  void tellScopes(const String& s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (scopes >> i & 1 && here(i) && takes(i)) sendTXT((uint8_t)i, s); }
  void tellDrums(const String& s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (drums >> i & 1 && here(i) && takes(i)) sendTXT((uint8_t)i, s); }
  int late() { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (behind[i]) { if (!here(i)) behind[i] = false; else if (takes(i)) { behind[i] = false; return i; } } return -1; }
};
