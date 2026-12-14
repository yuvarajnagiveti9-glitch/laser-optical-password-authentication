
# Laser-Based Optical Password Authentication System

An Arduino Uno-based security prototype that combines keypad password entry with a laser and LDR optical confirmation system. The system uses a servo motor to demonstrate door locking and unlocking based on password verification.

**Project Domain:** Electronics and Communication Engineering  
**Controller:** Arduino Uno  
**Programming Language:** Arduino C++  
**Project Type:** Embedded Systems

---

## 1. Project Overview

This project demonstrates a password-based security system using an Arduino Uno, a laser module, an LDR sensor and a 4×4 matrix keypad.

The user enters a four-digit password using the keypad. After entering the password, the laser beam is interrupted to provide optical confirmation. The Arduino checks the password and controls the servo motor accordingly.

![Project Overview](images/project_overview.png)

---

## 2. Experimental Hardware Setup

The following photograph shows the actual hardware setup of the project, including the Arduino Uno, LCD display, keypad, laser module, LDR sensor and other electronic components.

![Actual Hardware Prototype](images/prototype.jpg)

---

## 3. Objectives

- To design a password-based electronic security system.
- To implement optical beam detection using a laser and LDR sensor.
- To interface a 4×4 keypad with Arduino Uno.
- To display system status using a 16×2 LCD.
- To control a servo motor for locking and unlocking operations.
- To provide visual and audio alerts for authentication results.

---

## 4. Components Required

| S.No | Component | Quantity |
|---|---|---|
| 1 | Arduino Uno | 1 |
| 2 | 4×4 Matrix Keypad | 1 |
| 3 | 16×2 LCD Display | 1 |
| 4 | Laser Diode Module | 1 |
| 5 | LDR Sensor | 1 |
| 6 | Servo Motor | 1 |
| 7 | Green LED | 1 |
| 8 | Red LED | 1 |
| 9 | Buzzer | 1 |
| 10 | Resistors | As required |
| 11 | Breadboard | 1 |
| 12 | Jumper Wires | As required |

---

## 5. Circuit Diagram

The circuit diagram represents the connections between the Arduino Uno and the different input and output components.

![Circuit Diagram](images/circuit_diagram.png)

---

## 6. Pin Connections

| Component | Arduino Pin |
|---|---|
| Keypad Rows R1–R4 | D2–D5 |
| Keypad Columns C1–C4 | D6–D9 |
| Laser Module | D10 |
| Servo Motor | D11 |
| Buzzer | D12 |
| LDR Sensor | A0 |
| Green LED | A1 |
| Red LED | A2 |
| LCD SDA | A4 |
| LCD SCL | A5 |

**Note:** Use a suitable regulated power supply for the servo if required. Connect the external supply ground to Arduino GND.

---

## 7. Working Principle

1. The laser beam is continuously directed towards the LDR sensor.
2. The Arduino monitors the LDR sensor reading.
3. The user enters a four-digit password using the keypad.
4. After entering four digits, the user interrupts the laser beam.
5. The Arduino checks the entered password.
6. If the password is correct, the green LED turns ON and the servo motor moves to the unlocked position.
7. If the password is incorrect, the red LED and buzzer indicate access denial.
8. The LCD displays the corresponding system status.

---

## 8. Software Requirements

- Arduino IDE
- Keypad Library
- LiquidCrystal I2C Library
- Servo Library

### Installation Steps

1. Install Arduino IDE.
2. Open Library Manager.
3. Install the Keypad library.
4. Install a compatible LiquidCrystal I2C library.
5. Open the Arduino source code.
6. Select Arduino Uno and the correct COM port.
7. Upload the program.

---

## 9. Testing and Results

The system can be tested using the following conditions:

| Test | Expected Result |
|---|---|
| LCD power ON | Startup message displayed |
| Enter password | Digits displayed as asterisks |
| Press `*` | Password entry cleared |
| Correct password and beam interruption | Servo unlocks |
| Incorrect password and beam interruption | Red LED and buzzer activate |
| Unlock duration completed | Servo returns to locked position |

Actual test results should be recorded after testing the complete physical circuit.

---

## 10. Advantages

- Simple and low-cost implementation.
- Combines keypad-based authentication with optical sensing.
- Easy to understand and implement.
- Provides visual and audio feedback.
- Demonstrates embedded systems interfacing.

---

## 11. Limitations

- Password is stored in the Arduino program.
- LDR readings may be affected by surrounding light.
- Laser alignment is important for reliable operation.
- The prototype is not suitable for securing valuable property without further security improvements.

---

## 12. Future Scope

- Add password change functionality.
- Implement an incorrect-attempt lockout mechanism.
- Add GSM or Wi-Fi notifications.
- Store password data using EEPROM.
- Design a compact PCB.
- Improve sensor accuracy and system reliability.

---

## 13. Repository Structure

```text
laser-optical-password-authentication/
│
├── README.md
├── LICENSE
├── .gitignore
│
├── src/
│   └── laser_password_authentication.ino
│
├── docs/
│   └── wiring-and-testing.md
│
└── images/
    ├── prototype.jpg
    ├── circuit_diagram.png
    └── project_overview.png
```

---

## 14. Safety Precautions

- Use only a low-power laser module.
- Never look directly into the laser beam.
- Avoid pointing the laser towards people.
- Disconnect the power supply before changing circuit connections.
- Use appropriate power supplies for external components.

---

## Author

**Nagiveti Yuvaraj**  
Electronics and Communication Engineering
Course / Topic: Optoelectronics and Optical Communication
Presentation date: 08 September 2026
GitHub: [yuvarajnagiveti9-glitch](https://github.com/yuvarajnagiveti9-glitch)

---

**Project:** Laser-Based Optical Password Authentication System
