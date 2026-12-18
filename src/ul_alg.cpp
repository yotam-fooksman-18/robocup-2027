#include<Arduino.h>
#include<connections.h>
#include<ul_alg.h>
#include<SoftwareSerial.h>

sensor ul_sensors[4] = {{DST0,DSR0,Serial3},{DST1,DSR1,Serial1},{DST2,DSR2,Serial6},{DST3,DSR3,Serial7}};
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
  if (measures[0] == -1 || measures[1] == -1 || measures[2] == -1 || measures[3] == -1){return { -1, -1 };}

if(oldX>0 && oldY>0){

  int leftx = measures[3] + ul_sensors_distance/2;
  int rightx = court_width - (measures[1] + ul_sensors_distance/2);

  if (abs(leftx - rightx) > 50) {
  if (abs(leftx - oldX)<abs(rightx - oldX)){
    x = leftx;
  }else{
    x = rightx;
  }}
  else{
    x = (leftx + rightx) / 2;
  }

  int topy = measures[0] + ul_sensors_distance/2;
  int bottomy;
  if (x>court_width/2 - goal_width/2 && x<court_width/2 + goal_width/2){
    //the robot is in front of the goal
 bottomy =  goal_distance -(measures[2] + ul_sensors_distance/2);
  }else {
  bottomy =  court_length - (measures[2] + ul_sensors_distance/2);
  }
  if (abs(topy - bottomy) > 50) {
  if (abs(topy - oldY)<abs(bottomy - oldY)){
    y = topy; 
  }else{
    y = bottomy;
  }}
  else{
    y = (topy + bottomy) / 2;
  }

}else{
  y = goal_distance - measures[2] + ul_sensors_distance/2;
  x= measures[3] + ul_sensors_distance/2;
// skips the flashy checks and tyhats okay becuse at the start ofthe game its likley that nothing is actully blocking the sensors and the robot is in the middle of the field so the first reading should be good enough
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
    for (int i=0;i<4;i++){
    measures[i]=measure_distance(ul_sensors[i]);
  }
  if (measures[0] <0 || measures[1] <0|| measures[2] <0 ||measures[3]<0 )return -1;
  switch(num){
    case 0:
      new_measure = measures[1] + measures[3] + ul_sensors_distance;
      break;
    default:
      new_measure = measures[0] + measures[2] + ul_sensors_distance;
   
   
  }
  return new_measure;
}



  
    

