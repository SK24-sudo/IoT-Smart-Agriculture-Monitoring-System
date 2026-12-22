# IoT-Enabled Smart Agriculture Monitoring System

## 1. Project Overview

The IoT-Enabled Smart Agriculture Monitoring System is designed to monitor environmental conditions in agricultural fields and automate irrigation based on soil moisture levels.

The system uses an ESP32 microcontroller to collect sensor readings and transmit them through MQTT to a Node-RED platform for monitoring, data processing and automation.

## 2. System Architecture

The system follows a field-to-cloud architecture.

**Data Flow:**

Sensors → ESP32 → Wi-Fi → MQTT Broker → Node-RED → Dashboard and Rule Engine → Relay → Water Pump

### Architecture Diagram

```text
       AGRICULTURAL FIELD
               |
       +-------+-------+
       |       |       |
      Soil    DHT11    LDR
    Moisture  Sensor  Sensor
     Sensor
       |       |       |
       +-------+-------+
               |
               v
          +---------+
          |  ESP32  |
          |   MCU   |
          +---------+
               |
             Wi-Fi
               |
               v
        +--------------+
        | MQTT Broker  |
        |  Mosquitto   |
        +--------------+
               |
               v
          +----------+
          | Node-RED |
          +----------+
               |
        +------+------+
        |             |
        v             v
    Dashboard    Rule Engine
                      |
                      v
                 ESP32 Control
                      |
                      v
                 Relay Module
                      |
                      v
                  Water Pump
```

## 3. Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main microcontroller with Wi-Fi connectivity |
| Capacitive Soil Moisture Sensor | Measures soil moisture levels |
| DHT11/DHT22 | Measures temperature and humidity |
| LDR | Detects ambient light intensity |
| Relay Module | Controls the water pump |
| Water Pump | Provides irrigation when required |
| Power Supply | Supplies electrical power to the system |

Optional components:
- DS18B20: Soil temperature measurement.
- BH1750: Accurate light intensity measurement.

## 4. Software and Technologies

| Technology | Purpose |
|---|---|
| Wokwi | ESP32 and sensor simulation |
| Arduino C++ | ESP32 programming |
| Wi-Fi | Wireless communication |
| MQTT | Message communication protocol |
| Mosquitto | MQTT message broker |
| Node-RED | Data processing and automation |
| Node-RED Dashboard | Real-time monitoring interface |
| ThingSpeak | Optional cloud data storage and visualization |

## 5. Communication Architecture

The ESP32 collects readings from the connected sensors and publishes the information to an MQTT topic through Wi-Fi.

The MQTT broker receives the published messages and makes them available to subscribed clients.

Node-RED subscribes to the MQTT topic, processes incoming sensor data and displays the readings on a dashboard.

## 6. Automation Logic

The system uses soil moisture readings to determine irrigation requirements.

Proposed automation:

1. Read soil moisture values periodically.
2. Compare the readings against a predefined threshold.
3. If soil moisture falls below the threshold, activate the water pump.
4. If soil moisture reaches the desired level, deactivate the pump.
5. Display sensor readings and pump status on the dashboard.

Temperature, humidity and light intensity are monitored to provide additional environmental information.

## 7. Power Architecture

The system can operate using a regulated 5V power supply.

A future deployment may use:
- Solar panel.
- Li-ion battery.
- TP4056 charging module.
- Voltage regulation circuit.

## 8. Expected Outcomes

- Real-time environmental monitoring.
- Wireless sensor data transmission.
- Remote monitoring through a dashboard.
- Automated irrigation based on soil moisture.
- Reduced unnecessary water consumption.
- A scalable architecture for smart agriculture.

## 9. Implementation Status

This document describes the proposed system architecture.

Hardware simulation, MQTT communication, dashboard development, automation and testing will be completed and documented in the subsequent implementation steps.