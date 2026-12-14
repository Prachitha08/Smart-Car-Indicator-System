# Smart Vehicle Indicator & Safety Controller (SVISC)

A modular embedded-systems prototype for intelligent turn signaling, hazard indication, and driver feedback. Designed as a portfolio project with a clear path toward automotive-grade extensions.

> **Safety notice:** This is a low-voltage educational prototype, not an automotive-certified controller. Do not connect it directly to a vehicle harness, BCM, or 12 V lamps. Automotive deployment requires protected interfaces, load drivers, fusing, EMC validation, fail-safe design, and compliance testing.

## Why this project has future scope
- Modular state machine that can grow into steering-angle / lane-change detection.
- Non-blocking timing (`millis`) keeps the controller responsive.
- Input debouncing and deterministic state transitions.
- Optional audible feedback and diagnostics.
- Planned telemetry interface for CAN/OBD-II *read-only* integration (future work; not implemented).

## Current features
- Left, right, and hazard modes.
- One active turn direction at a time.
- Hazard mode overrides turn signals.
- Debounced momentary buttons.
- Non-blocking indicator flashing.
- Startup self-test blink.
- Serial diagnostic messages.
- Configurable flash timing and debounce interval.

## Hardware (prototype)
- Arduino Uno / Nano (ATmega328P)
- 3 momentary push buttons (left, right, hazard)
- 2 indicator LEDs + 220 Ω resistors
- Optional piezo buzzer + transistor driver (future enhancement)
- Breadboard, jumper wires

## Pin map
| Signal | Pin | Wiring |
|---|---:|---|
| Left button | D2 | Button between pin and GND |
| Right button | D3 | Button between pin and GND |
| Hazard button | D4 | Button between pin and GND |
| Left LED | D9 | Pin → 220 Ω → LED anode; cathode → GND |
| Right LED | D10 | Pin → 220 Ω → LED anode; cathode → GND |

Inputs use `INPUT_PULLUP`, so pressed is `LOW`.

## Build and run
1. Install Arduino IDE 2.x.
2. Open `src/svisc.ino`.
3. Select Arduino Uno/Nano and the correct serial port.
4. Upload the sketch.
5. Open Serial Monitor at **115200 baud**.
6. Press a button to toggle a mode. Hazard mode takes priority.

## Controls
- Tap LEFT: toggle left indicator; right is cleared.
- Tap RIGHT: toggle right indicator; left is cleared.
- Tap HAZARD: toggle both indicators; turn mode is cleared when hazard starts.
- Tap LEFT or RIGHT while hazard is active: ignored until hazard is turned off.

## Software architecture
- `Button` module: edge detection + debounce.
- `IndicatorController`: mode arbitration and outputs.
- Main loop: event polling and periodic non-blocking update.
- Serial diagnostics: mode transitions and startup.

## Repository layout
```text
SVISC/
├── README.md
├── LICENSE
├── docs/
│   ├── architecture.md
│   ├── wiring.md
│   └── roadmap.md
└── src/
    ├── svisc.ino
    ├── Button.h
    ├── Button.cpp
    ├── IndicatorController.h
    └── IndicatorController.cpp
```

## Future roadmap
### Phase 1 — current prototype
Button-controlled turn and hazard signals, debouncing, non-blocking timing, diagnostics.

### Phase 2 — driver feedback
Buzzer pulse, dashboard status LED, low-voltage warning, configurable flash frequency.

### Phase 3 — smart sensing
IMU-based turn intent research, steering-angle sensor interface, lane-change cancellation using sensor fusion (bench prototype only).

### Phase 4 — connected diagnostics
Bluetooth serial telemetry, event counters, fault logging, dashboard visualization.

### Phase 5 — automotive research
Read-only CAN data interface using an isolated/protected transceiver, bench validation, fault injection, EMC and safety analysis. No direct vehicle-control or lamp actuation without qualified automotive engineering.

## Testing checklist
- [ ] LEFT toggles only left LED.
- [ ] RIGHT toggles only right LED.
- [ ] LEFT and RIGHT never flash together unless hazard is active.
- [ ] HAZARD flashes both outputs.
- [ ] Hazard activation clears previous turn mode.
- [ ] Button bounce does not create repeated mode toggles.
- [ ] Outputs are off in idle.
- [ ] Serial monitor reports transitions.

## Resume-ready description
**Smart Vehicle Indicator & Safety Controller | Arduino, Embedded C++**
Designed a modular embedded controller for turn and hazard signaling with debounced inputs, non-blocking timing, state-based mode arbitration, startup diagnostics, and a documented roadmap for sensor-assisted signaling and telemetry.

## License
MIT. See `LICENSE`.
