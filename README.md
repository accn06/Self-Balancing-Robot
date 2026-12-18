# Self-Balancing Robot

A two-wheeled robot that balances itself using PID control on an Arduino. Built by a 5-person team for a second-year engineering module at the University of Warwick (Oct to Dec 2025).

**Result:** balancing time went from 4–5 s to over 10 s, across multiple surfaces.

**My contribution:** I co-wrote the control code with a teammate, from the first version to the final working one, and did the mathematical modelling behind the controller.

## How it works

1. An IMU measures the robot's tilt, and the reading is filtered.
2. A PID controller compares the tilt with the upright position every 5 ms.
3. The Arduino drives the motors through an H-bridge to correct the error.
4. A failsafe stops the motors if the robot tilts too far, which means it has fallen.

## Hardware

| Part | Used for |
|---|---|
| Arduino Leonardo | Runs the control loop |
| GY-521 IMU | Measures tilt |
| Motor shield with L293B H-bridge | Drives the two DC motors |
| 7.2 V battery | Powers the motors, and the electronics through a 5 V regulator |
| Laser-cut acrylic and 3D-printed casing | Holds the electronics and battery |

## Tuning

We simulated the robot in Simulink before testing on hardware, then compared two tuning methods:

| Method | Behaviour on the robot |
|---|---|
| Ziegler–Nichols | Aggressive, with intense vibration around the balance point |
| Tyreus–Luyben | Smoother, with less overshoot and vibration. Used in the final version |

The critical gain was 132, with 27 oscillations observed in 8 s.

## What made the biggest difference

Turning the structure upside down so the battery sat on top. This raised the centre of mass, and balancing time rose from 4–5 s to over 10 s.

## What I would improve

- Better sensor filtering
- Further PID tuning
- Easier access to the electronics for charging and repairs
