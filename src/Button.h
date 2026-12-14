#pragma once
#include <Arduino.h>

class Button {
 public:
  explicit Button(uint8_t pin, unsigned long debounceMs = 35);
  void begin();
  bool update(unsigned long now);  // true once per debounced press
 private:
  uint8_t pin_;
  unsigned long debounceMs_;
  bool rawLast_;
  bool stableState_;
  unsigned long rawChangedAt_;
};
