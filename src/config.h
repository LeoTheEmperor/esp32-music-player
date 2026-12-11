#pragma once

// ---- OLED (I2C) ----
#define OLED_SDA        21
#define OLED_SCL        22
#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_ADDR       0x3C

// ---- SD card (SPI / VSPI) ----
#define SD_CS           5
#define SD_SCK          18
#define SD_MISO         19
#define SD_MOSI         23

// ---- I2S DAC (wired output) ----
#define I2S_LRCK        25
#define I2S_BCLK        26
#define I2S_DOUT        32

// ---- Buttons (active-low, INPUT_PULLUP) ----
#define BTN_NEXT        4
#define BTN_PREV        13
#define BTN_PLAY_PAUSE  15
#define BTN_VOL_UP      14
#define BTN_VOL_DOWN    33
#define BTN_MODE        27

#define DEBOUNCE_MS     40

// ---- Music ----
#define MUSIC_DIR       "/music"

enum OutputMode {
  MODE_WIRED = 0,
  MODE_WIRELESS = 1
};
