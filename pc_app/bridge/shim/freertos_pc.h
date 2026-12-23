// Rosetta PC: the FreeRTOS calls the panel code uses (queues, a mutex, tasks and their notifications), on Win32 (XP and up) or POSIX.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t TickType_t;
typedef int BaseType_t;
typedef unsigned UBaseType_t;
#define pdTRUE 1
#define pdFALSE 0
#define pdPASS 1
#define portMAX_DELAY 0xFFFFFFFFu
#define pdMS_TO_TICKS(ms) ((TickType_t)(ms))
#define MALLOC_CAP_SPIRAM 0
#define MALLOC_CAP_8BIT 0
static inline void* heap_caps_malloc(size_t n, int) { return malloc(n); }

// ---- a lock plus a wake-up: everything below is built on it ----
struct PcSig {
#ifdef _WIN32
  CRITICAL_SECTION cs; HANDLE ev;
  PcSig() { InitializeCriticalSection(&cs); ev = CreateEventA(NULL, FALSE, FALSE, NULL); }
  void lock() { EnterCriticalSection(&cs); }
  void unlock() { LeaveCriticalSection(&cs); }
  void wake() { SetEvent(ev); }
  void wait(uint32_t ms) { WaitForSingleObject(ev, ms == portMAX_DELAY ? INFINITE : ms); }   // call unlocked
#else
  pthread_mutex_t m; pthread_cond_t c; int pending = 0;
  PcSig() { pthread_mutex_init(&m, NULL); pthread_cond_init(&c, NULL); }
  void lock() { pthread_mutex_lock(&m); }
  void unlock() { pthread_mutex_unlock(&m); }
  void wake() { pthread_mutex_lock(&m); pending = 1; pthread_cond_signal(&c); pthread_mutex_unlock(&m); }
  void wait(uint32_t ms) {
    pthread_mutex_lock(&m);
    if (!pending) {
      if (ms == portMAX_DELAY) pthread_cond_wait(&c, &m);
      else { struct timespec t; clock_gettime(CLOCK_REALTIME, &t); t.tv_sec += ms / 1000; t.tv_nsec += (ms % 1000) * 1000000L;
             if (t.tv_nsec >= 1000000000L) { t.tv_sec++; t.tv_nsec -= 1000000000L; } pthread_cond_timedwait(&c, &m, &t); }
    }
    pending = 0; pthread_mutex_unlock(&m);
  }
#endif
};

// ---- queues ----
struct PcQueue { PcSig sig; uint8_t* buf; unsigned size, len, head = 0, count = 0; };
typedef PcQueue* QueueHandle_t;
static inline QueueHandle_t xQueueCreate(unsigned len, unsigned size) {
  PcQueue* q = new PcQueue; q->size = size; q->len = len; q->buf = (uint8_t*)malloc((size_t)len * size); return q;
}
static inline BaseType_t xQueueSend(QueueHandle_t q, const void* item, TickType_t) {
  int ok = 0; q->sig.lock();
  if (q->count < q->len) { memcpy(q->buf + ((q->head + q->count) % q->len) * q->size, item, q->size); q->count++; ok = 1; }
  q->sig.unlock(); if (ok) q->sig.wake(); return ok;
}
static inline BaseType_t pcQueueTake(QueueHandle_t q, void* item, TickType_t ticks, bool remove) {
  uint32_t until = ticks == portMAX_DELAY ? 0 : (uint32_t)(pcMicros() / 1000) + ticks;
  for (;;) {
    q->sig.lock();
    if (q->count) { memcpy(item, q->buf + q->head * q->size, q->size); if (remove) { q->head = (q->head + 1) % q->len; q->count--; } q->sig.unlock(); return pdTRUE; }
    q->sig.unlock();
    if (!ticks) return pdFALSE;
    uint32_t now = (uint32_t)(pcMicros() / 1000);
    if (ticks != portMAX_DELAY && (int32_t)(until - now) <= 0) return pdFALSE;
    q->sig.wait(ticks == portMAX_DELAY ? portMAX_DELAY : until - now);
  }
}
static inline BaseType_t xQueueReceive(QueueHandle_t q, void* item, TickType_t t) { return pcQueueTake(q, item, t, true); }
static inline BaseType_t xQueuePeek(QueueHandle_t q, void* item, TickType_t t) { return pcQueueTake(q, item, t, false); }
static inline UBaseType_t uxQueueMessagesWaiting(QueueHandle_t q) { q->sig.lock(); unsigned n = q->count; q->sig.unlock(); return n; }

