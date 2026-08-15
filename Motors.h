#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

class CarMotors {
  public:
    CarMotors(int in1, int in2, int in3, int in4, int enA, int enB);
    void begin();
    void forward(int speed);
    void backward(int speed);
    void left(int speed);
    void right(int speed);
    void stop();
  private:
    int _in1, _in2, _in3, _in4, _enA, _enB;
    const int freq = 30000;
    const int resolution = 8;
};

#endif