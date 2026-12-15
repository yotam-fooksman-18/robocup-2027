#pragma once
#include<Arduino.h>
#include <U8g2lib.h>
struct option{
const char *name; 
   int num;
    void (*action)();   
};



void back();
void init_screen();
void display_menu(option optionsP[],int size);
void onEncoder();
void encoder_begin();
void update_screen();
void calibrate_gyro();
void change_ul_distance();
void back();
void set_ul(int num);
void ball_values();
void switch_goals();
void change_mode();
extern int menu_number;
extern option main_options[5];

extern int measures[4];
 extern U8G2_SSD1327_WS_128X128_1_HW_I2C display;