# Smart Worker Safety Helmet

An IoT-based wearable safety prototype designed
to monitor hazardous working conditions in mining
and industrial environments.

## Problem Statement

Workers in mines and industrial environments are
exposed to hazardous gases, extreme temperatures,
and obstacles.

This project aims to improve worker awareness
through sensor-based monitoring and warning alerts.

## Key Features

- Hazardous gas detection using MQ2 sensor.
- Temperature and humidity monitoring.
- Obstacle detection within 50 cm.
- Buzzer-based obstacle alerts.
- Manual alert using a push button.
- Wi-Fi-based cloud connectivity.

## Hardware Components

| Component | Purpose |
|---|---|
| NodeMCU ESP8266 | Data processing and Wi-Fi connectivity |
| MQ2 | Gas detection |
| DHT11 | Temperature and humidity monitoring |
| Ultrasonic Sensor | Obstacle detection |
| Buzzer | Audible warning |
| Push Button | Manual alert |

## Technologies Used

- Embedded C/C++
- Arduino IDE
- Internet of Things (IoT)
- Firebase Realtime Database (intended integration)

## System Architecture

```mermaid
graph TD
    A[MQ2 Gas Sensor] --> E[NodeMCU ESP8266]
    B[DHT11 Sensor] --> E
    C[Ultrasonic Sensor] --> E
    D[Push Button] --> E
    E --> F[Buzzer]
    E --> G[Wi-Fi]
    G --> H[Firebase]
    H --> I[Remote Monitoring]
```

## Applications

- Mining industries
- Construction sites
- Industrial environments

## Project Status

Academic prototype. Cloud integration and alert logic
require further testing before practical deployment.
Not a certified industrial safety device.
