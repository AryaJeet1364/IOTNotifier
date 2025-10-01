# IoT Temperature Monitoring System

## Overview
This project demonstrates a complete IoT pipeline for temperature and humidity monitoring using a simulated ESP32 and DHT22 sensor. Data is transmitted to a public MQTT broker (HiveMQ) and visualized in a Node-RED dashboard. The system also includes automated email alerts when temperature exceeds a threshold, showcasing event-driven monitoring.

## Features
- Simulated temperature and humidity data using **ESP32 + DHT22** on Wokwi.
- Data transmission via **HiveMQ public MQTT broker**.
- Real-time visualization using **Node-RED dashboard** (gauges and line charts).
- **Email alert system** triggered when temperature exceeds 30°C.
- Demonstrates a full IoT pipeline: **Sensing → Communication → Visualization → Automated Response**.

## Tech Stack
- **Microcontroller:** ESP32 (simulated in Wokwi)
- **Sensor:** DHT22 (simulated)
- **Protocol:** MQTT (HiveMQ public broker)
- **Workflow & Dashboard:** Node-RED
- **Alerting:** Node-RED Email Node

## How It Works
1. Simulated ESP32 + DHT22 generates temperature and humidity readings.
2. Readings are published to **HiveMQ public MQTT broker**.
3. Node-RED subscribes to the MQTT topic and visualizes the data on the dashboard.
4. If temperature exceeds 30°C, the Email node sends an alert to the configured address.

## Screenshots
![alt text](image.png)

![alt text](image-1.png)

![alt text](image-2.png)

![alt text](image-3.png)

![alt text](image-4.png)


## Future Enhancements
- Integrate with a **real ESP32 + DHT22 sensor**.
- Store historical data in **InfluxDB or MongoDB** for trend analysis.
- Add **threshold-based notifications** to multiple recipients.
