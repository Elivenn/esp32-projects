# 04 - Keypad Password Safe

A 4-digit password safe with a keypad, OLED screen, servo, and buzzer. Press `*` to clear and `#` to enter. If the password is right, it plays a short sound and opens the servo for 3 seconds.

![Wiring Diagram](./wiring.svg)

## Libraries
- `Keypad`
- `ESP32Servo`
- `Adafruit GFX`
- `Adafruit SSD1306`

## Pin Connections (ESP32)

| Component | Pin |
| :--- | :--- |
| Keypad `R1–R4` | `D13, D14, D27, D26` |
| Keypad `C1–C4` | `D25, D33, D32, D16` |
| OLED `VCC` / `GND` | `3V3` / `GND` |
| OLED `SDA` / `SCL` | `D21` / `D22` |
| Servo `VCC` / `GND` | `VIN (5V)` / `GND` |
| Servo `Signal` | `D18` |
| Buzzer `+` / `-` | `D19` / `GND` |
