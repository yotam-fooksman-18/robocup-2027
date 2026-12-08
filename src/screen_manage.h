#pragma once
#include<Arduino.h>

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
extern option ul_options[4];
extern int measures[4];