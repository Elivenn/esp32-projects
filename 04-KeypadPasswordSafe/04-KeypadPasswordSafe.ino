#include <Keypad.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

char keys[4][4] = {
                  {'1','2','3','A'},
                  {'4','5','6','B'},
                  {'7','8','9','C'},
                  {'*','0','#','D'}};
byte rowPins[4] = {13,14,27,26};
byte colPins[4] = {25,33,32,16};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Servo myServo;

#define BUZZER 19
#define SERVO 18

String password = "5934";
String input = "";

//methods
void showScreen(String line1, String line2){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(40, 32);
  display.println(line1);
  if(line2.length()==4){
    display.setCursor(50, 40);
  }else{
    display.setCursor(28, 42);
  }
  display.println(line2);
  display.display();
}

void playSuccess(){
  tone(BUZZER, 1000, 120);
  delay(150);
  tone(BUZZER, 1500, 200);
}

void playError(){
  tone(BUZZER, 300, 500);
}

void setup() {

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE); 

  myServo.attach(SERVO);
  myServo.write(0);
  pinMode(BUZZER, OUTPUT);

  showScreen("PASSWORD:" , "****");

}

void loop() {
  
  char key = keypad.getKey();
  if(key == 0){
    return;
  }

  tone(BUZZER, 1000, 50); //key pressed

  if(key == '*'){  //clear
    input = "";
    showScreen("CLEARED", "");
    delay(3000);
    showScreen("PASSWORD:", "****");

  }else if(key == '#'){
    delay(60);
    if(input == password){
      showScreen("ACCEPTED", "SAFE IS OPEN");
      playSuccess();
      myServo.write(90);
      delay(3000);
      myServo.write(0);

    }else{
      showScreen("DECLINED!", "");
      playError();
      delay(1500);
    }

    input = "";
    showScreen("PASSWORD:", "****");

  }else if(input.length() < 4 ){
    input += key;
    display.clearDisplay();
    display.setCursor(40, 32); 
    display.println("PASSWORD:");
    display.setCursor(50,40);
    display.print(input);
    for(int i = 0; i < 4 - input.length(); i++){
      display.print('*');
    }
  }

  display.display();
}
