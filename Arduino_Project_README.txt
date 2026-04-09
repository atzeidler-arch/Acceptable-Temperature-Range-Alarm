Temperature Monitoring and Alert System (Arduino-Based)

Description:
This project is an Arduino-based temperature monitoring system designed to detect environmental temperature changes and trigger alerts when predefined thresholds are exceeded. The system continuously reads temperature data from a sensor and provides real-time visual and audible feedback based on conditions.

Functionality:
- Continuously measures ambient temperature using a sensor
- Displays current temperature using an LED output
- Compares real-time readings against predefined thresholds
- Triggers alerts when temperature is outside acceptable range:
    - High Temperature → Red LED + buzzer
    - Low Temperature → Blue LED + buzzer
- Operates in real-time with continuous monitoring

Technical Concepts Demonstrated:
- Embedded systems programming
- Sensor data acquisition and processing
- Conditional logic (if / else)
- Real-time monitoring systems
- Hardware-software integration

Technologies Used:
- Arduino (C/C++)
- Temperature sensor (analog input)
- LEDs (visual indicators)
- Buzzer (audible alert)

System Logic Overview:
1. Read temperature input from sensor
2. Convert raw signal into usable temperature value
3. Compare value against upper and lower thresholds
4. Trigger corresponding outputs based on conditions

Purpose:
This project demonstrates the ability to design and implement a real-time monitoring system using embedded programming. It highlights foundational skills in data collection, conditional decision-making, and system feedback mechanisms.

Potential Extensions:
- Add digital display (LCD) for live temperature readout
- Log temperature data over time
- Implement adjustable threshold settings

Author:
Andrew Zeidler
