#pragma once

#include <M5Unified.h>

class ChristmasMelody {
 public:
  struct Note {
    uint16_t frequency;
    uint16_t durationMs;
  };

  void begin();
  void update(uint32_t now);
  void setEnabled(bool enabled);
  bool enabled() const;

 private:
  void playCurrentNote(uint32_t now);

  bool enabled_ = true;
  size_t noteIndex_ = 0;
  uint32_t nextNoteMs_ = 0;
};
