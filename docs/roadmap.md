# Product roadmap and future scope

| Extension | Value | Suggested implementation |
|---|---|---|
| Audible feedback | Driver confirmation | Piezo buzzer via suitable driver |
| Turn cancellation | Reduce forgotten indicators | Bench IMU / steering sensor research |
| Bluetooth telemetry | Mobile diagnostics | BLE module + structured serial events |
| Fault diagnostics | Detect disconnected LED/load in advanced prototype | Current sensing on protected low-voltage test load |
| CAN research | Vehicle data awareness | Isolated/protected CAN transceiver, read-only bench setup |
| Dashboard | Visual event history | Python/ web dashboard consuming serial telemetry |
| Validation | Reliability evidence | Test cases, fault injection, timing measurements |

Do not claim these features as implemented until built and tested. Automotive use requires professional safety engineering, validated hardware interfaces, and relevant standards/compliance.
