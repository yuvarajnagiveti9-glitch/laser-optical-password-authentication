# Wiring and Testing Notes

## Keypad
Connect the four row wires to D2–D5 and the four column wires to D6–D9. If the keypad layout differs, verify its pin order and update `rowPins` / `colPins` in the sketch.

## Laser and LDR
- Laser signal: D10; laser GND: Arduino GND.
- LDR: 5V to LDR, junction of LDR and 10 kΩ resistor to A0, resistor's other end to GND.
- Align the laser so the spot falls on the LDR.

**Calibration:** Temporarily read `analogRead(A0)` in the Serial Monitor with the beam shining on the LDR and with the beam blocked. Set `BEAM_THRESHOLD` between those readings. If the blocked reading is higher instead of lower, reverse the comparison in `isBeamBlocked()`.

## LCD
For a typical I2C backpack on an Uno, SDA is A4 and SCL is A5. The sketch uses address `0x27`. Some displays use `0x3F`; change the address if needed.

## Servo and indicators
- Servo signal: D11.
- Buzzer positive: D12.
- Green LED: A1 through a 220 Ω resistor.
- Red LED: A2 through a 220 Ω resistor.
- Connect all grounds together. A separately regulated servo supply may be needed; share its ground with Arduino GND.

## Functional test
1. Power the circuit and confirm the LCD starts.
2. Enter `2580`, then block the beam briefly. The servo should move to 90°.
3. Enter a wrong four-digit PIN, then block the beam. The red LED and buzzer should activate.
4. Test `*` to clear the PIN.
5. If the beam does not register, calibrate the LDR threshold.
