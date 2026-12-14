# Laser-Based Optical Password Authentication System

An Arduino Uno security prototype that combines a keypad PIN with an optical laser/LDR confirmation input. A correct PIN unlocks a servo-operated latch for a short period. An incorrect PIN triggers a buzzer and red LED.

> **Project type:** ECE / Embedded Systems  
> **Platform:** Arduino Uno  
> **Language:** Arduino C++  
> **Status:** Prototype

## 1. Features

- Four-digit PIN entry using a 4×4 matrix keypad.
- Laser diode and LDR pair used as an optical confirmation input.
- 16×2 I2C LCD for user prompts and status.
- Servo motor used as a model door-lock actuator.
- Green LED for access granted.
- Red LED and buzzer for access denied.
- PIN can be changed in the source code.

## 2. How it works

1. The laser is aimed at the LDR and the LCD asks for a PIN.
2. The user enters four digits on the keypad. The LCD displays asterisks.
3. After all four digits are entered, the user briefly blocks the laser beam.
4. The Arduino checks the entered PIN.
5. If the PIN is correct, the green LED turns on and the servo moves to the unlocked position for five seconds.
6. If the PIN is incorrect, the red LED and buzzer indicate access denial.
7. Press `*` to clear the current entry. The `#` key is also available as a manual submit option.

The optical input is an additional physical confirmation action; it is not a replacement for the PIN.

## 3. Components required

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| 4×4 matrix keypad | 1 |
| Low-power laser module | 1 |
| LDR | 1 |
| 10 kΩ resistor (for LDR voltage divider) | 1 |
| 16×2 LCD with I2C backpack | 1 |
| SG90 or compatible servo motor | 1 |
| Green LED | 1 |
| Red LED | 1 |
| 220 Ω resistors (LEDs) | 2 |
| Active/passive buzzer | 1 |
| Breadboard and jumper wires | As needed |
| Suitable regulated power supply | As needed |

## 4. Pin connections

| Module / Signal | Arduino Uno |
|---|---|
| Keypad R1, R2, R3, R4 | D2, D3, D4, D5 |
| Keypad C1, C2, C3, C4 | D6, D7, D8, D9 |
| Laser module signal | D10 |
| Servo signal | D11 |
| Buzzer positive | D12 |
| LDR divider output | A0 |
| Green LED (through 220 Ω) | A1 |
| Red LED (through 220 Ω) | A2 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC / GND | 5V / GND |

### LDR voltage divider

Connect one side of the LDR to 5V. Connect the other side to A0 and to one side of a 10 kΩ resistor. Connect the other side of the resistor to GND. Aim the laser at the LDR.

The example code assumes the analog reading decreases when the beam is blocked. Check the readings in your actual circuit and adjust `BEAM_THRESHOLD` or reverse the comparison in `isBeamBlocked()` if needed.

### Power note

Do not power a servo from the Uno's 5V pin if it causes resets or unstable readings. Use a suitable regulated 5V supply for the servo and connect its ground to Arduino GND. Check the voltage and current requirements of your specific modules.

## 5. Software setup

1. Install the Arduino IDE: https://www.arduino.cc/en/software/
2. Install these libraries using **Tools → Manage Libraries**:
   - Keypad by Mark Stanley and Alexander Brevig
   - LiquidCrystal I2C (choose a compatible library that provides `LiquidCrystal_I2C`)
   - Servo (usually included with Arduino IDE)
3. Open `src/laser_password_authentication.ino`.
4. Select **Arduino Uno** and the correct COM port.
5. Upload the sketch.

## 6. Configuration

In the source file, change the default PIN:

```cpp
const char correctPIN[] = "2580";
```

Calibrate the optical sensor threshold:

```cpp
const int BEAM_THRESHOLD = 500;
```

Adjust the unlock duration:

```cpp
const unsigned long UNLOCK_TIME_MS = 5000;
```

The servo's locked and unlocked angles are set to 0° and 90° in this prototype. Adjust them to suit your mechanical arrangement.

## 7. Testing checklist

- [ ] LCD powers on and displays the startup message.
- [ ] Keypad digits appear as asterisks.
- [ ] `*` clears the entered PIN.
- [ ] LDR readings change when the beam is blocked.
- [ ] Correct PIN plus beam interruption unlocks the servo.
- [ ] Incorrect PIN plus beam interruption activates the red LED and buzzer.
- [ ] Servo returns to the locked position after the unlock period.

## 8. Limitations

- This is an educational prototype, not a certified access-control product.
- The PIN is stored in the sketch and is not encrypted.
- The optical beam can be affected by ambient light, alignment and sensor tolerances.
- A basic laser/LDR arrangement can be bypassed; it should not protect valuable property.
- Servo position is a demonstration of a lock mechanism, not a secure physical lock.

## 9. Future improvements

- Add PIN change functionality.
- Add attempt limiting and a lockout timer.
- Add EEPROM storage for configurable PINs.
- Add an event log or IoT notification feature.
- Improve optical sensing with calibration and noise filtering.
- Design a PCB and a suitable enclosure.

## 10. Repository structure

```text
laser-optical-password-authentication/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── laser_password_authentication.ino
└── docs/
    └── wiring-and-testing.md
```


## 11. Experimental Hardware Setup

The following photograph shows the actual hardware implementation of the proposed system.

![Actual Project Prototype](images/prototype.jpg)

## 12. Safety

Use only a low-power laser module and never look into the beam or aim it at another person. Avoid reflective surfaces. Disconnect power before rewiring. Test the servo mechanism without connecting it to a real door or lock.

## Author

Nagiveti Yuvaraj,Opto Elecrtronics and Optical Communication
Presented on 08-09-2026
