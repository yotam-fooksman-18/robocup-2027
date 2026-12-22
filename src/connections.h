#pragma once
#include<Arduino.h>
#include"motor.h"
#define SDA0p  18
#define SCL0p  19
#define SDA1p  17
#define SCL1p  16
#define DST0 15
#define DSR0 14
#define DST1 0
#define DSR1 1
#define DST2 25  
#define DSR2 24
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
#define M1A 6
#define M1B 37
#define M2A 7
#define M2B 10
#define M3A 8
#define M3B 4
#define M4A 9
#define M4B 23
#define PIN_A   26
 #define PIN_B  27
#define PIN_SW  3
extern int court_width ;
extern int court_length ;
extern int goal_distance ;
extern int goal_width;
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

