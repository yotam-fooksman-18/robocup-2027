#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "connections.h"
#include "ul_alg.h"
#include"screen_manage.h"
#include"Gyro.h"
#include "find_ball.h"
#include"motor.h"
int menu_number = 1;
 uint8_t PIN_A  = 26;
 uint8_t PIN_B  = 27;
uint8_t PIN_SW = 4;
int8_t TRANSITIONS_PER_CLICK = 4;
volatile int32_t count = 0;
volatile int8_t  sub = 0;
volatile uint8_t prev = 0;
int last_c=0;
option main_options[5] = {
  {"calib gyro",     1, calibrate_gyro},
  {"switch goals",       2, switch_goals},
  {"ball values",        3, ball_values},
  {"Change ul", 4, change_ul_distance},
  {"change mode", 5, change_mode}
};

option ul_options[4] = {
  {"set width",     1, []{ set_ul(0); }},
  {"set length",    2, []{ set_ul(1); }},
  {"set goal dist", 3, []{ set_ul(2); }},
  {"back",          4, back}
};
 extern U8G2_SSD1327_WS_128X128_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
void init_screen() {
 


  // 1) I2C scan: prints the address of anything connected
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("Found I2C device at 0x"));
      Serial.println(a, HEX);
    }
  }

  // 2) Init the screen and draw a border + text
  display.begin();
  // display.setI2CAddress(0x7A);   // use this if the scan found 0x3D
display.setFontPosTop();
  display.firstPage();
  do {
    display.setFont(u8g2_font_6x12_tr);
    display.drawFrame(0, 0, 128, 128);   // border shows if the whole area is visible
    display.drawStr(10, 20, "Done setup!");
  } while (display.nextPage());
}
void display_menu(option optionsP[],int size){
for(int i = 0; i < size; i++){
    display.setCursor(0, 0); 
    display.drawStr(0, 128/size*i, optionsP[i].name);
}

}
void onEncoder() {   // runs on every A/B change
  prev = ((prev << 2) | (digitalRead(PIN_A) << 1) | digitalRead(PIN_B)) & 0x0F;
  sub += table[prev];

  if (sub >= TRANSITIONS_PER_CLICK)       { count++; sub = 0; }
  else if (sub <= -TRANSITIONS_PER_CLICK) { count--; sub = 0; }
}
void encoder_begin(){
    pinMode(PIN_A, INPUT_PULLUP);
  pinMode(PIN_B, INPUT_PULLUP);
  pinMode(PIN_SW, INPUT_PULLUP);

  prev = (digitalRead(PIN_A) << 1) | digitalRead(PIN_B);
  attachInterrupt(digitalPinToInterrupt(PIN_A), onEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_B), onEncoder, CHANGE);
}

void update_screen(){
  int size;
  option *options;
  switch(menu_number){
    case 1:
      options = main_options;
      size = 5;// important for changing the menu size when switching between menus
      break;
    case 2:
      options = ul_options;
      size = 4; // important for changing the menu size when switching between menus
      break;
  default:
  return;
  }
int row_width = 128/size;

  static int32_t lastCount = 0;
  static bool lastPressed = false;

  noInterrupts();
  int32_t c = count;
  interrupts();

  bool pressed = (digitalRead(PIN_SW) == LOW);
 bool just_pressed = pressed && !lastPressed;
  if (c != lastCount) {
    Serial.print(F("Count: "));
    Serial.println(c);
    lastCount = c;
  }
  if (pressed != lastPressed) {
    Serial.println(pressed ? F("Button pressed") : F("Button released"));
    lastPressed = pressed;
    delay(10);   // crude debounce
  }
if (c == last_c && pressed != lastPressed) return;
 int selectedOption;
if (c>0)selectedOption = c % size;
else selectedOption = (size + (c % size)) % size;  // handle negative values
    display.firstPage();
    do{
  display_menu(options,size);
          display.drawDisc(128-row_width,selectedOption * row_width + row_width / 2, row_width / 2, U8G2_DRAW_ALL);   
       }   while (display.nextPage());
       last_c = c;
  if (just_pressed) {
    options[selectedOption].action();
  }
  
}







void calibrate_gyro(){
  Serial.println("Calibrating gyro...");
  changeX(getX());
}
void switch_goals(){
  Serial.println("Switching goals...");
  // change_goals();
}
void ball_values(){

  Serial.println("Ball values...");
  mBR.stop();
  mBL.stop();
  mFR.stop();
  mFL.stop();
delay(500);
while (digitalRead(PIN_SW)){
  ball = find_ball();
  display.firstPage();
do{
  
  display.setCursor(0,0);
  display.print("dist: ");
  display.println(ball.distance);
display.print("angle: "); 
  display.println(ball.angle);
}     while (display.nextPage());
}

}
void change_ul_distance(){
 menu_number = 2;

}
void set_ul(int num){

  switch(num){
    case 0:
      Serial.println("Setting width");
      int new_width = change_dimentions(0);
      if (new_width > 0) {
     court_width = new_width;
      } else {
        Serial.println("Invalid width measurement");
      }
      break;
    case 1:
      Serial.println("Setting length");
      int new_length = change_dimentions(1);
      if (new_length > 0) {
        court_length = new_length;
      } else {
        Serial.println("Invalid length measurement");
      }
      court_length = change_dimentions(1);
      break;
    case 2:
          Serial.println("Setting goal distance");
    int new_goal_distance = change_dimentions(2);
      if (new_goal_distance > 0) {
        goal_distance = new_goal_distance;
      } else {
        Serial.println("Invalid goal distance measurement");
      }

      goal_distance = measures[2] + measures[0] + ul_sensors_distance;
      break;
  }

}
void change_mode(){
  display.firstPage();

  strike_mode = !strike_mode;
  Serial.print("Strike mode: ");
  Serial.println(strike_mode ? "ON" : "OFF");
  display.clearBuffer();
    do{
  display.setCursor(0, 64);
  display.print("Strike mode: ");
  display.print(strike_mode ? "ON" : "OFF");
  }
     while (display.nextPage());
  delay(500); 
menu_number = 1;
count = 0;
}
void back(){
  menu_number = 1;
count = 0;
}