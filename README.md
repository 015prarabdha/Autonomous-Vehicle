# Autonomous Vehicle

Autonomous Vehicle is an Arduino Uno robot project that uses three I2C sonar sensors to detect nearby obstacles and control two drive motors. The sketch uses left, right, and front distance readings to choose forward movement, a turn using one motor, or a timed reverse-and-turn recovery sequence.

The project demonstrates sensor acquisition over I2C, PWM motor control, and rule-based obstacle avoidance. Distance readings are printed over serial for monitoring and troubleshooting.

## How it works

Each pass through `loop()` triggers and reads the left, right, and front sensors in sequence, waiting 200 ms after each trigger. It then prints the readings at 9600 baud and selects a motor action using an obstacle threshold of `30`.

The threshold uses the distance units returned by the sensors. The sonar models and their measurement units have not been confirmed.

### Navigation decisions

A reading of `30` or less counts as blocked. A reading above `30` counts as clear.

| Front | Left | Right | Motor action |
| --- | --- | --- | --- |
| Clear | Clear | Clear | Both motors forward |
| Clear | Blocked | Clear | Both motors forward |
| Clear | Clear | Blocked | Both motors forward |
| Clear | Blocked | Blocked | Both motors forward, then wait 2 seconds |
| Blocked | Clear | Clear | Right motor forward, then wait 2 seconds |
| Blocked | Clear | Blocked | Right motor forward, then wait 2 seconds |
| Blocked | Blocked | Clear | Left motor forward, then wait 2 seconds |
| Blocked | Blocked | Blocked | Run the recovery sequence |

With conventional differential-drive wiring, driving only the right motor turns the robot left; driving only the left motor turns it right. Actual direction depends on motor installation and wiring.

Motor outputs remain active during delays and subsequent sensor acquisition until another motor command changes them.

### Recovery sequence

When all three directions are blocked, `blocks3side()` performs these steps:

1. Stop both motors for 2 seconds.
2. Reverse both motors for 5 seconds.
3. Stop both motors for 2 seconds.
4. Read all three sensors again in `nested()`.
5. Choose a turn: if the left side is blocked, drive the left motor; otherwise, if the right side is blocked, drive the right motor; otherwise, drive the left motor.
6. Wait 2 seconds before returning to the main loop.

The recovery turn uses the left and right readings. The front reading is collected and printed, but does not affect that turn decision.

## Hardware connections

The target board is an **Arduino Uno** (`arduino:avr:uno`). The sketch defines the following motor-driver signals and sensor addresses:

| Component | Signal | Pin or address |
| --- | --- | --- |
| Right motor driver | Enable / PWM | Pin 6 |
| Right motor driver | Forward | Pin 2 |
| Right motor driver | Backward | Pin 8 |
| Left motor driver | Enable / PWM | Pin 5 |
| Left motor driver | Forward | Pin 12 |
| Left motor driver | Backward | Pin 13 |
| Left sonar | I2C address | `0x77` |
| Right sonar | I2C address | `0x39` |
| Front sonar | I2C address | `0x70` |

The sensors communicate through the board's SDA/SCL connections using `Wire`. The sketch sends command `0x51` and reads two bytes, combining the high byte and low byte into a range value. Confirm protocol, voltage, power, and wiring requirements against the actual sensor and motor-driver models; those models are not recorded in this project.

## Code guide

| Function | Responsibility |
| --- | --- |
| `setup()` | Initialize serial communication, I2C, and motor-control pins |
| `loop()` | Read distances, print them, and select the next motor action |
| `takeRangeReading()` | Send the range command to a sensor |
| `requestRange()` | Read a two-byte range; return zero when fewer than two bytes are available |
| `bothMotorsForward()` | Drive both motors forward |
| `leftMotorForward()` / `rightMotorForward()` | Drive one motor forward and disable the other |
| `stopMotor()` | Disable both motors |
| `reverse()` | Drive both motors backward |
| `blocks3side()` | Execute the timed recovery sequence |
| `nested()` | Refresh readings and choose the recovery turn |

Motor movement uses a PWM value of `250`. Direction is selected with each motor driver's forward and backward control pins.

## Project files

- `Autonomous_Vehicle/Autonomous_Vehicle.ino`: robot control sketch.
- `Autonomous Vehicle.code-workspace`: VS Code workspace.
- `arduino.cmd`: project-local Arduino CLI launcher.
- `build.cmd`: Arduino Uno build command.
- `.tools/`: local compiler, board packages, libraries, downloads, and caches.
- `.build/uno/`: generated build artifacts.

The `.tools/` and `.build/` directories are excluded by `.gitignore`.

## Build and monitor

The local development copy uses Arduino CLI **1.6.0** and Arduino AVR Boards **1.8.8**. The CLI archive was checked against its published SHA256 checksum. Compiler binaries and board packages are excluded from this repository.

For a fresh clone on Windows:

1. Download the Windows 64-bit ZIP for Arduino CLI 1.6.0 from the [official releases](https://github.com/arduino/arduino-cli/releases/tag/v1.6.0).
2. Extract it into `.tools/arduino-cli/` so the executable is at `.tools/arduino-cli/arduino-cli.exe`.
3. From the project directory, run `.\arduino.cmd core update-index`, then `.\arduino.cmd core install arduino:avr@1.8.8`.

From the project directory in PowerShell:

```powershell
.\arduino.cmd version
.\build.cmd
```

The build command compiles for the Uno with all compiler warnings enabled. To reinstall the board package if needed:

```powershell
.\arduino.cmd core update-index
.\arduino.cmd core install arduino:avr@1.8.8
```

For Arduino IDE, open `Autonomous_Vehicle/Autonomous_Vehicle.ino`, select Arduino Uno and its serial port, then verify and upload. Open Serial Monitor at **9600 baud** to inspect the `LEFT`, `RIGHT`, and `FRONT` readings. The `Wire` dependency is included in the installed AVR board package.

## Verification and current limitations

The latest clean build succeeded on **December 7, 2026**:

| Resource | Used | Available | Usage |
| --- | --- | --- | --- |
| Program storage | 5534 bytes | 32256 bytes | 17% |
| Global-variable RAM | 474 bytes | 2048 bytes | 23% |

The I2C read count is explicitly cast to `byte` to resolve the `Wire.requestFrom()` overload warning. The clean build reports unused-parameter warnings in Arduino core `new.cpp`. Hardware operation has not been verified.

The current control logic has these limitations:

- Sensor acquisition takes at least 600 ms per scan; movement delays further postpone new decisions.
- A missing sensor response returns zero and is treated as an obstacle. Three failed readings can therefore trigger recovery.
- I2C transmission status is not checked.
- Reversing runs for 5 seconds without checking distances, and the sketch has no rear-sensor input.
- If both sides remain blocked during recovery, the left-side check takes priority and commands a right turn.

These describe the existing behavior of the sketch.

Official reference: [Arduino CLI installation](https://docs.arduino.cc/arduino-cli/installation).
