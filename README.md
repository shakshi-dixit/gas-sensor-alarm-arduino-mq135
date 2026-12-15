# Gas Sensor Alarm (MQ-135, Arduino Uno)

An Arduino gas sensor readout and alarm prototype, built at MEDHA 2025 for Clinical Problem Statement 8 at BETIC IIT Bombay and GL Bajaj.

## Components
- MQ-135 gas sensor
- Arduino Uno
- I2C LCD
- Buzzer

## How it works
The Arduino reads the MQ-135 signal and shows it on the LCD. A buzzer sounds when the reading reaches a HIGH threshold and stays on until it falls to a lower threshold. Using two thresholds stops the buzzer from flickering when the reading hovers near one limit. An invalid reading shows a sensor fault on the LCD.

## Scope
This is a prototype of sensor response and alarm. Readings are relative values, and CO2 accuracy and clinical performance are unverified.

## Files
- gas_sensor_alarm.ino: Arduino code
- MEDHA gas sensor PDF: high-level and low-level design

## Mentor
Dr. Sagar Srivastava, Kailash Hospital
