# Pinout

Base layout follows Anand-Dev7/ESP32_MP3_Player (OLED + SD + buttons),
extended with an I2S DAC for wired output and a mode-switch button to
toggle between wired (I2S/DAC) and wireless (Bluetooth A2DP) playback.

## OLED Display (SH1106/SSD1306, I2C)

| OLED Pin | ESP32 Pin | Notes |
|---|---|---|
| VCC | 3.3V | |
| GND | GND | |
| SCL | GPIO 22 | I2C clock |
| SDA | GPIO 21 | I2C data |

## MicroSD Card Module (SPI)

| SD Module Pin | ESP32 Pin | Notes |
|---|---|---|
| VCC | 3.3V | Check your module — some need 5V in, 3.3V logic |
| GND | GND | |
| CS | GPIO 5 | Chip Select |
| SCK | GPIO 18 | Clock (VSPI) |
| MOSI | GPIO 23 | |
| MISO | GPIO 19 | |

## I2S DAC — wired output (e.g. UDA1334A / PCM5102)

| DAC Pin | ESP32 Pin | Notes |
|---|---|---|
| VCC | 3.3V / 5V | per DAC module spec |
| GND | GND | |
| LRCK (WSEL) | GPIO 25 | Word select / L-R clock |
| BCLK | GPIO 26 | Bit clock |
| DIN (DOUT) | GPIO 32 | Data from ESP32 to DAC |

## Buttons (active-low, internal pull-up)

| Function | ESP32 Pin | Other side |
|---|---|---|
| Next track | GPIO 4 | GND |
| Previous track | GPIO 13 | GND |
| Play / Pause | GPIO 15 | GND |
| Volume Up | GPIO 14 | GND |
| Volume Down | GPIO 33 | GND |
| Mode toggle (Wired ⇄ Wireless) | GPIO 27 | GND |

Notes:
- GPIO 12 is avoided for a button (boot strapping pin — can interfere
  with flash voltage selection at boot if pulled in the wrong state).
- GPIO 0 is avoided (boot button on most DevKits).
- All six buttons share one GND rail for convenience.

## Summary table (ESP32 side)

| GPIO | Function |
|---|---|
| 4 | Button: Next |
| 5 | SD CS |
| 13 | Button: Previous |
| 14 | Button: Volume Up |
| 15 | Button: Play/Pause |
| 18 | SD SCK |
| 19 | SD MISO |
| 21 | OLED SDA |
| 22 | OLED SCL |
| 23 | SD MOSI |
| 25 | DAC LRCK |
| 26 | DAC BCLK |
| 27 | Button: Mode toggle |
| 32 | DAC DIN |
| 33 | Button: Volume Down |

Common ground: ESP32, DAC, SD card module, OLED, and all buttons must
share a common GND.

SD card: format as FAT32, MP3/WAV files in a `/music` folder.
