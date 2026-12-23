#pragma once

#include <M5Unified.h>

class ChristmasScene {
 public:
  void begin();
  void update(uint32_t now, bool musicEnabled);
  void toggleSnow();

 private:
  void draw(bool musicEnabled);
  void drawBackground();
  void drawTree();
  void drawOrnaments();
  void drawGifts();
  void drawFallingSnow();
  void updateFallingSnow(uint32_t now);
  void drawStar(int16_t x, int16_t y);
  void drawSnowflake(int16_t x, int16_t y, int16_t size);

  M5Canvas canvas_{&M5.Display};
  uint32_t lastFrameMs_ = 0;
  uint32_t lastSnowStepMs_ = 0;
  bool snowEnabled_ = false;
};
