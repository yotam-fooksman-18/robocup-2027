#include<Arduino.h>
#include <Servo.h>
#include<Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include "motor.h"
#include "mcp.h"
#include "Gyro.h"
#include "mcp.h"
#include "connections.h"
#include "screen_manage.h"
#include "ul_alg.h"
#include "driving_alg.h"
#include "find_ball.h"
#include"line_manage.h"



 extern Motor mFR(M1A,M1B,0);
 extern Motor mFL(M2A,M2B,0);
 extern Motor mBR(M3A,M3B,0);
 extern Motor mBL(M4A,M4B,0);

bool catch_ball = false;
cord old_cord = {-1,-1};
void setup(){


  sensorsInit();
  Serial.println("c = התחלה/סיום כיול (הזיזי את הרובוט על ירוק ולבן), p = הדפסת ערכים");
  Serial.begin(115200);
  Wire1.setSDA(17);
  Wire1.setSCL(16);
  Wire1.begin();
  Wire1.setClock(400000);
  mcpBegin();
    if (!gyro.begin()) Serial.println(F("Gyro missing!"));
pinMode(M1A, OUTPUT);
pinMode(M1B, OUTPUT);
pinMode(M2A, OUTPUT);
pinMode(M2B, OUTPUT);
pinMode(M3A, OUTPUT);
pinMode(M3B, OUTPUT);
pinMode(M4A, OUTPUT);
pinMode(M4B, OUTPUT);
begin_ultrasonic();
    init_screen();
encoder_begin();
setup_mcp();
}
void loop(){
  ball = find_ball();
 loop_sensor();
  update_screen();
 //פונקציות מודל
 cord current_cord = send_cord(old_cord.x,old_cord.y);
  if (ball.distance<20 && abs(ball.angle)<10){
    catch_ball = true;
    strike_mode = true;
    //דריבלר
  }else catch_ball = false;
//פה יש חישוב של תקשורת בין הרובוטים
if (!strike_mode) drive_to_gate(current_cord);
else if (!catch_ball) drive_to_ball(ball.distance,ball.angle,current_cord);
else ;//הבקעה וקיקר;-
//פונקציות מצפן








old_cord = current_cord;
}

