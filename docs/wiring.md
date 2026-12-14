# Wiring

## Buttons
Connect one side of each normally-open momentary button to the assigned digital pin and the other side to GND:
- LEFT: D2 ↔ button ↔ GND
- RIGHT: D3 ↔ button ↔ GND
- HAZARD: D4 ↔ button ↔ GND

The firmware uses internal pull-ups (`INPUT_PULLUP`); pressed reads LOW.

## LEDs
- D9 → 220 Ω resistor → left LED anode; cathode → GND.
- D10 → 220 Ω resistor → right LED anode; cathode → GND.

Use a common Arduino ground. Check LED polarity. Keep the prototype at board logic voltage.
