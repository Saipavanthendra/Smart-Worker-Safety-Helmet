# Hardware Architecture

## Block Diagram

```mermaid
flowchart LR
    A[MQ2 Gas Sensor] --> E[NodeMCU ESP8266]
    B[DHT11 Sensor] --> E
    C[Ultrasonic Sensor] --> E
    D[Push Button] --> E
    P[Power Supply] --> E
    E --> F[Buzzer]
    E --> G[Wi-Fi]
    G --> H[Firebase Database]
```

## Pin Configuration

| Component | NodeMCU Pin |
|---|---|
| DHT11 Data | D1 |
| Ultrasonic Trigger | D5 |
| Ultrasonic Echo | D6 |
| MQ2 Digital Output | D7 |
| Buzzer | D0 |
| Push Button | D2 |

## Working Principle

1. Sensors collect environmental data.
2. NodeMCU processes the sensor readings.
3. The ultrasonic sensor monitors nearby obstacles.
4. The MQ2 sensor detects gas presence.
5. The buzzer provides a local warning.
6. Sensor readings are sent to Firebase through Wi-Fi.
7. The push button allows workers to send manual alerts.

## Limitations

- Cloud monitoring depends on network connectivity.
- Sensors require calibration and testing.
- This is an academic prototype, not a certified
  industrial safety system.
