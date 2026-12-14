#pragma once
#include <Arduino.h>

enum class SignalMode : uint8_t { OFF, LEFT, RIGHT, HAZARD };

class IndicatorController {
 public:
  IndicatorController(uint8_t leftPin, uint8_t rightPin,
                      unsigned long flashMs = 500);
  void begin();
  void toggleLeft();
  void toggleRight();
  void toggleHazard();
  void update(unsigned long now);
  SignalMode mode() const { return mode_; }

 private:
  void setMode(SignalMode next, const __FlashStringHelper* label);
  uint8_t leftPin_;
  uint8_t rightPin_;
  unsigned long flashMs_;
  unsigned long lastFlipAt_;
  SignalMode mode_;
  bool phaseOn_;
};
