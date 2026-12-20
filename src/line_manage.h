#pragma once
#include<Arduino.h>
static bool ltcSelect(int chip, int ch);
static bool ltcRead(int chip, uint16_t &value);
static void sensorsInit();
static void sensorsUpdate() ;
static float normalized(int i) ;
void loop_sensor();