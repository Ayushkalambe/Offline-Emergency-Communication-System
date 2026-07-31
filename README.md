# Offline-Emergency-Communication-System
An ESP32 and LoRa based Offline Emergency Communication System for disaster-affected areas featuring multi-hop communication, GPS tracking, offline SOS portal, and rescue coordination dashboard.
# Offline Emergency Communication System

## Overview

This project is an ESP32 and LoRa based offline emergency communication system designed for disaster-affected areas where mobile networks and internet services are unavailable.

Victims connect to a nearby ESP32 device through Wi-Fi, submit an SOS request via an offline web portal, and the message is forwarded using LoRa multi-hop communication until it reaches the rescue command center.

The rescue dashboard displays the victim's GPS location and emergency information, enabling faster rescue operations.

---

## Features

- Offline Wi-Fi SOS Portal
- ESP32 Access Point
- DNS Captive Portal
- GPS Location Sharing
- LoRa Multi-hop Communication
- SOS Button
- LED & Buzzer Notification
- Rescue Dashboard
- Smart SOS Prioritization
- Solar Powered Relay Nodes (Future Enhancement)

---

## Hardware

- ESP32 DevKit V1
- SX1278 LoRa Module (433 MHz)
- NEO-6M GPS Module
- 18650 Battery
- TP4056 Charging Module
- MT3608 Boost Converter
- Active Buzzer
- Push Button
- LED
- Laptop (Rescue Dashboard)

---

## Software

- Arduino IDE
- Python
- SQLite
- HTML/CSS/JavaScript
- Leaflet.js
- ArduinoJson
- TinyGPS++
- LoRa Library

---

## Project Structure

```
Offline-Emergency-Communication-System/
│
├── transmitter/
├── receiver/
├── dashboard/
├── docs/
├── hardware/
└── README.md
```

---

## Team

- Ayush Kalambe

---

## License

MIT License
