#include"motor.h"
#include <Arduino.h>
Motor::Motor(const int IN1p,const int IN2p, int offs) : IN1pin(IN1p),IN2pin(IN2p),offset(offs){};
void Motor::move(int in1,int in2){
if(in1!= 0 && in2!=0){
    Serial.println("Error - motor double HIGH");
    return;
}
analogWrite(IN1pin,in1);
analogWrite(IN2pin,in2);
}
void Motor::move_int(int speed){
if (speed>0){
    move(abs(speed),0);
}else{
        move(0,abs(speed));
}
}
void Motor::stop(){
    move(0,0);
}
void Motor::hard_stop(){
  analogWrite(IN1pin,100);
analogWrite(IN2pin,100);
}
