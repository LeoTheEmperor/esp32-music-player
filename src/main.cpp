/*
 * ESP32 Personal Music Player — skeleton
 *
 * Wires up SD, OLED, buttons, A2DP (wireless) and I2S (wired) output
 * paths with a mode toggle. The actual MP3/WAV decode loop is left as
 * a TODO — see decodeNextChunk() — since the right decoder depends on
 * which library you settle on (ESP8266Audio, libhelix, etc).
 */

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <driver/i2s.h>
#include "BluetoothA2DPSource.h"
#include "config.h"

// ---------- Globals ----------
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
BluetoothA2DPSource a2dp_source;

OutputMode currentMode = MODE_WIRED;
bool isPlaying = false;
uint8_t volume = 70;              // 0-100
String currentTrackName = "--";
uint32_t trackElapsedSec = 0;
uint32_t trackDurationSec = 0;

std::vector<String> playlist;
size_t currentTrackIdx = 0;

// crude button debounce state
struct Button {
  uint8_t pin;
  bool lastState;
  uint32_t lastChange;
};
Button buttons[6] = {
  {BTN_NEXT,       HIGH, 0},
  {BTN_PREV,       HIGH, 0},
  {BTN_PLAY_PAUSE, HIGH, 0},
  {BTN_VOL_UP,     HIGH, 0},
  {BTN_VOL_DOWN,   HIGH, 0},
  {BTN_MODE,       HIGH, 0},
};

// ---------- Forward declarations ----------
void scanPlaylist();
void initDisplay();
void updateDisplay();
void initI2S();
void handleButtons();
void startTrack(size_t idx);
void nextTrack();
void prevTrack();
void togglePlayPause();
void toggleMode();
void applyVolume();
int32_t a2dp_data_callback(Frame *frame, int32_t frame_count);

// ---------- SD / playlist ----------
void scanPlaylist() {
  playlist.clear();
  File dir = SD.open(MUSIC_DIR);
  if (!dir) {
    Serial.println("Failed to open /music — check SD card and folder.");
    return;
  }
  File entry = dir.openNextFile();
  while (entry) {
    if (!entry.isDirectory()) {
      String name = entry.name();
      if (name.endsWith(".mp3") || name.endsWith(".MP3") ||
          name.endsWith(".wav") || name.endsWith(".WAV")) {
        playlist.push_back(name);
      }
    }
    entry = dir.openNextFile();
  }
  Serial.printf("Found %d tracks\n", (int)playlist.size());
}

// ---------- Display ----------
void initDisplay() {
  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED init failed");
    return;
  }
  display.clearDisplay();
  display.display();
}

String formatTime(uint32_t sec) {
  char buf[8];
  snprintf(buf, sizeof(buf), "%02lu:%02lu", sec / 60, sec % 60);
  return String(buf);
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Track name (truncate to fit)
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(currentTrackName.length() > 21
                       ? currentTrackName.substring(0, 21)
                       : currentTrackName);

  // Elapsed / total time
  display.setCursor(0, 16);
  display.setTextSize(1);
  display.print(formatTime(trackElapsedSec));
  display.print(" / ");
  display.print(formatTime(trackDurationSec));

  // Mode + play state
  display.setCursor(0, 32);
  display.print(currentMode == MODE_WIRED ? "WIRED" : "BT");
  display.print("  ");
  display.print(isPlaying ? "PLAY" : "PAUSE");

  // Volume
  display.setCursor(0, 48);
  display.print("Vol: ");
  display.print(volume);

  display.display();
}

// ---------- I2S (wired output) ----------
void initI2S() {
  i2s_config_t cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 44100,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 256,
    .use_apll = false,
  };
  i2s_pin_config_t pins = {
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRCK,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE,
  };
  i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pins);
}

