#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
MFRC522 rfid(5, 27);

Servo myServo;

void ekranaYaz(String mesaj) {
  display.clearDisplay();
  display.setTextSize(1);

  // Sabit sari baslik + cizgi
  display.setCursor(36, 4);
  display.println("KART OKUT");
  display.drawFastHLine(0, 15, 128, SSD1306_WHITE);

  // Sonuc
  display.setCursor(22, 34);
  display.println(mesaj);
  display.display();
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();
  myServo.attach(13);
  myServo.write(0);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  ekranaYaz("Bekleniyor...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";
  for (int i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  Serial.println(uid);

  if (uid == "YOUR_CARD_UID") {
    ekranaYaz("HOS GELDINIZ!");
    myServo.write(90);
    delay(3000);
    myServo.write(0);
  } else {
    ekranaYaz("YETKISIZ KART");
    myServo.write(0);
  }

  rfid.PICC_HaltA();
  delay(20);
}
