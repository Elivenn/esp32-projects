#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LEFT_KEY 25
#define UP_KEY 32
#define RIGHT_KEY 26
#define DOWN_KEY 33

Adafruit_SSD1306 display(128, 64, &Wire, -1);

unsigned long lastMove = 0;
int dirX, dirY; 
int snakeX[100];
int snakeY[100];
int len = 3;
int score = 0;
bool gameOver = false;
int foodX = 100;
int foodY = 40;

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  display.setTextColor(SSD1306_WHITE);

  pinMode(LEFT_KEY, INPUT_PULLUP);
  pinMode(UP_KEY, INPUT_PULLUP);
  pinMode(RIGHT_KEY, INPUT_PULLUP);
  pinMode(DOWN_KEY, INPUT_PULLUP);

  snakeX[0] = 64;
  snakeY[0] = 40;
  snakeX[1] = 60;
  snakeY[1] = 40;
  snakeX[2] = 56;
  snakeY[2] = 40;
}

void loop() {
  if(gameOver){
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(36, 18);
    display.println("GAME OVER");
    display.setCursor(40, 32);
    display.print("SCORE: ");
    display.println(score);
    display.setCursor(30, 48);
    display.println("BAS: TEKRAR");
    display.display();

    if(digitalRead(LEFT_KEY) == LOW || digitalRead(UP_KEY) == LOW || digitalRead(RIGHT_KEY) == LOW || digitalRead(DOWN_KEY) == LOW){
      
      score = 0;
      len = 3;
      dirX = 0;
      dirY = 0;
      
      snakeX[0] = 64;
      snakeY[0] = 40;
      snakeX[1] = 60;
      snakeY[1] = 40;
      snakeX[2] = 56;
      snakeY[2] = 40;

      gameOver = false;

      delay(300);
    }

    return;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(4, 4);
  display.print("SCORE: ");
  display.println(score);

  display.drawFastHLine(0,15,128, SSD1306_WHITE);

  display.fillCircle(foodX + 2, foodY + 2, 2, SSD1306_WHITE);

  if(digitalRead(LEFT_KEY) == LOW && dirX == 0 && dirY != 0){
    dirX = -4;
    dirY = 0;
  }else if(digitalRead(UP_KEY) == LOW && dirY == 0){
    dirX = 0;
    dirY = -4;
  }else if(digitalRead(RIGHT_KEY) == LOW && dirX == 0){
    dirX = 4;
    dirY = 0;
  }else if(digitalRead(DOWN_KEY) == LOW && dirY == 0){
    dirX = 0;
    dirY = 4;
  }

  if(millis() - lastMove >= 150){
    lastMove = millis();

    if (dirX != 0 || dirY != 0){
      for (int i = len - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
      }

      snakeX[0] += dirX;
      snakeY[0] += dirY;

      if(snakeX[0] >= 128){
        snakeX[0] = 0;
      }else if(snakeX[0] < 0){
        snakeX[0] = 124;
      }

      if(snakeY[0] >= 64){
        snakeY[0] = 16;
      }else if(snakeY[0] < 16){
        snakeY[0] = 60;
      }

      for(int i = 1; i < len; i++){
        if(snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]){
          gameOver = true;
        }
      }
    }

  }

  if(snakeX[0] == foodX && snakeY[0] == foodY){
    score++;

    if(len < 100){
      snakeX[len] = snakeX[len - 1];
      snakeY[len] = snakeY[len - 1];
      len++;
    }

    foodX = random(0,32)*4;
    foodY = random(4,16)*4;
  }

  for(int i = 0; i < len; i++){
    display.fillRect(snakeX[i], snakeY[i], 4, 4, SSD1306_WHITE);
  }

  display.display();
}
