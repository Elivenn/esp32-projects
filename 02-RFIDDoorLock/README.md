# 02 - RFID Door Lock

A simple RFID lock using an RC522 reader, an OLED screen, and a servo. If the scanned card matches, the servo turns to 90 degrees for 3 seconds and then closes back.

Replace `"YOUR_CARD_UID"` with your own card's UID from the Serial Monitor.

![Wiring Diagram](./wiring.svg)

## Libraries
- `MFRC522`
- `ESP32Servo`
- `Adafruit GFX`
- `Adafruit SSD1306`

## Pin Connections (ESP32)

| Component | Pin |
| :--- | :--- |
| RC522 `3.3V` / `GND` | `3V3` / `GND` |
| RC522 `SDA` / `RST` | `D5` / `D27` |
| RC522 `SCK` / `MOSI` / `MISO` | `D18` / `D23` / `D19` |
| OLED `VCC` / `GND` | `3V3` / `GND` |
| OLED `SDA` / `SCL` | `D21` / `D22` |
| Servo `VCC` / `GND` | `VIN (5V)` / `GND` |
| Servo `Signal` | `D13` |
