#include <M5Unified.h>

#include "melody.h"
#include "tree_scene.h"

namespace {
ChristmasScene scene;
ChristmasMelody melody;
bool musicEnabled = true;
}  // namespace

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  M5.Display.setRotation(0);
  M5.Display.setBrightness(180);

  M5.Speaker.begin();
  M5.Speaker.setVolume(80);

  scene.begin();
  melody.begin();
}

void loop() {
  M5.update();

  if (M5.BtnA.wasPressed()) {
    musicEnabled = !musicEnabled;
    melody.setEnabled(musicEnabled);
  }

  if (M5.BtnB.wasPressed()) {
    scene.toggleSnow();
  }

  const uint32_t now = millis();
  melody.update(now);
  scene.update(now, musicEnabled);
}
