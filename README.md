# Smart Accident Detection & Emergency Alert System (IoT-Based)

An IoT-based system that automatically detects vehicle accidents using motion sensing and sends real-time emergency alerts with the crash location to help reduce emergency response time.

## Overview
Road accidents often go unreported for critical minutes due to lack of immediate communication. This project uses an accelerometer/gyroscope to detect sudden impact events (crashes) and instantly transmits the vehicle's GPS location to an emergency contact or monitoring server.

## Hardware Used
- ESP8266 (Wi-Fi enabled microcontroller)
- MPU6050 (Accelerometer + Gyroscope)
- Neo-6M GPS Module
- Power supply / battery pack

## How It Works
1. MPU6050 continuously monitors acceleration across all 3 axes.
2. When acceleration magnitude crosses a defined impact threshold (simulating a crash), the system flags a potential accident.
3. GPS module fetches the current latitude/longitude.
4. ESP8266 sends an HTTP POST request with the location data to a server/emergency endpoint (can be extended to SMS via GSM module).

## Key Features
- Real-time crash detection using accelerometer data
- Automatic GPS location fetch on impact
- WiFi-based emergency alert transmission
- Debounce logic to avoid false positives

## Circuit Connections
| Component | ESP8266 Pin |
|-----------|-------------|
| MPU6050 SDA | D2 |
| MPU6050 SCL | D1 |
| GPS TX | D3 |
| GPS RX | D4 |

## Future Improvements
- Add GSM module for SMS alerts without WiFi dependency
- Add a manual panic button
- Mobile app integration for live tracking

## Tech Stack
`Embedded C/C++` `ESP8266` `MPU6050` `GPS` `IoT` `Arduino IDE`
