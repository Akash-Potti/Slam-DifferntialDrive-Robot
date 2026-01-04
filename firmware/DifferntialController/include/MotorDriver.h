#pragma once
#include <Arduino.h>

class MotorDriver
{
public:
    MotorDriver(uint8_t pwmPin,
                uint8_t in1,
                uint8_t in2,
                uint8_t pwmChannel);

    void begin();
    void setPWM(int pwm);

private:
    uint8_t pwmPin;
    uint8_t inPin1;
    uint8_t inPin2;
    uint8_t channel;
};  
