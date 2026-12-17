# Classroom Comfort Monitoring System (CCMS) 🌡️

An IoT-based smart classroom monitoring system that measures environmental conditions in real time and evaluates classroom comfort using temperature, humidity, and light intensity. Built using ESP32 and integrated with Blynk IoT Cloud for remote monitoring and basic device control.

## 📌 Project Overview

Classroom environmental conditions play an important role in creating a comfortable learning environment. This project aims to monitor key environmental parameters and calculate a **Classroom Comfort Index (0–10)** based on temperature, humidity, and lighting conditions.

The ESP32 collects sensor readings, processes the data, and transmits the results to the Blynk IoT Cloud dashboard, enabling users to monitor classroom conditions remotely.

## ✨ Features

- **Real-Time Environmental Monitoring:** Measures temperature, humidity, and light intensity using sensors.
- **Classroom Comfort Index:** Calculates an overall comfort score based on predefined ideal environmental ranges.
- **Cloud Integration:** Sends sensor readings and comfort scores to the Blynk IoT Cloud platform.
- **Remote Monitoring:** Displays live environmental parameters through a web dashboard.
- **Device Control:** Uses Blynk virtual switches to control connected output devices through relay modules or LEDs.

## 🛠️ Hardware & Technologies

### Hardware Components
- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor
- LDR (Light Dependent Resistor)
- Relay Modules / LEDs
- Jumper Wires and Breadboard
- Power Supply

### Software & Technologies
- Arduino IDE
- Embedded C/C++
- Blynk IoT Cloud
- Wi-Fi Communication

### Libraries
- WiFi.h
- BlynkSimpleEsp32.h
- DHT.h

## ⚙️ System Architecture

The system follows a sensor-based monitoring and cloud communication architecture.

```mermaid
flowchart TD
    A[Classroom Environment] --> B[DHT11 Sensor]
    A --> C[LDR Sensor]

    B --> D[ESP32 Microcontroller]
    C --> D

    D --> E[Data Processing]
    E --> F[Comfort Index Calculation]

    F --> G[Wi-Fi Communication]
    G --> H[Blynk IoT Cloud]

    H --> I[Web Dashboard]
    H --> J[Remote Device Control]

    J --> K[Relay Modules / LEDs]

    style D fill:#2563eb,color:#fff
    style H fill:#16a34a,color:#fff
    style F fill:#d97706,color:#fff
```

## 🔄 Working Methodology

1. **Sensor Data Acquisition:** DHT11 measures temperature and humidity, while the LDR detects ambient light intensity.
2. **Data Processing:** ESP32 reads the sensor values and processes the measurements.
3. **Comfort Index Calculation:** Individual comfort scores are calculated for temperature, humidity, and lighting, then combined into an overall index.
4. **Cloud Integration:** Processed readings are transmitted to Blynk IoT Cloud over Wi-Fi.
5. **Visualization:** The Blynk dashboard displays real-time sensor readings and the calculated Classroom Comfort Index.
6. **Device Control:** Virtual switches on the dashboard control connected output devices through the ESP32.

## 📊 Classroom Comfort Index

The system calculates individual scores for three environmental parameters.

| Parameter | Ideal Range | Maximum Score |
|---|---|---|
| Temperature | 22°C – 26°C | 10 |
| Humidity | 40% – 60% | 10 |
| Light Intensity | Based on sensor reading | 10 |

The overall comfort index is calculated as:

**Comfort Index = (Temperature Score + Humidity Score + Light Score) / 3**

The resulting score ranges from 0 to 10, representing the overall classroom environmental conditions according to the predefined scoring logic.

## 📡 Blynk IoT Dashboard

The Blynk dashboard provides remote access to environmental readings and device controls.

| Virtual Pin | Parameter |
|---|---|
| V0 | Temperature |
| V1 | Humidity |
| V2 | Light Intensity |
| V3 | Classroom Comfort Index |
| V4 | Output Switch 1 |
| V5 | Output Switch 2 |

## 🚀 Getting Started

### Prerequisites
- Arduino IDE installed on your computer.
- ESP32 board package configured in Arduino IDE.
- Blynk IoT account and configured device template.
- Required sensors and hardware components.

### Installation

1. Clone the repository:

   ```bash
   git clone https://github.com/Mtiwari27/Classroom-Comfort-Monitoring-System.git
   ```

2. Open `Class_comfort.ino` in Arduino IDE.

3. Install the required Arduino libraries:
   - Blynk
   - DHT Sensor Library

4. Configure your Blynk template credentials and Wi-Fi details.

5. Connect the sensors and output devices according to the circuit diagram.

6. Select the appropriate ESP32 board and port.

7. Upload the program to the ESP32.

8. Open your Blynk dashboard to monitor sensor readings and control connected outputs.

**Note:** Keep your Blynk authentication token and Wi-Fi credentials private. Use placeholders in the source code before publishing the repository.

## 📁 Repository Structure

```text
Classroom-Comfort-Monitoring-System/
│
├── Class_comfort.ino
├── Circuit Diagram.jpeg
├── System Setup.jpg
├── Blynk IoT Dashboard.jpeg
├── CCMS Project Report.pdf
├── CCMS Setup Video.mp4
├── Classroom Comfort Index using Temperature, Humidity and LDR Sensor.pptx
├── LICENSE
└── README.md
```

## 📷 Project Demonstration

The repository includes the circuit diagram, physical system setup, Blynk dashboard screenshots, and a setup demonstration video.

## 🎯 Applications

- Smart Classroom Monitoring
- Educational Institution Infrastructure
- Indoor Environmental Monitoring
- IoT-Based Smart Building Systems
- Environmental Comfort Assessment

## 🔮 Future Enhancements

- Integration of additional sensors for air quality and CO₂ monitoring.
- Automated fan and lighting control based on environmental conditions.
- Historical data visualization and trend analysis.
- Improved comfort scoring using adaptive environmental thresholds.

## 👨‍💻 Project Team

**Department of Electrical Engineering**  
Veermata Jijabai Technological Institute (VJTI), Mumbai

- Riddhi Garudkar
- Wafiyah Sayyad
- Mukund Tiwari

## 📄 License

This project is licensed under the Apache-2.0 License. See the [LICENSE](LICENSE) file for details.