// ---------- A2DP (wireless output) ----------
// TODO: replace with real decoded PCM pulled from your decoder's output
// ring buffer. Returning silence for now so the skeleton compiles/runs.
int32_t a2dp_data_callback(Frame *frame, int32_t frame_count) {
  for (int i = 0; i < frame_count; i++) {
    frame[i].channel1 = 0;
    frame[i].channel2 = 0;
  }
  return frame_count;
}

// ---------- Decode loop (TODO) ----------
// This is the piece to fill in: open playlist[currentTrackIdx] from SD,
// decode MP3/WAV into 16-bit PCM frames, and push them to:
//   - i2s_write(I2S_NUM_0, ...)        when currentMode == MODE_WIRED
//   - a2dp_source's internal buffer     when currentMode == MODE_WIRELESS
//     (feed via the callback above, or push into a shared ring buffer
//      that both a2dp_data_callback() and the I2S path read from, so
//      switching modes doesn't require re-decoding)
void decodeNextChunk() {
  // TODO: implement with ESP8266Audio / libhelix / your decoder of choice
}

// ---------- Transport controls ----------
void startTrack(size_t idx) {
  if (playlist.empty()) return;
  currentTrackIdx = idx % playlist.size();
  currentTrackName = playlist[currentTrackIdx];
  trackElapsedSec = 0;
  trackDurationSec = 0; // TODO: read from decoder once file is opened
  isPlaying = true;
  updateDisplay();
}

void nextTrack() { startTrack(currentTrackIdx + 1); }
void prevTrack() { startTrack(currentTrackIdx == 0 ? playlist.size() - 1 : currentTrackIdx - 1); }

void togglePlayPause() {
  isPlaying = !isPlaying;
  updateDisplay();
}

void toggleMode() {
  currentMode = (currentMode == MODE_WIRED) ? MODE_WIRELESS : MODE_WIRED;
  // NOTE: when switching to MODE_WIRELESS for the first time, you will
  // need a2dp_source already connected/paired; when switching back to
  // MODE_WIRED you may want to a2dp_source.end() or just stop feeding it.
  updateDisplay();
}

void applyVolume() {
  // TODO: scale PCM samples in the decode path, and/or call
  // a2dp_source.set_volume(volume) for the wireless path.
}

// ---------- Buttons ----------
void handleButtons() {
  uint32_t now = millis();
  for (auto &b : buttons) {
    bool state = digitalRead(b.pin);
    if (state != b.lastState && (now - b.lastChange) > DEBOUNCE_MS) {
      b.lastChange = now;
      b.lastState = state;
      if (state == LOW) { // pressed (active-low)
        switch (b.pin) {
          case BTN_NEXT:       nextTrack(); break;
          case BTN_PREV:       prevTrack(); break;
          case BTN_PLAY_PAUSE: togglePlayPause(); break;
          case BTN_VOL_UP:     volume = min(100, volume + 5); applyVolume(); updateDisplay(); break;
          case BTN_VOL_DOWN:   volume = max(0, (int)volume - 5); applyVolume(); updateDisplay(); break;
          case BTN_MODE:       toggleMode(); break;
        }
      }
    }
  }
}

// ---------- Setup / loop ----------
void setup() {
  Serial.begin(115200);

  for (auto &b : buttons) pinMode(b.pin, INPUT_PULLUP);

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS)) {
    Serial.println("SD init failed");
  } else {
    scanPlaylist();
  }

  initDisplay();
  initI2S();

  // A2DP source is only actually *connected* once you call start() with
  // a target device name — do this once you know your earbuds' BT name,
  // or implement a scan/pair flow. Left uninitialized here on purpose
  // so the wired path works standalone without a paired device.
  // a2dp_source.start("Your Earbuds Name", a2dp_data_callback);

  if (!playlist.empty()) startTrack(0);
  updateDisplay();
}

void loop() {
  handleButtons();

  if (isPlaying) {
    decodeNextChunk(); // TODO: fill in; currently a no-op
  }

  // TODO: increment trackElapsedSec based on actual frames played,
  // not wall-clock time, once decode loop is real.
  updateDisplay();
  delay(10);
}
