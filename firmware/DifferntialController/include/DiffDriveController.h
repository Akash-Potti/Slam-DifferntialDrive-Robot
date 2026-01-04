#pragma once
#include "Encoder.h"
#include "MotorDriver.h"
#include "PIDController.h"
#include "MPU6050.h"

class DiffDriveController
{
public:
    DiffDriveController(
        Encoder &encL,
        Encoder &encR,
        MotorDriver &motorL,
        MotorDriver &motorR,
        PIDController &pidL,
        PIDController &pidR,
        MPU6050 &imu,
        float wheelRadius,
        float wheelSeparation);

    void update(float targetWL, float targetWR, float dt);

private:
    Encoder &encoderL;
    Encoder &encoderR;
    MotorDriver &motorL;
    MotorDriver &motorR;
    PIDController &pidL;
    PIDController &pidR;
    MPU6050 &imu;

    long prevTicksL = 0;
    long prevTicksR = 0;

    float x = 0.0f;
    float y = 0.0f;
    float theta = 0.0f;

    float wheelRadius;
    float wheelSeparation;

    static constexpr float CPR = 2340.0f;
    static constexpr float TWO_PI_F = 6.283185307f;
    static constexpr float Ksync = 0.4f;
    static constexpr int PWM_MIN = 160;
};
