#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // 
  display.setTextColor(SSD1306_WHITE);  

  pinMode(32, INPUT_PULLUP);

}

void loop() {
  
  display.clearDisplay();
  int x = analogRead(34);
  int y = analogRead(35);
  int topX = map(x,0,4095,6,121);
  int topY = map(y,0,4095,22,57);


  if(digitalRead(32)==LOW){
    display.fillCircle(topX,topY,10,SSD1306_WHITE);
  }else{
    display.fillCircle(topX,topY,5,SSD1306_WHITE);
  }

  display.display();
  delay(20);
}
