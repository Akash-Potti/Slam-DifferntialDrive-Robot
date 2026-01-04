#include "MotorDriver.h"

#define PWM_FREQ 20000
#define PWM_RES 8

MotorDriver::MotorDriver(uint8_t pwm,
                         uint8_t in1,
                         uint8_t in2,
                         uint8_t ch)
    : pwmPin(pwm), inPin1(in1), inPin2(in2), channel(ch) {}

void MotorDriver::begin()
{
    pinMode(inPin1, OUTPUT);
    pinMode(inPin2, OUTPUT);

    ledcSetup(channel, PWM_FREQ, PWM_RES);
    ledcAttachPin(pwmPin, channel);
}

void MotorDriver::setPWM(int pwm)
{
    pwm = constrain(pwm, -255, 255);

    if (pwm >= 0)
    {
        digitalWrite(inPin1, LOW);
        digitalWrite(inPin2, HIGH);
        ledcWrite(channel, pwm);
    }
    else
    {
        digitalWrite(inPin1, HIGH);
        digitalWrite(inPin2, LOW);
        ledcWrite(channel, -pwm);
    }
}
