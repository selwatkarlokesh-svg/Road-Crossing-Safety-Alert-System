Road Crossing Safety Alert System

1. Project Overview

- The Road Crossing Safety Alert System is an Arduino-based project designed to improve pedestrian safety at road crossings.
- It detects nearby objects using an ultrasonic sensor.
- It alerts approaching vehicles through a yellow LED and an LCD warning message.

2. Components Used

- Arduino Uno
- HC-SR04 Ultrasonic Sensor
- I2C LCD Display (16×2)
- Yellow LED
- Resistor
- Jumper Wires
- USB Cable / Power Supply

3. How It Works

- The HC-SR04 ultrasonic sensor continuously measures the distance of nearby objects.
- Arduino Uno processes the distance readings.
- When an object is detected within 20 cm:
  - Yellow LED turns ON.
  - LCD displays "SLOW DOWN! Someone on Road".
- The warning remains active for 10 seconds.
- After the alert period, the LED turns OFF and the LCD displays "Road is Clear".

4. Built

- Developed a working road-crossing safety prototype.
- Interfaced an ultrasonic sensor with Arduino Uno.
- Added an LCD display and LED warning indicator.

5. Tested

- Tested object detection using the ultrasonic sensor.
- Verified the 20 cm detection condition.
- Checked the LED warning and LCD message.
- Tested the 10-second alert duration.

6. Project Demonstration

- Project photographs: Available in the "images" folder.
- Working video: [Add your YouTube video link here]

7. Source Code

- Main Arduino program: "road_crossing_safety_alert.ino"

8. Skills Learned

- Arduino Programming
- Ultrasonic Sensor Interfacing
- LCD Interfacing
- Basic Embedded Systems
- Hardware Connections and Troubleshooting

9. Future Improvements

- Add a buzzer for audio alerts.
- Integrate traffic signal control.
- Improve pedestrian detection accuracy.
- Add IoT-based alert functionality.

10. Project Status

- Academic working prototype.

---

Developed as an academic project using Arduino Uno and basic electronic components.



## deep explaination
1. BUILT — What did I build?
Built a road-crossing safety prototype using Arduino Uno.
Used an HC-SR04 ultrasonic sensor, I2C LCD and yellow LED.
Created a miniature road-crossing model.

3. HOW — How did I implement it?
Ultrasonic sensor measures the distance of nearby objects.
Arduino processes the sensor readings.
If an object is detected within 20 cm, the yellow LED turns ON.
LCD displays "Slow Down, Someone on Road".
The alert remains active for 10 seconds.

5. TESTED — How did I test it?
Tested object detection using the ultrasonic sensor.
Checked the warning when an object came within 20 cm.
Verified the yellow LED and LCD output.
Confirmed the alert clears after 10 seconds.

<img width="751" height="1280" alt="IMG-20251219-WA0038 jpg" src="https://github.com/user-attachments/assets/216b84cc-3846-49d5-b8c6-0115b7b310e2" />



