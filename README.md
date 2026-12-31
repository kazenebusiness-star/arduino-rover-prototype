# Arduino Rover Prototype

A two-wheel-drive rover built with an **Arduino UNO R4 Minima**, a **TB6612FNG dual motor driver**, and two geared DC motors — my first robotics project (October 2026).

![Bench test of the rover drivetrain](media/photos/bench-test.jpg)

## What it does

The prototype verifies the drivetrain stage of a planned autonomous material-transport and inspection rover: both motors respond predictably to **forward, stop, and reverse** commands through the motor driver, with coordinated wheel direction.

The longer-term concept is a rover that follows a marked route between stations, carries a payload, stops for obstacles, and resumes when clear. Steering, autonomous routing, payload, and obstacle response are future work — they are not claimed as completed here.

## Hardware

| Part | Role |
| --- | --- |
| Arduino UNO R4 Minima | Runs the control sketch; sends direction, PWM, and standby signals |
| TB6612FNG motor driver | Drives both DC motor channels (two direction inputs + PWM per channel, STBY enable) |
| 2× yellow TT geared DC motors | Left and right wheel drive |
| 2WD acrylic chassis | Mounting platform with wheels and caster |
| Switched 4×AA battery holder | Motor power (VM); Arduino supplies driver logic voltage (VCC), grounds shared |
| Breadboard + Dupont jumpers | Temporary connections during the build |

![Parts laid out before assembly](media/photos/parts-layout.jpg)

## Wiring

| Driver input | Arduino pin | Purpose |
| --- | --- | --- |
| AIN1 / AIN2 | D2 / D3 | Motor A direction |
| PWMA | D5 | Motor A speed (PWM) |
| BIN1 / BIN2 | D7 / D8 | Motor B direction |
| PWMB | D6 | Motor B speed (PWM) |
| STBY | D4 | Driver enable |

Power: battery pack positive → VM, Arduino 5 V → VCC, shared ground. Motor A → AO1/AO2, Motor B → BO1/BO2.

> Note: during the original build the driver was first installed in the opposite orientation from the pin map being used. The breadboard assignments were corrected to match the module's actual pin order. If you rebuild this, check the labels on your module before applying power.

Full breadboard hole-by-hole map: [docs/wiring-and-build-log.md](docs/wiring-and-build-log.md)

## Code

[`code/rover_drivetrain/rover_drivetrain.ino`](code/rover_drivetrain/rover_drivetrain.ino) runs a repeating forward → stop → reverse → stop sequence at PWM 150.

This sketch is a **reconstruction from the documented pin map and test settings** — the original October sketch file was not recovered. Motor B's direction inputs are intentionally reversed in software (BIN1 LOW / BIN2 HIGH for forward) because the two motors face opposite directions on the chassis.

## Debugging: the two fixes

1. **One motor wouldn't turn through the driver.** A direct battery test proved the motor and pack could produce motion, which isolated the problem to the driver connections. The TB6612FNG was oriented opposite to the map in use; correcting the assignments to the module's real pin order got Motor A spinning under Arduino control (2 s on / 2 s off at PWM 150).
2. **The wheels fought each other.** With both motors running, their rotations produced opposite travel directions. Reversing Motor B in software made both wheels drive the rover the same way.

The method mattered as much as the fixes: Blink test to verify programming, direct battery test to verify the motor, single-channel test to verify the control chain, then combine channels and resolve direction — controlling one variable at a time across hardware and software.

## Media

- [Bench test video](media/videos/bench-test.mp4) — drivetrain responding on the bench
- [Labeled parts layout](media/photos/labeled-parts.jpg)
- [Full project report (PDF)](docs/Arduino-Rover-Project-Report.pdf) — timeline, wiring record, validation, and design plans

## Status and next steps

**Verified:** individual motor control, coordinated wheel direction, forward/stop/reverse drivetrain commands on the bench.

**Not yet done:** measured floor runs, steering, line following, obstacle detection, payload testing.

Planned next steps: two-deck layout for board and sensors, HC-SR04 ultrasonic obstacle detection, IR line-following sensors, and a measured test program (route time, reliability, payload, runtime).

---

*Kaleb Azene · Applied Physics, Dual-Degree Engineering Program, Morehouse College*
