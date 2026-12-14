#include "Button.h"

Button::Button(uint8_t pin, unsigned long debounceMs)
    : pin_(pin), debounceMs_(debounceMs), rawLast_(HIGH),
      stableState_(HIGH), rawChangedAt_(0) {}

void Button::begin() {
  pinMode(pin_, INPUT_PULLUP);
  rawLast_ = digitalRead(pin_);
  stableState_ = rawLast_;
  rawChangedAt_ = millis();
}

bool Button::update(unsigned long now) {
  const bool raw = digitalRead(pin_);
  if (raw != rawLast_) {
    rawLast_ = raw;
    rawChangedAt_ = now;
  }

  if ((now - rawChangedAt_) >= debounceMs_ && raw != stableState_) {
    stableState_ = raw;
    return stableState_ == LOW;  // emit only on press, not release
  }
  return false;
}
