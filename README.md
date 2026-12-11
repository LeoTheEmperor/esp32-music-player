# ESP32 Personal Music Player

A personal MP3/WAV player built on a classic ESP32 DevKit (WROOM-32,
Classic Bluetooth capable) that plays music stored on a microSD card,
with a small OLED display showing track name, elapsed/total time, and
physical-button controls. Output is switchable between:

- **Wired**: I2S DAC → 3.5mm jack / analog out (true lossless, 16-bit/44.1kHz
  source files played bit-for-bit)
- **Wireless**: Bluetooth A2DP source → TWS earbuds / headphones
  (SBC codec — lossy, Bluetooth Classic's only mandatory codec; this is
  the practical ceiling for ESP32 A2DP, not a limitation of this project)

A physical button toggles between the two output modes at any time.

## Status

This is a working **skeleton**, not a finished player. It wires up:

- SD card init + `/music` directory scan
- OLED init and a display-update function (track name / elapsed-total time / mode icon)
- Button handling (next, prev, play/pause, vol+/-, mode toggle) with debounce
- A2DP source init (pschatzmann/ESP32-A2DP) for wireless mode
- I2S output init for wired mode
- A mode-switch that redirects decoded PCM to either path

**Not yet implemented** (left as `TODO` in `src/main.cpp`): the actual
MP3/WAV decode loop feeding PCM into both output paths, and AVRCP
metadata/time sync with paired earbuds. Those are the next build steps.

## Hardware

See [`docs/PINOUT.md`](docs/PINOUT.md) for full wiring (based on
Anand-Dev7/ESP32_MP3_Player's OLED+SD+button layout, extended with an
I2S DAC and a wired/wireless mode button), and
[`docs/BOM.md`](docs/BOM.md) for what to purchase.

- ESP32 DevKit (original WROOM-32/WROVER — must have Classic Bluetooth)
- MicroSD card module (SPI) + microSD card (Class 10+, FAT32)
- 128x64 I2C OLED (SH1106 or SSD1306)
- I2S DAC (UDA1334A or PCM5102) for wired output
- 6x momentary push buttons
- LiPo battery + TP4056 charger (optional, for portability)

## Libraries

- [pschatzmann/ESP32-A2DP](https://github.com/pschatzmann/ESP32-A2DP) — Bluetooth A2DP source + AVRCP
- Adafruit_SSD1306 / Adafruit_SH110X + Adafruit_GFX — OLED display
- ESP32-audioI2S (schreibfaul1) or arduino-libhelix — MP3/WAV decode (to be integrated)
- SD, SPI, Wire — built into ESP32 Arduino core

## Build

PlatformIO project — see `platformio.ini`. Open in VS Code with the
PlatformIO extension, or `pio run -t upload` from the CLI.

## Reference projects this build draws on

- [Anand-Dev7/ESP32_MP3_Player](https://github.com/Anand-Dev7/ESP32_MP3_Player) — OLED+SD+button pinout base
- [malaq88/esp_player](https://github.com/malaq88/esp_player) — decode → PCM ring buffer → A2DP-or-local-output routing pattern
- [pschatzmann/ESP32-A2DP](https://github.com/pschatzmann/ESP32-A2DP) — A2DP source library
