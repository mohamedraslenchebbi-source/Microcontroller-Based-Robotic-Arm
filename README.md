# Microcontroller-Based Robotic Arm

A 5-DOF robotic arm simulation developed using an ESP32 microcontroller and servo motors in the Wokwi environment. The project focuses on embedded programming, inverse kinematics, smooth motion control, and automated pick-and-place operations.

> **Project status:** Simulation completed. Physical implementation and 3D mechanical design are not yet included.

## Project Overview

This project demonstrates the control of a robotic arm using an ESP32 and five servo motors. The system is designed to perform basic robotic movements, calculate reachable target positions, and execute an automated pick-and-place sequence.

The simulation was developed and tested using Wokwi.

## Features

- Control of five servo motors.
- Smooth servo movement.
- Inverse kinematics for a planar two-link arm.
- Target reachability verification.
- Independent gripper open/close control.
- Automatic pick-and-place sequence.
- Software-based emergency stop.
- Emergency stop reset functionality.
- Serial Monitor command interface.

## System Architecture

### Hardware Configuration

| Component | Configuration |
|---|---|
| Microcontroller | ESP32 DevKit |
| Simulation platform | Wokwi |
| Actuators | 5 servo motors |
| Programming language | C++ |
| Servo library | ESP32Servo |

### Servo Pin Mapping

| Joint | ESP32 GPIO |
|---|---:|
| Base | GPIO 13 |
| Shoulder | GPIO 12 |
| Elbow | GPIO 14 |
| Wrist | GPIO 27 |
| Gripper | GPIO 26 |

## Kinematic Model

The robotic arm uses a planar two-link model for inverse kinematics calculations.

| Parameter | Value |
|---|---:|
| Upper arm length (L1) | 120 mm |
| Forearm length (L2) | 100 mm |

The inverse kinematics algorithm calculates the shoulder and elbow angles required to reach a target position.

The theoretical radial workspace is:

- Minimum reach: 20 mm
- Maximum reach: 220 mm

The actual reachable workspace also depends on joint-angle and servo constraints.

**Important:** In this implementation, inverse kinematics controls only the shoulder and elbow joints. The base and wrist remain at fixed positions.

## Pick-and-Place Operation

The automatic pick-and-place routine performs the following sequence:

1. Open the gripper.
2. Move to the pickup position (150, 100) mm.
3. Close the gripper.
4. Move to the placement position (100, 150) mm.
5. Open the gripper.
6. Return to the initial state.

## Emergency Stop

A software-based emergency stop can interrupt servo movement and abort the pick-and-place sequence.

- Press `S` to activate the emergency stop.
- Press `R` to reset the system.

The system blocks normal commands while the emergency stop is active.

> This is a software simulation feature, not a physical safety circuit.

## Serial Monitor Commands

| Command | Function |
|---|---|
| `P` | Start automatic Pick & Place |
| `S` | Activate Emergency Stop |
| `R` | Reset Emergency Stop |
| `O` | Open gripper |
| `C` | Close gripper |
| `X,Y` | Move to a target coordinate |
| `H` | Display help menu |

Example:

```text
150,100
```

## Simulation Results

The following target positions were tested:

| Target Position (mm) | Shoulder Servo | Elbow Servo | Result |
|---|---:|---:|---|
| (150, 100) | 92° | 160° | Reachable |
| (200, 50) | 85° | 131° | Reachable |
| (250, 50) | — | — | Unreachable |

Additional tests validated:

- Servo initialization and control.
- Smooth movement.
- Gripper opening and closing.
- Automatic pick-and-place execution.
- Emergency stop during movement.
- Emergency stop interruption during pick-and-place.
- System reset and recovery.

## Simulation Screenshots

### Wokwi Simulation Overview

![Wokwi simulation overview](images/wokwi_overview.png)

### Serial Monitor Interface

![Robotic arm menu](images/robotic_arm_menu.png)

### Pick-and-Place Operation

![Pick and place operation](images/pick_and_place.png)

### Servo Sound Feedback

![Servo sound feedback](images/servo_sound_feedback.png)

### Emergency Stop Test

![Emergency stop test](images/emergency_stop.png)

## Technologies Used

- ESP32
- C++
- ESP32Servo Library
- Wokwi Simulator
- Inverse Kinematics
- Embedded Systems
- Serial Communication
- Servo Motor Control

## Project Structure

```text
Microcontroller-Based-Robotic-Arm/
│
├── robotic_arm.ino
├── diagram.json
├── libraries.txt
│
├── images/
│   ├── wokwi_overview.png
│   ├── robotic_arm_menu.png
│   ├── pick_and_place.png
│   ├── servo_sound_feedback.png
│   └── emergency_stop.png
│
├── docs/
│
└── README.md
```

## Limitations and Future Improvements

The current project is focused on simulation. Future development may include:

- 3D mechanical design and CAD modeling.
- Physical prototype development.
- Hardware-based emergency stop circuit.
- More advanced inverse kinematics.
- Additional motion trajectories.
- Real-world pick-and-place testing.

## Author

**Mohamed Raslen CHEBBI**

Mechatronics Engineering | Robotics | Embedded Systems | AI

[GitHub Profile](https://github.com/mohamedraslenchebbi-source)