// ---- the sequencers' short locks ----
typedef PcSig portMUX_TYPE;
#define portMUX_INITIALIZER_UNLOCKED PcSig()
#define portENTER_CRITICAL(m) (m)->lock()
#define portEXIT_CRITICAL(m) (m)->unlock()

// ---- the mutex ----
struct PcMutex { PcSig sig; };
typedef PcMutex* SemaphoreHandle_t;
static inline SemaphoreHandle_t xSemaphoreCreateMutex() { return new PcMutex; }
static inline BaseType_t xSemaphoreTake(SemaphoreHandle_t m, TickType_t) { m->sig.lock(); return pdTRUE; }
static inline BaseType_t xSemaphoreGive(SemaphoreHandle_t m) { m->sig.unlock(); return pdTRUE; }

// ---- tasks + their notifications ----
struct PcTask { PcSig sig; volatile uint32_t notes = 0; void (*fn)(void*); void* arg; int prio; };
typedef PcTask* TaskHandle_t;
#ifdef _WIN32
static DWORD pcTls = TLS_OUT_OF_INDEXES;
static inline PcTask* pcSelf() { return pcTls == TLS_OUT_OF_INDEXES ? NULL : (PcTask*)TlsGetValue(pcTls); }
static DWORD WINAPI pcRun(LPVOID p) {
  PcTask* t = (PcTask*)p; TlsSetValue(pcTls, t);
  if (t->prio >= 4) SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);       // the sequencers' clocks
  else if (t->prio >= 2) SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);    // the S2000's line
  t->fn(t->arg); return 0;
}
#else
static pthread_key_t pcKey; static pthread_once_t pcOnce = PTHREAD_ONCE_INIT;
static void pcKeyMake() { pthread_key_create(&pcKey, NULL); }
static inline PcTask* pcSelf() { pthread_once(&pcOnce, pcKeyMake); return (PcTask*)pthread_getspecific(pcKey); }
static void* pcRun(void* p) { PcTask* t = (PcTask*)p; pthread_once(&pcOnce, pcKeyMake); pthread_setspecific(pcKey, t); t->fn(t->arg); return NULL; }
#endif
static inline BaseType_t xTaskCreatePinnedToCore(void (*fn)(void*), const char*, uint32_t, void* arg, int prio, TaskHandle_t* h, int) {
  PcTask* t = new PcTask; t->fn = fn; t->arg = arg; t->prio = prio; if (h) *h = t;
#ifdef _WIN32
  if (pcTls == TLS_OUT_OF_INDEXES) pcTls = TlsAlloc();
  CreateThread(NULL, 0, pcRun, t, 0, NULL);
#else
  pthread_t th; pthread_create(&th, NULL, pcRun, t); pthread_detach(th);
#endif
  return pdPASS;
}
static inline void vTaskDelay(TickType_t t) { pcSleepMs(t ? t : 1); }
static inline void xTaskNotifyGive(TaskHandle_t t) { t->sig.lock(); t->notes++; t->sig.unlock(); t->sig.wake(); }
static inline uint32_t ulTaskNotifyTake(BaseType_t clear, TickType_t ticks) {
  PcTask* t = pcSelf(); if (!t) { pcSleepMs(ticks == portMAX_DELAY ? 10 : ticks); return 0; }
  uint32_t until = (uint32_t)(pcMicros() / 1000) + (ticks == portMAX_DELAY ? 0 : ticks);
  for (;;) {
    t->sig.lock(); uint32_t n = t->notes; if (n) t->notes = clear ? 0 : n - 1; t->sig.unlock();
    if (n) return n;
    uint32_t now = (uint32_t)(pcMicros() / 1000);
    if (ticks != portMAX_DELAY && (int32_t)(until - now) <= 0) return 0;
    t->sig.wait(ticks == portMAX_DELAY ? portMAX_DELAY : until - now);
  }
}

// ---- esp_timer + the ROM's busy wait ----
static inline int64_t esp_timer_get_time() { return pcMicros(); }
static inline void esp_rom_delay_us(uint32_t us) { int64_t t = pcMicros() + us; while (pcMicros() < t) {} }
