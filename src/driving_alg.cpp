#include <Arduino.h>
#include "motor.h"
#include "Gyro.h"
#include "ul_alg.h"
#include "connections.h"
#include "find_ball.h"
#include "screen_manage.h"
#include "line_manage.h"
void drive_to_angle(int angle, cord robot_cord,int speed,int turn){
  ball_pos line_pos =  loop_sensor();
    if (abs(angle -line_pos.angle)<90 && line_pos.angle >181)return;
    int  wheelAngle [4]= {-135, -45, 45, 135};
  int out[4];
  int maxVal = 255;
      for (int i = 0; i < 4; i++) {
    out[i] = speed * cos((angle - wheelAngle[i]) * DEG_TO_RAD) + turn;
    if (fabs(out[i]) > maxVal) maxVal = fabs(out[i]);
  }
  mBL.move_int(out[0]*255/maxVal);
    mFL.move_int(out[1]*255/maxVal);
    mFR.move_int(out[2]*255/maxVal);
    mBR.move_int(out[3]*255/maxVal);

}
void drive_to_ball(int ball_dist, int ball_angle, cord robot_cord){
if(ball_dist<200){
    if(abs(ball_angle)<=45){
        drive_to_angle(ball_angle,robot_cord,master_speed,0);
    }else if (abs(ball_angle )<80){
        drive_to_angle(ball_angle+(ball_angle>=0 ? 1 : -1)*15,robot_cord,master_speed,0);
    }else if (abs(ball_angle)<135){
        drive_to_angle(180,robot_cord,master_speed,0);
}else{
    drive_to_angle( -1*(ball_angle/abs(ball_angle)*135),robot_cord,master_speed,0);
}}
 else{
    if (abs(ball_angle)>90){
  
if (ball_angle< -160 || ball_angle>160){drive_to_angle(135*(ball_angle>=0 ? 1 : -1),robot_cord,ball_dist/2,0);}
        else{drive_to_angle(ball_angle+(ball_angle>=0 ? 1 : -1)*15 ,robot_cord,master_speed,0);}
    }else{
        drive_to_angle(ball_angle,robot_cord,master_speed,0);
  
    }


}
//this alg is not grate for when the ball is behind the robot 
}
void drive_to_gate( cord robot_cord){
    if (robot_cord.x == -1 || robot_cord.y == -1){
        return;
    }
    float angle = atan2(goal_cords.y-robot_cord.y,goal_cords.x-robot_cord.x)*180/PI;
    float distx = goal_cords.x-robot_cord.x;
    float disty = goal_cords.y-robot_cord.y;
    float dist = sqrt(distx*distx+disty*disty);
    if (dist>200){
        float turn = (angle-getX())/180*master_speed;
        drive_to_angle(angle,robot_cord,master_speed,turn);
    }else{
        drive_to_angle(angle,robot_cord,master_speed,0);
    }

}