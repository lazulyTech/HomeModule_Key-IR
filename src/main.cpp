#include <Arduino.h>
#include <EspNow.h>
#include "EspNow_setup.hpp"
#include "private.hpp"
#include <ESP32Servo.h>

#define PIN_SERVO D1
#define PIN_FET D4
#define LED_B D2
#define LED_R D3

#define SERVO_NEWTRAL 85
#define SERVO_ANG 37

EspNow* espNow;
Servo swServo;
void switch_on();
void switch_off();

void setup() {
  pinMode(PIN_FET, OUTPUT);
  digitalWrite(PIN_FET, LOW);
  pinMode(PIN_SERVO, OUTPUT);
  digitalWrite(PIN_SERVO, LOW);
  pinMode(LED_R, OUTPUT);
  digitalWrite(LED_R, LOW);
  pinMode(LED_B, OUTPUT);
  digitalWrite(LED_B, LOW);

  espNow = new EspNow();
  espNow->set_RecvCallback(OnDataRecv);
  espNow->set_SentCallback(OnDataSent);
  espNow->addPeer(hostAddr);
  espNow->Init(MEMBER, sizeof(sendStruct));

  switch_off();
  delay(1000);
}

void loop() {
  
}

void switch_on() {
  digitalWrite(PIN_FET, HIGH);
  delay(50);
  swServo.attach(PIN_SERVO);
  swServo.write(SERVO_NEWTRAL);
  delay(100);

  swServo.write(SERVO_NEWTRAL - SERVO_ANG);
  delay(500);

  swServo.write(SERVO_NEWTRAL);
  delay(100);
  swServo.detach();
  delay(50);
  digitalWrite(PIN_FET, LOW);
}

void switch_off() {
  digitalWrite(PIN_FET, HIGH);
  delay(50);
  swServo.attach(PIN_SERVO);
  swServo.write(SERVO_NEWTRAL);
  delay(100);

  swServo.write(SERVO_NEWTRAL + SERVO_ANG);
  delay(500);

  swServo.write(SERVO_NEWTRAL);
  delay(100);
  swServo.detach();
  delay(50);
  digitalWrite(PIN_FET, LOW);
}

void OnDataSent(const uint8_t* macAddr, esp_now_send_status_t status){}
void OnDataRecv(const uint8_t* macAddr, const uint8_t* data, int len){
  dataStruct buf;
  memcpy(&buf, data, sizeof(buf));

  digitalWrite(LED_B, HIGH);

  if (buf.state == false) {
    switch_off();
  }
  if (buf.state == true) {
    switch_on();
  }
  
  digitalWrite(LED_B, LOW);
}
