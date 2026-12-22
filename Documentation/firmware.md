# ESP32 Firmware Implementation

## 1. Objective

The objective of the firmware is to collect environmental data from sensors connected to the ESP32, process the readings, transmit the data through MQTT, and control the irrigation pump based on soil moisture conditions.

## 2. Hardware and Pin Configuration

| Component | ESP32 GPIO | Purpose |
|---|---:|---|
| Soil Moisture (Potentiometer in Wokwi) | GPIO 34 | Simulated soil moisture input |
| DHT22 Sensor | GPIO 4 | Temperature and humidity |
| LDR Module (AO) | GPIO 35 | Light intensity |
| Relay Module | GPIO 25 | Irrigation pump control |

**Note:** A potentiometer is used in Wokwi to simulate the analog output of a soil moisture sensor. Actual soil moisture sensor integration can be performed during physical hardware implementation.

## 3. Software Libraries

The firmware uses the following libraries:

- `WiFi.h` – Connects the ESP32 to a Wi-Fi network.
- `PubSubClient.h` – Establishes MQTT communication.
- `DHT.h` – Reads temperature and humidity from the DHT22 sensor.

## 4. Wi-Fi and MQTT Communication

The ESP32 connects to the Wokwi Wi-Fi network using the `Wokwi-GUEST` SSID.

MQTT communication is established using the HiveMQ public MQTT broker.

- **Broker:** broker.hivemq.com
- **Port:** 1883
- **Sensor Data Topic:** `farm/node1/data`
- **Pump Status Topic:** `farm/node1/status`

The ESP32 publishes sensor readings in JSON format at regular intervals.

Example MQTT payload:

```json
{
  "temp": 24.0,
  "hum": 40.0,
  "soil": 1077,
  "light": 1001
}
```

## 5. Sensor Data Acquisition

The firmware collects the following parameters:

- Soil moisture: Analog reading from GPIO 34.
- Temperature: DHT22 temperature reading.
- Humidity: DHT22 humidity reading.
- Light intensity: Analog reading from GPIO 35.

The collected readings are processed and published through MQTT.

## 6. Automatic Irrigation Control

The firmware implements basic threshold-based irrigation control.

| Soil Moisture Reading | Pump Status |
|---|---|
| Below 1500 | ON |
| 1500 or above | OFF |

The relay is configured as an active-LOW output, meaning the relay is activated when the ESP32 sends a LOW signal.

The threshold is provisional and can be calibrated when testing with an actual soil moisture sensor.

## 7. Testing and Results

The firmware was tested using the Wokwi ESP32 simulation environment.

The following results were observed:

- Successful Wi-Fi connection.
- Successful MQTT broker connection.
- Continuous sensor data acquisition.
- Successful MQTT message publication.
- Changing soil moisture readings through the potentiometer.
- Automatic pump status changes based on the configured threshold.

## 8. Implementation Status

The ESP32 firmware and MQTT communication were successfully implemented and tested in simulation.

The irrigation control logic was verified through serial monitor output. Physical pump operation and real soil moisture sensor calibration remain part of hardware validation.