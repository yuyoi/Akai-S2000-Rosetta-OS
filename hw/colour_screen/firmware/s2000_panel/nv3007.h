// NV3007 2.79" 142x428 for LovyanGFX
#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <lgfx/v1/panel/Panel_GC9A01.hpp>
#include "config.h"

struct Panel_NV3007_279 : public lgfx::Panel_GC9xxx {
  Panel_NV3007_279() {
    _cfg.memory_width = 168; _cfg.memory_height = 428;
    _cfg.panel_width = 142;  _cfg.panel_height = 428;
    _cfg.offset_x = 12;      // 12 on one side, 14 on the other (168 - 142 - 12)
    _cfg.readable = false;
  }
 protected:
  uint8_t getColMod(uint8_t bpp) const override { return bpp > 16 ? 0x66 : 0x05; }
  const uint8_t* getInitCommands(uint8_t listno) const override {
    static constexpr uint8_t list0[] = {
#include "nv3007_init.inc"
    };
    return listno == 0 ? list0 : nullptr;
  }
};

class Screen : public lgfx::LGFX_Device {
  Panel_NV3007_279 panel;
  lgfx::Bus_SPI bus;
  lgfx::Light_PWM light;
 public:
  Screen() {
    auto b = bus.config();
    b.spi_host = SPI2_HOST; b.spi_mode = 0;
    b.freq_write = TFT_HZ; b.freq_read = 8000000;
    b.spi_3wire = true; b.use_lock = true; b.dma_channel = SPI_DMA_CH_AUTO;
    b.pin_sclk = PIN_TFT_SCL; b.pin_mosi = PIN_TFT_SDA; b.pin_miso = -1; b.pin_dc = PIN_TFT_DC;
    bus.config(b);
    panel.setBus(&bus);
    auto p = panel.config();
    p.pin_cs = PIN_TFT_CS; p.pin_rst = PIN_TFT_RST; p.pin_busy = -1;
    p.invert = TFT_INVERT; p.rgb_order = TFT_RGB; p.bus_shared = false;
    panel.config(p);
    if (PIN_TFT_BL >= 0) {
      auto l = light.config();
      l.pin_bl = PIN_TFT_BL; l.freq = 20000; l.pwm_channel = 7; l.invert = false;
      light.config(l);
      panel.setLight(&light);
    }
    setPanel(&panel);
  }
};
