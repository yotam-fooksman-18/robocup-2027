#pragma once
#include<Arduino.h>
#include"connections.h"
static bool ltcSelect(int chip, int ch);
static bool ltcRead(int chip, uint16_t &value);
static void sensorsInit();
static void sensorsUpdate() ;
static float normalized(int i) ;
ball_pos loop_sensor();