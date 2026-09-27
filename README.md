  ## Author
  Om Patel, Computer Engineering Technology student at NAIT
  [GitHub](https://github.com/ommpatel142) · [LinkedIn](https://www.linkedin.com/in/om-patel-swe/)
  # IMU Fitness & Gesture Tracker

An end-to-end motion tracking system that counts exercise reps and recognizes hand gestures using an STM32 microcontroller and an IMU sensor.

> 🚧 **Status:** In development

## Overview

A wearable IMU streams motion data from an STM32 board to a PC, where Python detects reps and classifies gestures. Workouts are logged in a .NET app and analyzed over time.

**Data flow:**
IMU sensor → STM32 (I²C) → UART → Python processing → .NET workout app → Data analysis

## Hardware
- STM32 Nucleo-G0B1RE
- MPU6050 6-axis IMU (accelerometer + gyroscope)

## Tech Stack
| Part | Technology |
|------|------------|
| Firmware | C, SEGGER Embedded Studio, I²C, UART |
| Processing | Python, pyserial, NumPy |
| App | C# / .NET |
| Analysis | pandas, Jupyter |

## Repository Structure
- `firmware/`: STM32 code
- `python/`: serial capture, rep counting, gesture classification
- `dotnet/`: workout log app
- `analysis/`: notebooks and data analysis
- `docs/`: diagrams, wiring, screenshots

## Roadmap
- [ ] Stream test data from STM32 over UART
- [ ] Read MPU6050 over I²C
- [ ] Capture and plot data in Python
- [ ] Rep counting with peak detection
- [ ] Gesture classification
- [ ] .NET workout log app
- [ ] Data analysis of real workouts
