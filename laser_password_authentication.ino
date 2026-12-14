/*
  Project: Laser-Based Optical Password Authentication System
  Board: Arduino Uno

  Interaction:
  1. Enter the 4-digit PIN on the 4x4 keypad.
  2. Break the laser beam briefly to submit the entered PIN.
  3. Correct PIN: green LED + servo unlock.
     Incorrect PIN: red LED + buzzer.

  IMPORTANT: Use a low-power visible laser module. Never aim it at eyes
  or reflective surfaces. Disconnect power before changing wiring.
*/

#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Keypad row pins: D2-D5; column pins: D6-D9
byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;

const byte LASER_PIN = 10;
const byte SERVO_PIN = 11;
const byte BUZZER_PIN = 12;
const byte GREEN_LED_PIN = A1;
const byte RED_LED_PIN = A2;
const byte LDR_PIN = A0;

const int BEAM_THRESHOLD = 500;       // Calibrate for your LDR circuit
const unsigned long BEAM_BREAK_MS = 120;
const unsigned long UNLOCK_TIME_MS = 5000;

const char correctPIN[] = "2580";    // Change this before demonstrating
const byte PIN_LENGTH = 4;

char enteredPIN[PIN_LENGTH + 1];
byte enteredLength = 0;

bool beamWasBlocked = false;
unsigned long beamBlockedAt = 0;

void clearEntry() {
  enteredLength = 0;
  enteredPIN[0] = '\0';
}

void showEntryScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter PIN:");
  lcd.setCursor(0, 1);
  for (byte i = 0; i < enteredLength; i++) {
    lcd.print('*');
  }
}

bool isBeamBlocked() {
  // With the example voltage-divider wiring, blocking the beam usually
  // lowers the LDR reading. Reverse this comparison if your readings differ.
  return analogRead(LDR_PIN) < BEAM_THRESHOLD;
}

void denyAccess(const char* message) {
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);
  tone(BUZZER_PIN, 1000, 700);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message);
  lcd.setCursor(0, 1);
  lcd.print("Access denied");

  delay(1400);
  digitalWrite(RED_LED_PIN, LOW);
  clearEntry();
  showEntryScreen();
}

void grantAccess() {
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access granted");
  lcd.setCursor(0, 1);
  lcd.print("Unlocked");

  lockServo.write(90);
  tone(BUZZER_PIN, 1600, 180);
  delay(UNLOCK_TIME_MS);

  lockServo.write(0);
  digitalWrite(GREEN_LED_PIN, LOW);
  clearEntry();
  showEntryScreen();
}

void checkPIN() {
  enteredPIN[enteredLength] = '\0';

  if (strcmp(enteredPIN, correctPIN) == 0) {
    grantAccess();
  } else {
    denyAccess("Wrong PIN");
  }
}

void setup() {
  pinMode(LASER_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  digitalWrite(LASER_PIN, HIGH);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  lockServo.attach(SERVO_PIN);
  lockServo.write(0);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Optical Security");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(1500);

  clearEntry();
  showEntryScreen();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '*') {
      clearEntry();
      showEntryScreen();
    } else if (key == '#') {
      // '#' can be used as a manual submit fallback if desired.
      if (enteredLength == PIN_LENGTH) {
        checkPIN();
      } else {
        lcd.setCursor(0, 1);
        lcd.print("Need 4 digits   ");
        delay(700);
        showEntryScreen();
      }
    } else if (key >= '0' && key <= '9') {
      if (enteredLength < PIN_LENGTH) {
        enteredPIN[enteredLength++] = key;
        enteredPIN[enteredLength] = '\0';
        showEntryScreen();
      }
    }
  }

  // Optical confirmation: after entering 4 digits, break the beam
  // for at least BEAM_BREAK_MS to submit the PIN.
  if (enteredLength == PIN_LENGTH) {
    bool blocked = isBeamBlocked();

    if (blocked && !beamWasBlocked) {
      beamBlockedAt = millis();
    }

    if (blocked && beamWasBlocked &&
        millis() - beamBlockedAt >= BEAM_BREAK_MS) {
      beamWasBlocked = false;
      checkPIN();
      return;
    }

    beamWasBlocked = blocked;
  } else {
    beamWasBlocked = false;
  }
}
