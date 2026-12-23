#include "melody.h"

namespace {
constexpr uint16_t REST = 0;
constexpr uint16_t C4 = 262;
constexpr uint16_t D4 = 294;
constexpr uint16_t E4 = 330;
constexpr uint16_t F4 = 349;
constexpr uint16_t G4 = 392;
constexpr uint16_t A4 = 440;
constexpr uint16_t B4 = 494;
constexpr uint16_t C5 = 523;
constexpr uint16_t D5 = 587;

constexpr ChristmasMelody::Note kJingleBells[] = {
    {E4, 220}, {E4, 220}, {E4, 440}, {E4, 220}, {E4, 220}, {E4, 440},
    {E4, 220}, {G4, 220}, {C4, 220}, {D4, 220}, {E4, 650}, {REST, 180},

    {F4, 220}, {F4, 220}, {F4, 300}, {F4, 180}, {F4, 220}, {E4, 220},
    {E4, 220}, {E4, 120}, {E4, 120}, {E4, 220}, {D4, 220}, {D4, 220},
    {E4, 220}, {D4, 440}, {G4, 440}, {REST, 220},

    {E4, 220}, {E4, 220}, {E4, 440}, {E4, 220}, {E4, 220}, {E4, 440},
    {E4, 220}, {G4, 220}, {C4, 220}, {D4, 220}, {E4, 650}, {REST, 180},

    {F4, 220}, {F4, 220}, {F4, 300}, {F4, 180}, {F4, 220}, {E4, 220},
    {E4, 220}, {E4, 120}, {G4, 120}, {G4, 220}, {F4, 220}, {D4, 220},
    {C4, 650}, {REST, 700},

    {G4, 280}, {E4, 280}, {D4, 280}, {C4, 520}, {G4, 280}, {E4, 280},
    {D4, 280}, {C4, 520}, {A4, 280}, {F4, 280}, {E4, 280}, {D4, 520},
    {B4, 280}, {G4, 280}, {F4, 280}, {D5, 520}, {C5, 780}, {REST, 900},
};

constexpr size_t kNoteCount = sizeof(kJingleBells) / sizeof(kJingleBells[0]);
}  // namespace

void ChristmasMelody::begin() {
  noteIndex_ = 0;
  nextNoteMs_ = 0;
  enabled_ = true;
}

void ChristmasMelody::update(uint32_t now) {
  if (!enabled_) {
    return;
  }

  if (static_cast<int32_t>(now - nextNoteMs_) >= 0) {
    playCurrentNote(now);
  }
}

void ChristmasMelody::setEnabled(bool enabled) {
  enabled_ = enabled;
  if (!enabled_) {
    M5.Speaker.stop();
    return;
  }

  nextNoteMs_ = 0;
}

bool ChristmasMelody::enabled() const {
  return enabled_;
}

void ChristmasMelody::playCurrentNote(uint32_t now) {
  const Note& note = kJingleBells[noteIndex_];
  const uint16_t gapMs = 25;
  const uint16_t soundMs = note.durationMs > gapMs ? note.durationMs - gapMs : note.durationMs;

  if (note.frequency == REST) {
    M5.Speaker.stop();
  } else {
    M5.Speaker.tone(note.frequency, soundMs);
  }

  nextNoteMs_ = now + note.durationMs;
  noteIndex_ = (noteIndex_ + 1) % kNoteCount;
}
