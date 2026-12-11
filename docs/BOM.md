# Bill of Materials

What to buy for the wired + wireless ESP32 music player. Quantities
assume one player build. Prices are not listed since they vary by
region/vendor — fill in as you shop.

## Already have

| Item | Notes |
|---|---|
| ESP32 DevKit (WROOM-32 based) | From your IoT project — confirm it's NOT an S2/S3/C3 variant (those lack Classic Bluetooth, required for A2DP) |

## Core — required

| Item | Qty | Spec / notes |
|---|---|---|
| MicroSD card module (SPI) | 1 | Any generic breakout; confirm it has a 3.3V regulator or logic-level pins if your module claims 5V-tolerant |
| MicroSD card | 1 | 8–32 GB, Class 10 / UHS-1, formatted FAT32 |
| OLED display | 1 | 128x64, I2C, SH1106 or SSD1306 driver chip — check which before buying, since the Arduino library differs (Adafruit_SH110X vs Adafruit_SSD1306) |
| I2S DAC module | 1 | UDA1334A or PCM5102A breakout — either works with the ESP32 I2S peripheral; PCM5102A is marginally cleaner noise floor |
| Momentary push buttons | 6 | Next, Prev, Play/Pause, Vol+, Vol−, Mode toggle — generic 6mm tactile buttons are fine |
| Breadboard + jumper wires | 1 set | For prototyping before any permanent wiring |

## Power — required if portable

| Item | Qty | Spec / notes |
|---|---|---|
| LiPo battery | 1 | Single-cell 3.7V, 1000–2000 mAh — check your ESP32 DevKit for a built-in JST battery connector/charge circuit first; many plain DevKitC boards don't have one |
| TP4056 charging module | 1 | Only needed if your DevKit has no onboard charger — look for a version with battery protection (over-discharge/short-circuit), not just the bare TP4056 |
| Power switch | 1 | Small slide or toggle switch, inline with battery positive lead |

## Output — for wired listening

| Item | Qty | Spec / notes |
|---|---|---|
| 3.5mm audio jack breakout | 1 | Connects to the I2S DAC's line-out — only needed if the DAC module doesn't already have a jack onboard (most UDA1334A/PCM5102A breakouts do) |

## Optional / nice-to-have

| Item | Qty | Spec / notes |
|---|---|---|
| Rotary encoder | 1 | Could replace Vol+/Vol− buttons with a single encoder — not in the current pinout, would need rewiring if you switch |
| Project enclosure | 1 | 3D-printed or off-the-shelf box, sized once you've confirmed board + battery footprint |
| Status LED | 1 | For pairing/connection state feedback; onboard ESP32 LED (GPIO 2) can substitute for free |
| Perfboard / protoboard | 1 | For a permanent (non-breadboard) build once the wiring is confirmed working |

## Not needed

- No separate amplifier — the DAC breakout's line-out is enough for headphones/earbuds via the 3.5mm jack; add a small amp (e.g. PAM8403) only if you want to drive a passive speaker instead
- No microphone
- No external antenna — onboard ESP32 antenna is sufficient for A2DP range to earbuds

## Before you order

- Confirm your SD module's logic voltage and the OLED's driver chip (SH1106 vs SSD1306) — these decide which library variant goes in `platformio.ini`.
- Confirm whether your ESP32 DevKit has a battery/charge circuit already, to avoid buying a redundant TP4056.
