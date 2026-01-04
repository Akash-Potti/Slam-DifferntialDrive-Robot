#include "PIDController.h"

PIDController::PIDController(float kp, float ki)
    : Kp(kp), Ki(ki) {}

float PIDController::update(float error, float dt)
{
    integral += error * dt;
    return Kp * error + Ki * integral;
}

void PIDController::reset()
{
    integral = 0.0f;
}
