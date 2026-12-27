# 03 - OLED Snake Game

A simple Snake game on the OLED screen using 4 push buttons. The snake gets longer every time it eats and ends the game if it runs into itself. Press any button to restart.

![Wiring Diagram](./wiring.svg)

## Libraries
- `Adafruit GFX`
- `Adafruit SSD1306`

## Pin Connections (ESP32)

| Component | Pin |
| :--- | :--- |
| OLED `VCC` / `GND` | `3V3` / `GND` |
| OLED `SDA` / `SCL` | `D21` / `D22` |
| Button `UP` | `D32` & `GND` |
| Button `DOWN` | `D33` & `GND` |
| Button `LEFT` | `D25` & `GND` |
| Button `RIGHT` | `D26` & `GND` |
