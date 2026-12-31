# Wiring and Build Log

October 26–27, 2026 build configuration, from the project report and bench notes.

## Signal wiring

| Driver input | UNO pin | Recorded breadboard hole | Purpose |
| --- | --- | --- | --- |
| AIN1 | D2 | I12 | Motor A direction |
| AIN2 | D3 | I11 | Motor A direction |
| PWMA | D5 | I10 | Motor A PWM |
| STBY | D4 | I13 | Driver enable |
| BIN1 | D7 | I14 | Motor B direction |
| BIN2 | D8 | I15 | Motor B direction |
| PWMB | D6 | I16 | Motor B PWM |

## Power and motor outputs

| Breadboard hole | Connection |
| --- | --- |
| C10 | Switched AA pack positive → VM (motor power) |
| C11 | Arduino 5 V → VCC (driver logic) |
| C12 | Arduino GND → driver ground |
| C17 | AA pack negative → driver ground |
| C13 / C14 | Motor A leads → AO1 / AO2 |
| C15 / C16 | Motor B output pair → BO1 / BO2 |

The corrected map placed the driver's legs in breadboard rows D and H, with jumpers on the corresponding C and I holes. These hole numbers describe the October breadboard placement — always check the labels on the actual module for orientation before applying power.

## Build timeline

- **Oct 22** — Defined the project scope: an autonomous material-transport and inspection rover concept (stations A → B → C → home, payload, obstacle stop/resume). First milestone: a predictable two-motor drivetrain.
- **Oct 26** — Parts in hand. Blink sketch (200 ms on / 800 ms off) confirmed the programming setup (USB-C, COM3), then a single-motor sketch.
- **Oct 27** — Motor A checked directly with the battery pack; driver orientation corrected; first driver-controlled spin. Motor B added, its direction corrected in the sketch, movement commands tested.
- **Oct 29** — Two-deck layout, board mounting, cable management, and sensor placement planned.
- **Dec 14** — Rover became the lead engineering project on the résumé.

## Validation record

| Test | Result |
| --- | --- |
| Blink upload | Programming chain verified |
| Motor A direct battery test | Wheel moved — motor and pack OK, fault isolated to driver/connections |
| Motor A through driver (after orientation fix) | Spun under Arduino control, 2 s on / 2 s off, PWM 150 |
| Both motors | Initially opposite travel directions; Motor B reversed in software (BIN1 LOW, BIN2 HIGH) |
| Forward / stop / reverse | Verified drivetrain commands, 2 s runs with 1 s stops |
| Steering, floor route, payload, obstacle response | Not yet tested |

## Design plans (not yet built)

- Two-deck chassis: motors, battery, driver, and power wiring below; Arduino and sensors above (M3 standoffs, cable management).
- HC-SR04 ultrasonic sensor for obstacle detection; IR sensors for line following.
- Planning targets (unmeasured): ≥500 g payload, station stop within ±5 cm, obstacle detection ≥20 cm, route under 60 s, ≥90% successful runs, ≥20 min runtime, 30–50 trial test program with Excel analysis.
