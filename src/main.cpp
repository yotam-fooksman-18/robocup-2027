#include<Arduino.h>
#include <Servo.h>
#include<Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include "motor.h"
#include "Gyro.h"
#include "mcp.h"
#include "connections.h"
#include "screen_manage.h"
#include "ul_alg.h"
#include "driving_alg.h"
#include "find_ball.h"
#include"line_manage.h"
#include <SPI.h>
#include <RF24.h>

RF24 radio(8, 7);
const byte ADDR[6] = "ROBOT";

struct __attribute__((packed)) Packet {
  uint8_t magic;
  uint8_t sequence;
  int16_t posX, posY;
  int16_t ballAngle;
  uint16_t ballDistance;
};  // 10 בייט

Packet local = {0xA5, 0, 0, 0, 0, 65535};
Packet peer;
bool connected = false;
uint8_t lastSeq = 0;
uint32_t lastRx = 0, lastTx = 0;
uint32_t sendInterval;


 extern Motor mFR(M1A,M1B,0);
 extern Motor mFL(M2A,M2B,0);
 extern Motor mBR(M3A,M3B,0);
 extern Motor mBL(M4A,M4B,0);

bool catch_ball = false;
cord old_cord = {-1,-1};
    Packet p;
void setup(){


  sensorsInit();
  Serial.println("c = התחלה/סיום כיול (הזיזי את הרובוט על ירוק ולבן), p = הדפסת ערכים");
  Serial.begin(115200);
  Wire1.setSDA(17);
  Wire1.setSCL(16);
  Wire1.begin();
  Wire1.setClock(400000);
  mcpBegin();
    if (!gyro.begin()) Serial.println(F("Gyro missing!"));
pinMode(M1A, OUTPUT);
pinMode(M1B, OUTPUT);
pinMode(M2A, OUTPUT);
pinMode(M2B, OUTPUT);
pinMode(M3A, OUTPUT);
pinMode(M3B, OUTPUT);
pinMode(M4A, OUTPUT);
pinMode(M4B, OUTPUT);
begin_ultrasonic();
    init_screen();
encoder_begin();
setup_mcp();
  randomSeed(analogRead(A0));
  sendInterval = 25 + random(0, 6);   // הבדל קטן בין הרובוטים נגד התנגשויות

  if (!radio.begin()) { Serial.println("NRF24 FAIL"); while (1) {} }
  radio.setChannel(76);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setRetries(3, 5);
  radio.setPayloadSize(sizeof(Packet));
  radio.openWritingPipe(ADDR);
  radio.openReadingPipe(1, ADDR);
  radio.startListening();
}
void receive() {
  while (radio.available()) {

    radio.read(&p, sizeof(p));
    if (p.magic != 0xA5) continue;
    if (connected && (int8_t)(p.sequence - lastSeq) <= 0) continue;
    lastSeq = p.sequence;
    peer = p;
    lastRx = millis();
    connected = true;
  }
}

void send() {
  local.sequence++;
  radio.stopListening();
  radio.write(&local, sizeof(local));
  radio.startListening();
}
void loop(){
  ball = find_ball();
 loop_sensor();
  update_screen();
 //פונקציות מודל
 cord current_cord = send_cord(old_cord.x,old_cord.y);
  if (ball.distance<20 && abs(ball.angle)<10){
    catch_ball = true;
    strike_mode = true;
    //דריבלר
  }else catch_ball = false;
//פה יש חישוב של תקשורת בין הרובוטים
  if (millis() - lastTx >= sendInterval) {
    lastTx = millis();
    send();
  }
  receive();

  if (connected && millis() - lastRx > 250) {
    connected = false;
    Serial.println("PEER LOST");
  }
  if (p.ball_distnace<ball.distance)strike_mode = false;
  else strike_mode = true;
if (!strike_mode) drive_to_gate(current_cord);
else if (!catch_ball) drive_to_ball(ball.distance,ball.angle,current_cord);
else ;//הבקעה וקיקר;-
//פונקציות מצפן








old_cord = current_cord;
}







