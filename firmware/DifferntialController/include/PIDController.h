#pragma once

class PIDController
{
public:
    PIDController(float kp, float ki);
    float update(float error, float dt);
    void reset();

private:
    float Kp, Ki;
    float integral = 0.0f;
};
