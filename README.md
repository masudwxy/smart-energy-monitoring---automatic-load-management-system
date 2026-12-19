# Smart Energy Monitoring & Intelligent Automatic Load Management System

**Real-Time Energy Monitoring, Priority-Based Load Control and Automatic Overload Protection**

## Overview

This project aims to develop an Arduino-based smart energy monitoring and intelligent load management system.

The system monitors voltage and current, calculates real-time power and accumulated energy consumption, and automatically manages connected electrical loads based on predefined overload thresholds.

A priority-based control mechanism will disconnect lower-priority loads first during overload conditions while maintaining higher-priority loads whenever possible.

The initial implementation will use a safe 12V DC prototype.

## Key Features

1. Real-time voltage monitoring
2. Current monitoring using ACS712 5A
3. Instantaneous power calculation
4. Accumulated energy consumption calculation
5. Adjustable overload threshold
6. Automatic overload detection
7. Priority-based automatic load cut-off
8. Individual load control
9. 16×2 I2C LCD display
10. Green, yellow and red status indicators
11. Audible buzzer warning
12. Arduino Serial Monitor monitoring
13. Peak power monitoring
14. Estimated energy-cost calculation

## Hardware Components

| No. | Component | Quantity |
|---|---|---:|
| 1 | Arduino UNO R3 | 1 |
| 2 | ACS712 5A Current Sensor | 1 |
| 3 | 0–25V Voltage Sensor | 1 |
| 4 | 2-Channel Relay Module | 1 |
| 5 | 12V DC Power Adapter | 1 |
| 6 | 12V DC Fan | 2 |
| 7 | 16×2 I2C LCD | 1 |
| 8 | 10K Potentiometer | 1 |
| 9 | 5V Active Buzzer | 1 |
| 10 | Status LEDs | 3 |
| 11 | Push Buttons | 3 |
| 12 | Breadboard and Jumper Wires | Required |

## Load Priority Management

- **Load 1:** Larger 12V DC Fan – High Priority
- **Load 2:** Smaller 12V DC Fans – Low Priority

During overload conditions, the lower-priority load will be disconnected first.

## Development Stages

1. Arduino and sensor setup
2. Voltage and current measurement
3. Power and energy calculation
4. Relay-based load control
5. Overload protection
6. Priority-based load management
7. LCD and user interface integration
8. Physical prototype development
9. Testing and debugging

## Repository Contents

- `Arduino_Code/` – Arduino source code
- `Circuit_Diagrams/` – Circuit and block diagrams
- `Hardware/` – Component details and wiring documentation
- `Documentation/` – Project proposal and reports
- `Images/` – Prototype and testing photographs

## Safety Note

The prototype operates using a regulated 12V DC power adapter supplied from a standard 220–240V AC mains outlet. The adapter converts the AC mains voltage into 12V DC, which powers the prototype.
