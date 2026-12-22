// The web page's line to the panel, for several phones at once. The library waits up to 5 s for a phone that doesn't take its data,
// and one asleep in a pocket then froze the buttons and pads of all the others. Here nobody is waited for: a phone that is behind
// gets the newest screen when it can take it, and one that is silent for about 5 s is dropped (the page joins again by itself).
#pragma once
#include <WebSocketsServer.h>
#include <lwip/sockets.h>

struct Phones : WebSocketsServer {
  Phones(uint16_t port) : WebSocketsServer(port) {}
  bool behind[WEBSOCKETS_SERVER_CLIENT_MAX] = {}; uint32_t stuck[WEBSOCKETS_SERVER_CLIENT_MAX] = {}, dropped = 0;

  bool here(int i) { return _clients[i].status == WSC_CONNECTED && _clients[i].tcp; }
  bool takes(int i) {                                // can it take a screen without us waiting?
    int fd = _clients[i].tcp->fd(); if (fd < 0) return false;
    fd_set w; FD_ZERO(&w); FD_SET(fd, &w); timeval no = {0, 0};
    if (lwip_select(fd + 1, nullptr, &w, nullptr, &no) > 0) { stuck[i] = 0; return true; }
    if (!stuck[i]) stuck[i] = millis() | 1;
    else if (millis() - stuck[i] > 3000) { _clients[i].tcp->stop(); stuck[i] = 0; dropped++; }      // no goodbye: that would wait too
    return false;
  }
  void start() { begin(); enableHeartbeat(2500, 2000, 2); }
  void screen(uint8_t* b, size_t n) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (here(i)) { behind[i] = !takes(i); if (!behind[i]) sendBIN(i, b, n); } }
  void tell(String s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (here(i) && takes(i)) sendTXT(i, s); }
  uint32_t drums = 0;                                // the pages that said "drums": only they hear the sequencer (other pages would read it as S2000 news)
  uint32_t basses = 0;                               // the 303 pages (they said "303"): they hear the 303 clock (bass.h)
  void tellBass(String s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (basses >> i & 1 && here(i) && takes(i)) sendTXT(i, s); }
  uint32_t scopes = 0;                               // the scope pages (they said "scope"): they hear the voices (akai::readVox)
  void tellScopes(String s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (scopes >> i & 1 && here(i) && takes(i)) sendTXT(i, s); }
  void tellDrums(String s) { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (drums >> i & 1 && here(i) && takes(i)) sendTXT(i, s); }
  int late() { for (int i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) if (behind[i]) { if (!here(i)) behind[i] = false; else if (takes(i)) { behind[i] = false; return i; } } return -1; }
};
