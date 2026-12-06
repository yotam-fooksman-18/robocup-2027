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



 extern Motor mFR(49,50,0);
 extern Motor mFL(51,52,0);
 extern Motor mBR(53,54,0);
 extern Motor mBL(55,56,0);

bool catch_ball = false;

void setup(){
  Serial.begin(115200);
  Wire1.setSDA(17);
  Wire1.setSCL(16);
  Wire1.begin();
  mcpBegin();
    if (!gyro.begin()) Serial.println(F("Gyro missing!"));
   for (int i =49;i<57;i++){
    pinMode(i,OUTPUT);
   }

}
void loop(){
  

}

