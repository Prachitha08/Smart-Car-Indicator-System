# Architecture

```text
Momentary switches
       │
       ▼
 Button (debounce + press edge)
       │ events
       ▼
 IndicatorController ─── Mode arbitration (OFF / LEFT / RIGHT / HAZARD)
       │
       ├── periodic non-blocking blink state
       ├── left output (D9)
       └── right output (D10)
              │
              ▼
         Serial diagnostics
```

## Design choices
- **No `delay()` in operational logic:** input polling remains responsive.
- **Single mode enum:** prevents contradictory turn states.
- **Debounced edge events:** one physical press maps to one event.
- **Separation of concerns:** button sampling is independent from indicator policy.
