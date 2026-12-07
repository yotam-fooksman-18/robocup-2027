#pragma once
#include<Arduino.h>

#define SDA0p  18
#define SCL0p  19
#define SDA1p  17
#define SCL1p  16
#define DST0 15
#define DSR0 14
#define DST1 0
#define DSR1 1
#define DST2 24  
#define DSR2 25 
#define DST3 28
#define DSR3 29 
#define REAp A12
#define REBp A13
#define CDMISO 12
#define CDMOSI 11
#define CDSCK 13
#define CDIRQ 22
#define CDCE 3
#define CDCSN 2
#define M1A 49
#define M1B 50
#define M2A 51
#define M2B 52
#define M3A 53
#define M3B 54
#define M4A 55
#define M4B 56
extern int court_width ;
extern int court_length ;
extern int goal_distance ;
constexpr int sensors_offset_y = 60;
constexpr int sensors_offset_x = 20;
constexpr int ul_sensors_distance = 50;
constexpr int8_t table[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};
extern int master_speed;
extern bool strike_mode ;
struct ball_pos{
    int distance;
    int angle;
};
extern ball_pos ball;