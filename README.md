  ## Author
  Om Patel, Computer Engineering Technology student at NAIT
  [GitHub](https://github.com/ommpatel142) · [LinkedIn](https://www.linkedin.com/in/om-patel-swe/)
  # IMU Fitness & Gesture Tracker

An end-to-end motion tracking system that counts exercise reps and recognizes hand gestures using an STM32 microcontroller and an IMU sensor.

> **Status:** In development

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

### v1: Motion (in progress)
- [x] Stream test data from STM32 over UART
- [x] Python data simulator matching firmware output
- [x] Live plot of IMU data
- [x] Rep counter (moving average + hysteresis)
- [ ] Read MPU6050 over I²C
- [ ] Fixed sample rate using a hardware timer
- [ ] Step counting
- [ ] Gesture classification

### v2: Heart
- [ ] MAX30102 on the same I²C bus
- [ ] Heart rate and HRV

### v3: Wireless
- [ ] Bluetooth + battery

### v4: Insights
- [ ] .NET workout and recovery app
- [ ] Sleep detection
- [ ] Strain and recovery scores
- [ ] Data analysis of real workouts
