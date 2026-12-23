#include "tree_scene.h"

namespace {
constexpr int16_t kScreenW = 320;
constexpr int16_t kScreenH = 240;
constexpr int16_t kHintBarH = 16;
constexpr int16_t kHintBarY = kScreenH - kHintBarH;
constexpr uint32_t kFrameMs = 50;

constexpr uint16_t rgb(uint8_t red, uint8_t green, uint8_t blue) {
  return ((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3);
}

constexpr uint16_t kNightTop = rgb(4, 12, 45);
constexpr uint16_t kNightMid = rgb(10, 32, 85);
constexpr uint16_t kHintBar = rgb(3, 10, 30);
constexpr uint16_t kSnow = rgb(245, 250, 255);
constexpr uint16_t kSnowShadow = rgb(190, 220, 245);
constexpr uint16_t kTreeDark = rgb(8, 82, 30);
constexpr uint16_t kTreeMid = rgb(12, 130, 45);
constexpr uint16_t kTreeLight = rgb(22, 170, 68);
constexpr uint16_t kTrunk = rgb(112, 67, 28);
constexpr uint16_t kBrownDark = rgb(75, 40, 18);
constexpr uint16_t kStar = rgb(255, 230, 70);
constexpr uint16_t kWhite = rgb(255, 255, 255);
constexpr uint16_t kRed = rgb(238, 28, 45);
constexpr uint16_t kDarkRed = rgb(95, 10, 18);
constexpr uint16_t kYellow = rgb(255, 220, 55);
constexpr uint16_t kDarkYellow = rgb(120, 92, 8);
constexpr uint16_t kBlue = rgb(48, 150, 255);
constexpr uint16_t kDarkBlue = rgb(12, 55, 105);
constexpr uint16_t kGreen = rgb(70, 220, 90);
constexpr uint16_t kDarkGreen = rgb(20, 85, 35);
constexpr uint16_t kPurple = rgb(205, 88, 255);
constexpr uint16_t kDarkPurple = rgb(82, 30, 105);

struct Ornament {
  int16_t x;
  int16_t y;
  int16_t radius;
  uint16_t onColor;
  uint16_t offColor;
  uint16_t intervalMs;
  uint16_t phaseMs;
  bool lit;
  uint32_t nextToggle;
};

Ornament ornaments[] = {
    {157, 66, 4, kRed, kDarkRed, 330, 0, true, 0},
    {137, 90, 5, kYellow, kDarkYellow, 520, 120, false, 0},
    {176, 94, 4, kBlue, kDarkBlue, 430, 220, true, 0},
    {151, 112, 4, kWhite, rgb(92, 98, 104), 610, 310, false, 0},
    {121, 126, 5, kPurple, kDarkPurple, 480, 90, true, 0},
    {190, 126, 5, kRed, kDarkRed, 560, 260, false, 0},
    {160, 137, 4, kGreen, kDarkGreen, 390, 180, true, 0},
    {102, 154, 5, kBlue, kDarkBlue, 690, 380, false, 0},
    {139, 159, 5, kYellow, kDarkYellow, 350, 50, true, 0},
    {183, 160, 4, kWhite, rgb(92, 98, 104), 590, 410, false, 0},
    {218, 154, 5, kPurple, kDarkPurple, 450, 170, true, 0},
    {119, 183, 5, kRed, kDarkRed, 640, 70, false, 0},
    {156, 187, 4, kBlue, kDarkBlue, 530, 230, true, 0},
    {200, 184, 5, kYellow, kDarkYellow, 410, 330, false, 0},
    {237, 179, 4, kGreen, kDarkGreen, 760, 150, true, 0},
    {82, 181, 4, kWhite, rgb(92, 98, 104), 700, 460, false, 0},
};

constexpr size_t kOrnamentCount = sizeof(ornaments) / sizeof(ornaments[0]);

struct Snowflake {
  int16_t x;
  int16_t y;
  int16_t size;
};

constexpr Snowflake kSnowflakes[] = {
    {18, 38, 3},   {44, 78, 2},   {78, 30, 3},   {284, 46, 3},
    {302, 88, 2},  {250, 85, 2},  {34, 140, 2},  {290, 150, 3},
    {66, 198, 2},  {268, 202, 2}, {111, 54, 2},  {228, 35, 2},
};

struct FallingSnowflake {
  int16_t x;
  int16_t y;
  int16_t size;
  int16_t speed;
};

FallingSnowflake fallingSnowflakes[] = {
    {15, 32, 2, 2},   {42, 58, 3, 3},   {70, 20, 2, 2},   {98, 88, 2, 3},
    {126, 44, 3, 2},  {151, 15, 2, 3},  {180, 72, 2, 2},  {205, 36, 3, 3},
    {232, 95, 2, 2},  {263, 50, 3, 3},  {292, 22, 2, 2},  {312, 82, 2, 3},
    {28, 118, 2, 2},  {61, 148, 3, 3},  {244, 135, 2, 2}, {285, 164, 3, 3},
};
}  // namespace

void ChristmasScene::begin() {
  canvas_.setColorDepth(8);
  canvas_.createSprite(kScreenW, kScreenH);

  const uint32_t now = millis();
  for (auto& ornament : ornaments) {
    ornament.nextToggle = now + ornament.phaseMs;
  }

  draw(true);
}

void ChristmasScene::update(uint32_t now, bool musicEnabled) {
  for (auto& ornament : ornaments) {
    if (static_cast<int32_t>(now - ornament.nextToggle) >= 0) {
      ornament.lit = !ornament.lit;
      ornament.nextToggle = now + ornament.intervalMs;
    }
  }

  updateFallingSnow(now);

  if (now - lastFrameMs_ >= kFrameMs) {
    lastFrameMs_ = now;
    draw(musicEnabled);
  }
}

void ChristmasScene::toggleSnow() {
  snowEnabled_ = !snowEnabled_;
}

void ChristmasScene::draw(bool musicEnabled) {
  drawBackground();
  drawTree();
  drawOrnaments();
  drawGifts();
  drawFallingSnow();

  canvas_.setTextDatum(TC_DATUM);
  canvas_.setTextColor(kWhite, kNightTop);
  canvas_.setTextFont(2);
  canvas_.setTextSize(2);
  canvas_.drawString("Feliz", 119, 8);
  canvas_.setTextColor(kRed, kNightTop);
  canvas_.drawString("Navidad", 205, 8);

  canvas_.setTextFont(1);
  canvas_.setTextSize(1);
  canvas_.setTextDatum(TL_DATUM);
  canvas_.setTextColor(musicEnabled ? kYellow : kSnowShadow, kHintBar);
  canvas_.drawString(musicEnabled ? "A: silenciar" : "A: activar", 8, kHintBarY + 4);
  canvas_.setTextDatum(TC_DATUM);
  canvas_.setTextColor(snowEnabled_ ? kWhite : kSnowShadow, kHintBar);
  canvas_.drawString(snowEnabled_ ? "B: nieve ON" : "B: nieve OFF", kScreenW / 2,
                     kHintBarY + 4);

  canvas_.pushSprite(0, 0);
}

void ChristmasScene::drawBackground() {
  canvas_.fillSprite(kNightTop);
  canvas_.fillRect(0, 72, kScreenW, 88, kNightMid);
  canvas_.fillRect(0, 160, kScreenW, 80, rgb(12, 45, 90));
  canvas_.fillRoundRect(-20, 204, kScreenW + 40, 52, 26, kSnow);
  canvas_.drawFastHLine(0, 207, kScreenW, kSnowShadow);
  canvas_.fillRect(0, kHintBarY, kScreenW, kHintBarH, kHintBar);

  for (const auto& snowflake : kSnowflakes) {
    drawSnowflake(snowflake.x, snowflake.y, snowflake.size);
  }
}

void ChristmasScene::drawTree() {
  canvas_.fillRoundRect(150, 184, 22, 30, 4, kTrunk);
  canvas_.fillRect(151, 184, 4, 30, kBrownDark);

  canvas_.fillTriangle(160, 46, 118, 108, 202, 108, kTreeLight);
  canvas_.fillTriangle(160, 72, 92, 155, 228, 155, kTreeMid);
  canvas_.fillTriangle(160, 103, 68, 202, 252, 202, kTreeDark);

  canvas_.drawTriangle(160, 46, 118, 108, 202, 108, rgb(90, 225, 110));
  canvas_.drawTriangle(160, 72, 92, 155, 228, 155, rgb(40, 180, 72));
  canvas_.drawTriangle(160, 103, 68, 202, 252, 202, rgb(18, 110, 38));

  canvas_.drawLine(136, 98, 185, 107, kSnowShadow);
  canvas_.drawLine(112, 144, 206, 153, kSnowShadow);
  canvas_.drawLine(91, 191, 225, 201, kSnowShadow);

  drawStar(160, 42);
}

void ChristmasScene::drawOrnaments() {
  for (const auto& ornament : ornaments) {
    const uint16_t color = ornament.lit ? ornament.onColor : ornament.offColor;
    if (ornament.lit) {
      canvas_.fillCircle(ornament.x, ornament.y, ornament.radius + 3, rgb(255, 245, 180));
    }
    canvas_.fillCircle(ornament.x, ornament.y, ornament.radius, color);
    canvas_.drawCircle(ornament.x, ornament.y, ornament.radius, kWhite);
  }
}

void ChristmasScene::drawGifts() {
  canvas_.fillRoundRect(67, 191, 32, 24, 4, kRed);
  canvas_.fillRect(81, 191, 5, 24, kYellow);
  canvas_.fillRect(67, 202, 32, 4, kYellow);
  canvas_.drawRoundRect(67, 191, 32, 24, 4, kWhite);

  canvas_.fillRoundRect(220, 190, 36, 25, 4, kBlue);
  canvas_.fillRect(236, 190, 5, 25, kWhite);
  canvas_.fillRect(220, 202, 36, 4, kWhite);
  canvas_.drawRoundRect(220, 190, 36, 25, 4, kYellow);

  canvas_.fillRoundRect(104, 199, 28, 18, 4, kPurple);
  canvas_.fillRect(116, 199, 4, 18, kGreen);
  canvas_.fillRect(104, 207, 28, 3, kGreen);
}

void ChristmasScene::drawFallingSnow() {
  if (!snowEnabled_) {
    return;
  }

  for (const auto& snowflake : fallingSnowflakes) {
    drawSnowflake(snowflake.x, snowflake.y, snowflake.size);
  }
}

void ChristmasScene::updateFallingSnow(uint32_t now) {
  if (!snowEnabled_ || now - lastSnowStepMs_ < kFrameMs) {
    return;
  }

  lastSnowStepMs_ = now;
  for (auto& snowflake : fallingSnowflakes) {
    snowflake.y += snowflake.speed;
    if (snowflake.y > 204) {
      snowflake.y = 18 - snowflake.size;
    }
  }
}

void ChristmasScene::drawStar(int16_t x, int16_t y) {
  canvas_.fillTriangle(x, y - 13, x - 5, y + 1, x + 5, y + 1, kStar);
  canvas_.fillTriangle(x, y + 13, x - 5, y - 1, x + 5, y - 1, kStar);
  canvas_.fillTriangle(x - 13, y - 3, x, y + 3, x - 6, y + 8, kStar);
  canvas_.fillTriangle(x + 13, y - 3, x, y + 3, x + 6, y + 8, kStar);
  canvas_.drawCircle(x, y, 10, kWhite);
}

void ChristmasScene::drawSnowflake(int16_t x, int16_t y, int16_t size) {
  canvas_.drawLine(x - size, y, x + size, y, kWhite);
  canvas_.drawLine(x, y - size, x, y + size, kWhite);
  canvas_.drawLine(x - size, y - size, x + size, y + size, kWhite);
  canvas_.drawLine(x - size, y + size, x + size, y - size, kWhite);
}
