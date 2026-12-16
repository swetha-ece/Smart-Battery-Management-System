Smart Battery Management and Health Estimation System

Project Overview

This project presents a simulation-based Smart Battery Management and Health Estimation System using ESP32 and Embedded C. It monitors simulated battery parameters and displays battery status through an LCD.

Objectives

- Monitor battery voltage and current.
- Monitor temperature.
- Estimate State of Charge (SoC).
- Demonstrate sample State of Health (SoH).
- Identify abnormal operating conditions.
- Provide visual and audio alerts.

Components Used

- ESP32 Development Board
- 3 Potentiometers
- 16x2 I2C LCD
- Green, Yellow and Red LEDs
- Buzzer
- Resistors

Software Tools

- Wokwi Simulator
- Arduino IDE compatible code
- Embedded C
- GitHub

Working Principle

The ESP32 reads simulated voltage, current and temperature inputs using its ADC pins. It calculates an estimated battery State of Charge and displays the readings on the LCD.

Based on predefined thresholds, the system identifies Normal, Warning and Critical conditions. LEDs and a buzzer indicate the detected status.

Features

- Simulated battery parameter monitoring
- SoC estimation
- Sample SoH calculation
- Fault detection
- LCD-based monitoring
- LED and buzzer alerts

Project Files

- "sketch.ino" – ESP32 program
- "diagram.json" – Wokwi circuit configuration
- "libraries.txt" – Required library
- "README.md" – Project documentation

Important Note

This is an educational simulation project. SoC is estimated using a simplified voltage-based formula, and SoH is represented using a sample capacity value. These are not real battery measurements or validated battery protection functions.

Future Enhancements

- IoT-based remote monitoring
- Real battery sensor integration
- Improved SoC and SoH estimation
- Data logging and graphical analysis

## Simulation Link

Try the project simulation here:

[Open Wokwi Simulation](https://wokwi.com/projects/483554936108283905)

## GitHub Repository

[View Source Code](https://github.com/swetha-ece/Smart-Battery-Management-System)

Author

Swetha
Electronics and Communication Engineering


