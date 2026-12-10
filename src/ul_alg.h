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
extern sensor ul_sensors[4];

void begin_ultrasonic();
extern int measures[4];
int measure_distance(sensor ul_sensor);
cord send_cord(int oldX, int oldY);
extern cord goal_cords;

 int change_dimentions(int num);
