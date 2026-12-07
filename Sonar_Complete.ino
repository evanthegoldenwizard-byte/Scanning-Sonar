#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <math.h>
#include <ESP32Servo.h>

#define TFT_CS   0
#define TFT_RST  1
#define TFT_DC   45
#define TFT_MOSI 3
#define TFT_SCLK 46
#define TRIG_PIN 14
#define ECHO_PIN 15
#define A 34
#define B 33
#define LEFT 21
#define RIGHT 10


Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
int oldX = 159;
int oldY = 195;
int x;
int y;
int position;
int mode_two_position = 0;
int pingX;
int pingY;
int range = 100;
float rate = 135.0 / range;
int i;
int distance;
int numbers[61] = {100};
int mode = 1;



uint16_t color = tft.color565(84, 189, 86);
uint16_t color2 = tft.color565(171, 242, 107);


void drawLines(int x, int y, int oldX, int oldY){
  tft.drawLine(159, 60, oldX, oldY, ST77XX_BLACK);
  tft.drawLine(158, 60, oldX - 1, oldY, ST77XX_BLACK);
  tft.drawLine(160, 60, oldX + 1, oldY, ST77XX_BLACK);
  tft.drawLine(159, 61, oldX, oldY + 1, ST77XX_BLACK);
  tft.drawLine(158, 61, oldX - 1, oldY + 1, ST77XX_BLACK);
  tft.drawLine(160, 61, oldX + 1, oldY + 1, ST77XX_BLACK);
  tft.drawLine(159, 62, oldX, oldY + 2, ST77XX_BLACK);
  tft.drawLine(158, 62, oldX - 1, oldY + 2, ST77XX_BLACK);
  tft.drawLine(160, 62, oldX + 1, oldY + 2, ST77XX_BLACK);

  tft.drawLine(159, 60, 159 - x, 60 + y, color2);
  tft.drawLine(158, 60, 158 - x, 60 + y, color2);
  tft.drawLine(160, 60, 160 - x, 60 + y, color2);
  tft.drawLine(159, 61, 159 - x, 61 + y, color2);
  tft.drawLine(158, 61, 158 - x, 61 + y, color2);
  tft.drawLine(160, 61, 160 - x, 61 + y, color2);
  tft.drawLine(159, 62, 159 - x, 62 + y, color2);
  tft.drawLine(158, 62, 158 - x, 62 + y, color2);
  tft.drawLine(160, 62, 160 - x, 62 + y, color2);

  tft.fillCircle(159, 57, 7, color2);

  tft.fillRect(19, 55, 133, 5, color);
  tft.fillRect(167, 55, 133, 5, color);
}

Servo myServo;


float duration, distance_cm;
void setup() {
  Serial.begin(9600);
  myServo.attach(13);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI);
  tft.init(240, 320);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  
 


  pinMode(A, INPUT);
  pinMode(B, INPUT);
  pinMode(LEFT, INPUT);
  pinMode(RIGHT, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);


  tft.fillCircle(159, 60, 140, color);
  tft.fillCircle(159, 60, 135, ST77XX_BLACK);
  tft.fillRect(0, 0, 320, 59, ST77XX_BLACK);
  tft.fillRect(19, 55, 281, 5, color);
  tft.fillCircle(159, 57, 7, color2);
  tft.setCursor(27, 10);
  tft.print("Button A: Scan Mode   Button B: Distance Mode");
  // numbers[10] = 40;
}


