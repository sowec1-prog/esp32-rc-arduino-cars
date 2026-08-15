#include "Motors.h"

CarMotors::CarMotors(int in1, int in2, int in3, int in4, int enA, int enB) 
  : _in1(in1), _in2(in2), _in3(in3), _in4(in4), _enA(enA), _enB(enB) {}

void CarMotors::begin() {
  pinMode(_in1, OUTPUT); pinMode(_in2, OUTPUT);
  pinMode(_in3, OUTPUT); pinMode(_in4, OUTPUT);
  
  // Nové ESP32 API pro PWM (funguje na starých i nových verzích desky)
  ledcAttach(_enA, freq, resolution);
  ledcAttach(_enB, freq, resolution);
  
  stop();
}

void CarMotors::forward(int speed) {
  digitalWrite(_in1, HIGH); digitalWrite(_in2, LOW);
  digitalWrite(_in3, HIGH); digitalWrite(_in4, LOW);
  ledcWrite(_enA, speed);
  ledcWrite(_enB, speed);
}

void CarMotors::backward(int speed) {
  digitalWrite(_in1, LOW); digitalWrite(_in2, HIGH);
  digitalWrite(_in3, LOW); digitalWrite(_in4, HIGH);
  ledcWrite(_enA, speed);
  ledcWrite(_enB, speed);
}

void CarMotors::left(int speed) {
  digitalWrite(_in1, LOW); digitalWrite(_in2, HIGH);
  digitalWrite(_in3, HIGH); digitalWrite(_in4, LOW);
  ledcWrite(_enA, speed);
  ledcWrite(_enB, speed);
}

void CarMotors::right(int speed) {
  digitalWrite(_in1, HIGH); digitalWrite(_in2, LOW);
  digitalWrite(_in3, LOW); digitalWrite(_in4, HIGH);
  ledcWrite(_enA, speed);
  ledcWrite(_enB, speed);
}

void CarMotors::stop() {
  digitalWrite(_in1, LOW); digitalWrite(_in2, LOW);
  digitalWrite(_in3, LOW); digitalWrite(_in4, LOW);
  ledcWrite(_enA, 0);
  ledcWrite(_enB, 0);
}