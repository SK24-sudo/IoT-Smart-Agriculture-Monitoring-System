# IoT-Enabled Smart Agriculture Monitoring System 🌱

An IoT-based agricultural monitoring and irrigation automation prototype developed using ESP32, MQTT, Node-RED, ThingSpeak and MATLAB.

## Project Overview

The system monitors important environmental parameters and demonstrates automated irrigation decision-making using sensor readings and weather forecast information.

The objective is to support efficient water management through real-time monitoring, cloud connectivity and data-driven agricultural decisions.

## Technologies Used

- ESP32 and Arduino C++
- Wokwi IoT Simulator
- MQTT and EMQX Broker
- Node-RED Dashboard 2.0
- ThingSpeak Cloud
- MATLAB
- Open-Meteo Weather API
- JavaScript

## Implemented Features

- Soil moisture monitoring
- Temperature and humidity monitoring
- Light intensity monitoring
- MQTT-based sensor communication
- Real-time Node-RED dashboard
- Historical sensor data visualization
- Manual and automatic irrigation control
- Low soil moisture alerts
- Weather forecast integration
- ThingSpeak cloud data storage
- MATLAB-based soil moisture trend analysis

## System Architecture

ESP32 → Wi-Fi → MQTT Broker → Node-RED Dashboard

ESP32 → HTTP → ThingSpeak → MATLAB Analytics

Weather API → Node-RED Automation → MQTT Pump Control

## Irrigation Logic

The prototype uses a configured soil moisture threshold of 1500.

Node-RED additionally considers light intensity and forecast rainfall before issuing irrigation commands.

## Future Enhancements

- Soil pH and EC monitoring
- Ultrasonic water-level monitoring
- LoRa-based communication
- Solar-powered deployment
- TinyML-based crop health classification
- Weatherproof hardware enclosure

## Demonstration

Demo Video: [INSERT VIDEO LINK]

Node-RED Dashboard: [INSERT DASHBOARD LINK IF PUBLICLY ACCESSIBLE]

## Implementation Status

The current prototype was developed and validated using Wokwi simulation and software-based testing.

Physical sensor calibration, outdoor deployment and battery performance testing remain future validation activities.

## Acknowledgement

I sincerely thank my mentor, Umesh Yadav, for his guidance and for providing me with this meaningful project opportunity.

This experience helped me strengthen my technical skills, problem-solving abilities and confidence in applying IoT concepts practically.

## Author

Developed as part of the IoT project learning experience.