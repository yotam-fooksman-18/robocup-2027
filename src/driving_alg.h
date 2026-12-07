#pragma once
#include <Arduino.h>
#include "motor.h"
#include "Gyro.h"
#include "ul_alg.h"
#include "connections.h"
#include "find_ball.h"
#include "screen_manage.h"
#include "line_manage.h"
void drive_to_ball(int ball_dist, int ball_angle, cord robot_cord);
void drive_to_angle(int angle, cord robot_cord);
void drive_to_gate( cord robot_cord);
  

