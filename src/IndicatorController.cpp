#include "IndicatorController.h"

IndicatorController::IndicatorController(uint8_t leftPin, uint8_t rightPin,
                                         unsigned long flashMs)
    : leftPin_(leftPin), rightPin_(rightPin), flashMs_(flashMs),
      lastFlipAt_(0), mode_(SignalMode::OFF), phaseOn_(false) {}

void IndicatorController::begin() {
  pinMode(leftPin_, OUTPUT);
  pinMode(rightPin_, OUTPUT);
  digitalWrite(leftPin_, LOW);
  digitalWrite(rightPin_, LOW);
  lastFlipAt_ = millis();

  // Brief visual startup check; operational loop remains non-blocking.
  digitalWrite(leftPin_, HIGH);
  digitalWrite(rightPin_, HIGH);
  delay(120);
  digitalWrite(leftPin_, LOW);
  digitalWrite(rightPin_, LOW);
  Serial.println(F("[BOOT] SVISC controller initialized"));
}

void IndicatorController::setMode(SignalMode next,
                                  const __FlashStringHelper* label) {
  mode_ = next;
  phaseOn_ = false;
  lastFlipAt_ = millis();
  Serial.print(F("[MODE] "));
  Serial.println(label);
}

void IndicatorController::toggleLeft() {
  setMode(mode_ == SignalMode::LEFT ? SignalMode::OFF : SignalMode::LEFT,
          mode_ == SignalMode::LEFT ? F("OFF") : F("LEFT"));
}

void IndicatorController::toggleRight() {
  setMode(mode_ == SignalMode::RIGHT ? SignalMode::OFF : SignalMode::RIGHT,
          mode_ == SignalMode::RIGHT ? F("OFF") : F("RIGHT"));
}

void IndicatorController::toggleHazard() {
  setMode(mode_ == SignalMode::HAZARD ? SignalMode::OFF : SignalMode::HAZARD,
          mode_ == SignalMode::HAZARD ? F("OFF") : F("HAZARD"));
}

void IndicatorController::update(unsigned long now) {
  if (mode_ == SignalMode::OFF) {
    phaseOn_ = false;
  } else if (now - lastFlipAt_ >= flashMs_) {
    lastFlipAt_ = now;
    phaseOn_ = !phaseOn_;
  }

  const bool leftActive = mode_ == SignalMode::LEFT ||
                          mode_ == SignalMode::HAZARD;
  const bool rightActive = mode_ == SignalMode::RIGHT ||
                           mode_ == SignalMode::HAZARD;

  digitalWrite(leftPin_, leftActive && phaseOn_ ? HIGH : LOW);
  digitalWrite(rightPin_, rightActive && phaseOn_ ? HIGH : LOW);
}
