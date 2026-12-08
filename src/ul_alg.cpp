#include<Arduino.h>
#include<connections.h>
#include<ul_alg.h>
#include<SoftwareSerial.h>
int court_width = 1200;
int court_length = 2000;
int goal_distance = 1950;
sensor ul_sensors[4] = {{DST0,DSR0,Serial1},{DST1,DSR1,Serial2},{DST2,DSR2,Serial3},{DST3,DSR3,Serial4}};
cord goal_cords= {court_width/2,100};
int measures[4] = {0,0,0,0};
void begin_ultrasonic(){
for (int i=0;i<4;i++){
ul_sensors[i].us.begin(9600);
}
}
int measure_distance(sensor ul_sensor){
  while (ul_sensor.us.available()) ul_sensor.us.read();   // flush

  ul_sensor.us.write(0x55);

  unsigned long t0 = millis();
  while (ul_sensor.us.available() < 2) {
    if (millis() - t0 > 100) return -1;
  }

  int hi = ul_sensor.us.read();
  int lo = ul_sensor.us.read();
  int d = hi * 256 + lo;
  if (d < 0 || d > 4000) return -1;
  return d;
}
cord send_cord(int oldX, int oldY){
  for (int i=0;i<4;i++){
    measures[i]=measure_distance(ul_sensors[i]);
  }
  int x,y;

if(oldX>0 && oldY>0){
  if (measures[0] == -1 || measures[1] == -1 || measures[2] == -1 || measures[3] == -1){return { -1, -1 };}

  if (not(abs(oldX - ul_sensors_distance/2 -measures[1])> 30)){
    x = court_width - measures[1] - ul_sensors_distance/2;
  }else if(not(abs(oldX - ul_sensors_distance/2 -measures[3])> 30)){
    x = measures[3] + ul_sensors_distance/2;
  }else{
    x=oldX;
  }
  if(not(abs(oldY - ul_sensors_distance/2 -measures[2])> 30)){
    y = court_length - measures[2] - ul_sensors_distance/2;
  }else if(not(abs(oldY - ul_sensors_distance/2 -measures[0])> 30)){
    y = measures[0] + ul_sensors_distance/2;  
  }
else{
    y=oldY;
  }
}else{
x = court_width - measures[1] - ul_sensors_distance/2;
  y = court_length - measures[2] - ul_sensors_distance/2;
}

  x -= sensors_offset_x;
  y -= sensors_offset_y;
  if(x<0 || y<0 || x>court_width || y>court_length){
    return {-1,-1};
  }

  cord result = {x, y};
  return result;
}

extern int change_dimentions(int num){
  int new_measure;
  switch(num){
    case 0:
      new_measure = measures[1] + measures[3] + ul_sensors_distance;
      break;
    default:
      new_measure = measures[0] + measures[2] + ul_sensors_distance;
   
   
  }
  return new_measure;
}



  
    

