#pragma once
#include<Arduino.h>
#include"connections.h"
struct sensor{
    int tx;
    int rx;
HardwareSerial &us;
};
struct cord{
    int x;
    int y;
};
sensor ul_sensors[4] = {{DST0,DSR0,Serial1},{DST1,DSR1,Serial2},{DST2,DSR2,Serial3},{DST3,DSR3,Serial4}};

void init_ultrasonic(sensor ul_sensor);
extern int measures[4];
int measure_distance(sensor ul_sensor);
cord send_cord(int oldX, int oldY);
cord goal_cords= {court_width/2,100};

extern int change_dimentions(int num);
