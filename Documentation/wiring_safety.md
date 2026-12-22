# Step 2 – Wiring and Safety

## 1. Objective

The objective is to establish safe electrical connections between the ESP32 microcontroller, environmental sensors and relay module.

## 2. Component Connections

| Component | ESP32 Connection |
|---|---|
| Soil Moisture AO | GPIO 34 |
| Soil Moisture VCC | 3.3V |
| Soil Moisture GND | GND |
| DHT22 DATA | GPIO 4 |
| DHT22 VCC | 3.3V |
| DHT22 GND | GND |
| LDR Voltage Divider Output | GPIO 35 |
| Relay IN | GPIO 25 |
| Relay VCC | 5V |
| Relay GND | GND |

## 3. Sensor Wiring

The capacitive soil moisture sensor provides an analog output connected to GPIO 34.

The DHT22 sensor communicates with the ESP32 through GPIO 4 and measures temperature and humidity.

The LDR uses a voltage divider circuit with a 10 kΩ resistor. Its output is connected to GPIO 35 to measure ambient light variations.

## 4. Relay and Pump Control

The relay module is connected to GPIO 25 and acts as an electrically controlled switch.

An external power supply is used for the water pump. The relay contacts control the pump's power connection.

An optocoupled relay module is preferred for electrical isolation.

## 5. Electrical Safety Measures

- Use regulated power supplies.
- Maintain correct voltage levels.
- Avoid connecting 5V signals directly to ESP32 GPIO pins.
- Use a common ground for the low-voltage control circuit where required.
- Never operate the pump directly through an ESP32 GPIO.
- Keep experimental circuits isolated from mains electricity.

## 6. Implementation Status

The wiring configuration and electrical safety requirements have been defined.

Physical wiring or Wokwi simulation and connection validation will be recorded during implementation.