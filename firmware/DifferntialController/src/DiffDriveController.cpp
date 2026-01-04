#include "DiffDriveController.h"
#include <Arduino.h>
#include <math.h>
#include "MPU6050.h"
DiffDriveController::DiffDriveController(
    Encoder &encL,
    Encoder &encR,
    MotorDriver &mL,
    MotorDriver &mR,
    PIDController &pL,
    PIDController &pR,
    MPU6050 &imuRef,
    float r,
    float b)
    : encoderL(encL),
      encoderR(encR),
      motorL(mL),
      motorR(mR),
      pidL(pL),
      pidR(pR),
      imu(imuRef),
      wheelRadius(r),
      wheelSeparation(b) {}

void DiffDriveController::update(float targetWL,
                                 float targetWR,
                                 float dt)
{
    if (abs(targetWL) < 0.01f && abs(targetWR) < 0.01f)
    {
        pidL.reset();
        pidR.reset();

        motorL.setPWM(0);
        motorR.setPWM(0);
        float gyroYawRate = imu.getYawRate();
        prevTicksL = encoderL.getTicks();
        prevTicksR = encoderR.getTicks();
        Serial.print("D ");
        Serial.print(x, 6);
        Serial.print(" ");
        Serial.print(y, 6);
        Serial.print(" ");
        Serial.print(theta, 6);
        Serial.print(" ");
        Serial.print(0, 4);
        Serial.print(" ");
        // Serial.println(gyroYawRate, 4);
        // Serial.print("V ");
        Serial.println(0, 4);
        return;
    }
    if (dt <= 0.0f || dt > 0.2f)
        return;

    /* ===== READ ENCODERS ===== */
    long currL = encoderL.getTicks();
    long currR = encoderR.getTicks();

    long dL = currL - prevTicksL;
    long dR = currR - prevTicksR;

    prevTicksL = currL;
    prevTicksR = currR;

    float wL = (dL * TWO_PI_F) / (CPR * dt);
    float wR = (dR * TWO_PI_F) / (CPR * dt);

    float errL = targetWL - wL;
    float errR = targetWR - wR;

    float uL = pidL.update(errL, dt);
    float uR = pidR.update(errR, dt);

    float syncErr = wL - wR;
    uL -= Ksync * syncErr;
    uR += Ksync * syncErr;

    if (errL > 0.1f)
        uL += PWM_MIN;
    if (errL < -0.1f)
        uL -= PWM_MIN;
    if (errR > 0.1f)
        uR += PWM_MIN;
    if (errR < -0.1f)
        uR -= PWM_MIN;

    motorL.setPWM((int)uL);
    motorR.setPWM((int)uR);

    float dl = (dL * TWO_PI_F / CPR) * wheelRadius;
    float dr = (dR * TWO_PI_F / CPR) * wheelRadius;

    float dc = 0.5f * (dl + dr);
    float dtheta_enc = (dr - dl) / wheelSeparation;

    imu.update(dt);
    float gyroYawRate = imu.getYawRate(); // rad/s
    float dtheta_imu = gyroYawRate * dt;

    constexpr float ALPHA = 0.99f;
    theta = ALPHA * (theta + dtheta_imu) + (1.0f - ALPHA) * (theta + dtheta_enc);

    x += dc * cosf(theta);
    y += dc * sinf(theta);

    float v = dc / dt;
    float w = gyroYawRate;

    Serial.print("D ");
    Serial.print(x, 6);
    Serial.print(" ");
    Serial.print(y, 6);
    Serial.print(" ");
    Serial.print(theta, 6);
    Serial.print(" ");
    Serial.print(v, 4);
    Serial.print(" ");
    Serial.println(w, 4);
}