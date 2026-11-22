#pragma once
#include<Arduino.h>
#include<connections.h>
struct sensor{
    int tx;
    int rx;

};
struct cord{
    int x;
    int y;
};
sensor ul_sensors[4] = {{DST0,DSR0},{DST1,DSR1},{DST2,DSR2},{DST3,DSR3}};
sensor uls0={DST0,DSR0};
sensor uls1={DST1,DSR1};
sensor uls2={DST2,DSR2};    
sensor uls3={DST3,DSR3};
void init_ultrasonic(sensor ul_sensor);
extern int measures[4];
int measure_distance(sensor ul_sensor);
cord send_cord(int oldX, int oldY);
extern int change_dimentions(int num);