void loop() {
  while(mode == 1){
    for(int position = 0; position <= 180; position++){
      if(digitalRead(B)){
        mode_two_position = position;
        mode = 2;
        break;
      }
      myServo.write(position);
      int x = cos(position * (M_PI / 180)) * 135;
      int y = sin(position * (M_PI / 180)) * 135;
      drawLines(x, y, oldX, oldY);
      oldX = 159 - x;
      oldY = 60 + y;
      // if(position % 6 == 0){
      //   i = position / 6;
      //   digitalWrite(TRIG_PIN, HIGH);
      //   delay(10);
      //   digitalWrite(TRIG_PIN, LOW);
      //   duration = pulseIn(ECHO_PIN, HIGH);
      //   distance_cm = duration * 0.017;
      //   numbers[i] = distance_cm;
      //   Serial.print("distance: ");
      //   Serial.print(distance_cm);
      //   Serial.println(" cm");
      // }
      
      if(position % 3 == 0){
        i = position / 3;
        digitalWrite(TRIG_PIN, HIGH);
        delay(10);
        digitalWrite(TRIG_PIN, LOW);
        duration = pulseIn(ECHO_PIN, HIGH);
        distance_cm = duration * 0.017;
        numbers[i] = distance_cm;
        Serial.print("distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");

        for(int dex = 0; dex <= 60; dex++){
          if(numbers[dex] <= range){      
            pingX = 159 - (cos((dex * 3) * (M_PI / 180)) * (numbers[dex] * rate));
            pingY = 60 + (sin((dex * 3) * (M_PI / 180)) * (numbers[dex] * rate));
            tft.fillCircle(pingX, pingY, 1, ST77XX_RED);
        }
      }
      
  }
      delay(30);
    }
    for(int position = 180; position >= 0; position--){
      if(digitalRead(B)){
        if(mode == 1){
          mode_two_position = position;
        }
        mode = 2;
        tft.fillCircle(159, 60, 135, ST77XX_BLACK);
        tft.setCursor(27, 10);
        tft.print("Button A: Scan Mode   Button B: Distance Mode");
        int x = cos(mode_two_position * (M_PI / 180)) * 135;
        int y = sin(mode_two_position * (M_PI / 180)) * 135;
        drawLines(x, y, oldX, oldY);
        oldX = 159 - x;
        oldY = 60 + y;
        for(int dex = 0; dex <= 60; dex++){
          numbers[dex] = 800;
        }
        tft.setCursor(10, 215);
        tft.print("Distance: ");
        break;
      }
      myServo.write(position);
      int x = cos(position * (M_PI / 180)) * 135;
      int y = sin(position * (M_PI / 180)) * 135;
      drawLines(x, y, oldX, oldY);
      oldX = 159 - x;
      oldY = 60 + y;

      // if(position % 6 == 0){
        
      // }
      
      if(position % 3 == 0){
        i = position / 3;
        digitalWrite(TRIG_PIN, HIGH);
        delay(10);
        digitalWrite(TRIG_PIN, LOW);
        duration = pulseIn(ECHO_PIN, HIGH);
        distance_cm = duration * 0.017;
        numbers[i] = distance_cm;
        Serial.print("distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");

        for(int dex = 0; dex <= 60; dex++){
          if(numbers[dex] <= range){      
            pingX = 159 - (cos((dex * 3) * (M_PI / 180)) * (numbers[dex] * rate));
            pingY = 60 + (sin((dex * 3) * (M_PI / 180)) * (numbers[dex] * rate));
            tft.fillCircle(pingX, pingY, 1, ST77XX_RED);
        }
      }
  }
      delay(30);
    }
  }
  while(mode == 2){
    if(digitalRead(LEFT)){
      if(mode_two_position > 1){
        mode_two_position--;
      }
      else{
        mode_two_position = 0;
      }
      myServo.write(mode_two_position);
      int x = cos(mode_two_position * (M_PI / 180)) * 135;
      int y = sin(mode_two_position * (M_PI / 180)) * 135;
      drawLines(x, y, oldX, oldY);
      oldX = 159 - x;
      oldY = 60 + y;
      delay(6);
    }
    if(digitalRead(RIGHT)){
      if(mode_two_position < 179){
        mode_two_position++;
      }
      else{
        mode_two_position = 180;
      }
      myServo.write(mode_two_position);
      int x = cos(mode_two_position * (M_PI / 180)) * 135;
      int y = sin(mode_two_position * (M_PI / 180)) * 135;
      drawLines(x, y, oldX, oldY);
      oldX = 159 - x;
      oldY = 60 + y;
      delay(6);
    }
    if(digitalRead(A)){
      mode = 1;
      for(int position = mode_two_position; position > 0; position--){
        myServo.write(position);
        int x = cos(position * (M_PI / 180)) * 135;
        int y = sin(position * (M_PI / 180)) * 135;
        drawLines(x, y, oldX, oldY);
        oldX = 159 - x;
        oldY = 60 + y;
        delay(6);
      }
      tft.fillRect(10, 215, 140, 10, ST77XX_BLACK);
      break;
    }
    digitalWrite(TRIG_PIN, HIGH);
    delay(10);
    digitalWrite(TRIG_PIN, LOW);
    duration = pulseIn(ECHO_PIN, HIGH);
    distance_cm = duration * 0.017;

    if(distance_cm < 795){
    tft.fillRect(70, 215, 72, 10, ST77XX_BLACK);
    tft.setCursor(70, 215);
    tft.print(distance_cm);
    tft.print(" cm");
    }
    else{
      tft.fillRect(70, 215, 60, 10, ST77XX_BLACK);
      tft.setCursor(70, 215);
      tft.print("Out of Range");
    }
    
  }
}