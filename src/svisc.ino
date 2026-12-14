#include "Button.h"
#include "IndicatorController.h"

// Arduino Uno/Nano pin assignment
constexpr uint8_t LEFT_BUTTON_PIN = 2;
constexpr uint8_t RIGHT_BUTTON_PIN = 3;
constexpr uint8_t HAZARD_BUTTON_PIN = 4;
constexpr uint8_t LEFT_OUTPUT_PIN = 9;
constexpr uint8_t RIGHT_OUTPUT_PIN = 10;
constexpr unsigned long FLASH_INTERVAL_MS = 500;

Button leftButton(LEFT_BUTTON_PIN);
Button rightButton(RIGHT_BUTTON_PIN);
Button hazardButton(HAZARD_BUTTON_PIN);
IndicatorController indicators(LEFT_OUTPUT_PIN, RIGHT_OUTPUT_PIN,
                               FLASH_INTERVAL_MS);

void setup() {
  Serial.begin(115200);
  leftButton.begin();
  rightButton.begin();
  hazardButton.begin();
  indicators.begin();
  Serial.println(F("SVISC ready | LEFT D2 | RIGHT D3 | HAZARD D4"));
}

void loop() {
  const unsigned long now = millis();

  // Hazard has priority if multiple buttons are pressed in the same loop.
  const bool hazardPressed = hazardButton.update(now);
  const bool leftPressed = leftButton.update(now);
  const bool rightPressed = rightButton.update(now);

  if (hazardPressed) {
    indicators.toggleHazard();
  } else if (leftPressed) {
    if (indicators.mode() != SignalMode::HAZARD) indicators.toggleLeft();
  } else if (rightPressed) {
    if (indicators.mode() != SignalMode::HAZARD) indicators.toggleRight();
  }

  indicators.update(now);
}
