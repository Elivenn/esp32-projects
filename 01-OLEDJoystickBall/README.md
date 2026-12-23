# 01 - OLED Joystick Ball

My first try using an OLED screen with a joystick. Moving the joystick moves the circle around, and clicking it makes the circle bigger.

![Wiring Diagram](./wiring.svg)

## Libraries
- `Adafruit GFX`
- `Adafruit SSD1306`

## Pin Connections (ESP32)

| Component | Pin |
| :--- | :--- |
| OLED `VCC` / `GND` | `3V3` / `GND` |
| OLED `SDA` / `SCL` | `D21` / `D22` |
| Joystick `+5V` / `GND` | `3V3` / `GND` |
| Joystick `VRx` / `VRy` | `D34` / `D35` |
| Joystick `SW` | `D32` |
