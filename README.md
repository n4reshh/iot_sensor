ESP32 IoT Environmental Monitoring System

Project Overview

This project develops a complete Internet of Things (IoT) monitoring system using an ESP32 microcontroller and a DHT22 temperature and humidity sensor.

The ESP32 collects environmental data and transmits it through Wi-Fi using MQTT. A Python Flask web dashboard displays the readings in real time.

Objectives

- Measure temperature and humidity.
- Transmit sensor data through Wi-Fi.
- Use MQTT for communication.
- Display sensor readings on a web dashboard.
- Consider power consumption, reliability and security.

Hardware Requirements

1. ESP32 Development Board
2. DHT22 Temperature and Humidity Sensor
3. Breadboard
4. Jumper wires
5. USB power supply
6. 10 kΩ pull-up resistor if required

Software Requirements

- Arduino IDE
- Python 3
- Flask
- Paho MQTT
- Mosquitto MQTT Broker

Working Principle

1. The DHT22 sensor measures temperature and humidity.
2. ESP32 reads the sensor values.
3. ESP32 connects to Wi-Fi.
4. Sensor readings are published to an MQTT broker.
5. Python Flask receives the readings.
6. The web dashboard displays the latest readings.

Power and Reliability

- ESP32 is powered using a regulated 5V USB supply.
- DHT22 operates at 3.3V.
- Common ground is maintained.
- Invalid sensor readings are ignored.
- Wi-Fi and MQTT reconnection are supported.
- MQTT Last Will detects unexpected device disconnection.

Security

Wi-Fi credentials are stored separately in a secrets file and excluded from GitHub. Public deployment requires MQTT authentication and TLS encryption.

Expected Output

A live web dashboard showing temperature, humidity and device connection status.

Conclusion

The project successfully demonstrates an IoT communication chain from a physical sensor to a web-based monitoring dashboard using ESP32, Wi-Fi, MQTT and Python Flask.
