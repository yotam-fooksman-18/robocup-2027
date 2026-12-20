#pragma once
#include<Arduino.h>
#include"connections.h"
bool ltcSelect(int chip, int ch);
 bool ltcRead(int chip, uint16_t &value);
 void sensorsInit();
void sensorsUpdate() ;
float normalized(int i) ;
ball_pos loop_sensor();