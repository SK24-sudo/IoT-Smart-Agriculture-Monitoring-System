# Step 10: Validation and Performance Testing

## 1. Objective

The objective is to define a testing procedure for evaluating the accuracy, reliability and performance of the IoT-enabled Smart Agriculture Monitoring System.

The validation process focuses on sensor accuracy, irrigation automation, communication reliability and power consumption.

## 2. Soil Moisture Sensor Accuracy

### Testing Procedure

1. Take soil moisture readings using the prototype sensor.
2. Measure the same soil condition using a calibrated handheld soil moisture meter.
3. Record readings from both instruments.
4. Compare the measurements under different soil moisture conditions.
5. Calculate the percentage error.

### Accuracy Calculation

Percentage Error = |Prototype Reading - Reference Reading| / Reference Reading × 100

### Acceptance Criteria

The target is to maintain a measurement error within ±10%, subject to sensor specifications and calibration.

## 3. Temperature and Humidity Validation

### Testing Procedure

1. Record temperature and humidity readings from the prototype.
2. Compare them with readings from a calibrated reference instrument or weather station.
3. Repeat measurements under different environmental conditions.
4. Record differences and identify possible sensor calibration requirements.

### Acceptance Criteria

Readings should remain within the accuracy specifications of the selected sensor.

## 4. Irrigation Relay Validation

### Testing Procedure

1. Set the soil moisture reading below the configured threshold.
2. Verify that the irrigation control logic sends an ON command.
3. Record the relay activation time.
4. Increase the soil moisture reading above the threshold.
5. Verify that an OFF command is generated.
6. Compare the observed relay operation with the expected control behaviour.

### Acceptance Criteria

The relay should respond correctly to the configured irrigation conditions without unexpected switching.

## 5. Battery Backup Evaluation

### Testing Procedure

1. Fully charge the selected battery.
2. Connect the system to the battery-powered supply.
3. Operate the ESP32, sensors and communication modules.
4. Record the operating time.
5. Monitor voltage levels during operation.
6. Identify the duration for which the system operates reliably.

### Acceptance Criteria

The system should meet the required operating duration for its intended deployment.

Actual battery runtime depends on battery capacity, power consumption, communication frequency and operating conditions.

## 6. Communication and Dashboard Validation

The existing prototype can be tested through the following checks:

| Test | Expected Result |
|---|---|
| ESP32 Wi-Fi connection | Successful connection |
| MQTT publishing | Sensor data reaches broker |
| Node-RED reception | Incoming data is processed |
| Dashboard gauges | Display updated readings |
| Historical charts | Display incoming sensor values |
| Pump control | ON/OFF/AUTO commands work |
| Soil moisture alert | Warning appears below 1200 |
| ThingSpeak upload | Sensor data is stored |
| MATLAB analysis | Soil trend is calculated |

## 7. Simulation Validation Results

The following behaviours have been verified in the current prototype:

- ESP32 sensor simulation and data acquisition.
- MQTT communication through the EMQX broker.
- Real-time sensor data visualization in Node-RED.
- Soil moisture threshold-based irrigation control.
- Manual pump ON/OFF and automatic mode commands.
- Low soil moisture warning on the dashboard.
- ThingSpeak cloud data storage.
- MATLAB-based soil moisture trend analysis.
- Weather API integration in the automation flow.

## 8. Physical Testing Status

The following tests require physical hardware and have not yet been performed:

- Comparison against a calibrated soil moisture meter.
- Humidity validation against a reference weather station.
- Physical relay activation timing measurement.
- Battery backup runtime measurement.
- Outdoor environmental testing.

These tests should be completed before actual agricultural deployment.

## 9. Conclusion

The current prototype demonstrates the intended monitoring, communication, visualization and irrigation automation workflows through simulation.

The proposed physical validation procedures provide a foundation for evaluating measurement accuracy, operational reliability and power performance when the system is implemented using real agricultural hardware.