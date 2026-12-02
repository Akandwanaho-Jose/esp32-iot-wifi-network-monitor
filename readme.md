# ESP32-Based IoT Wi-Fi Network Monitoring System

An IoT-based wireless network monitoring system that uses an ESP32 to discover nearby Wi-Fi access points, analyse signal strength, identify authentication types, and monitor channel occupancy. Collected data is periodically transmitted to ThingSpeak for remote monitoring and historical analysis.

## Features

- Automatic discovery of nearby Wi-Fi access points.
- SSID, BSSID, RSSI and channel identification.
- Strongest, weakest and average signal strength analysis.
- Open and protected access point classification.
- Identification of the most occupied Wi-Fi channel.
- Ranking of the five strongest detected access points.
- Cloud-based monitoring and historical data visualization.
- Automatic Wi-Fi reconnection and periodic data transmission.

## Technologies Used

| Technology | Purpose |
|---|---|
| ESP32 | Data collection and processing |
| C/C++ | Embedded application development |
| Arduino Framework | Hardware and Wi-Fi programming |
| PlatformIO | Development and deployment |
| HTTPS | Cloud communication |
| ThingSpeak | Data storage and visualization |

## System Architecture

ESP32 Wi-Fi Scanner → Data Processing → Internet → ThingSpeak Cloud → Monitoring Dashboard

## Project Structure

```text
├── include/
│   ├── WiFiScanner.h
│   └── secrets.example.h
├── src/
│   ├── main.cpp
│   ├── WiFiScanner.cpp
│   └── ThingSpeakService.cpp
├── platformio.ini
├── .gitignore
└── README.md
```

## Getting Started

1. Clone this repository.
2. Open the project in VS Code with PlatformIO installed.
3. Create a ThingSpeak channel with eight data fields and enable status updates.
4. Create `include/secrets.h` using the configuration template and provide your Wi-Fi credentials and ThingSpeak API key.
5. Connect the ESP32 and upload the firmware.
6. Open the Serial Monitor at 115200 baud.
7. Access the ThingSpeak dashboard to monitor collected data.

## Applications

- Wireless network monitoring.
- Wi-Fi coverage assessment.
- IoT deployment planning.
- Wireless channel analysis.
- Wireless infrastructure assessment.

## Limitations

- Supports 2.4 GHz Wi-Fi networks on the ESP32 used in this implementation.
- RSSI measures received signal strength rather than network throughput.
- Channel occupancy is estimated from detected access point counts rather than actual traffic utilization.
- TLS certificate verification is disabled in the current implementation and should be enabled for production deployment.