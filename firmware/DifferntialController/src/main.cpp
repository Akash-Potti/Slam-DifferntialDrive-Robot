#include <Arduino.h>
#include "Encoder.h"
#include "MotorDriver.h"
#include "PIDController.h"
#include "DiffDriveController.h"
#include "MPU6050.h"

/* ===== ROBOT GEOMETRY ===== */
constexpr float WHEEL_RADIUS = 0.035f;
constexpr float WHEEL_SEPARATION = 0.180f;

/* ===== MOTOR PINS ===== */
#define LEFT_PWM 25
#define LEFT_IN1 26
#define LEFT_IN2 27
#define RIGHT_PWM 14
#define RIGHT_IN1 12
#define RIGHT_IN2 13

/* ===== ENCODER PINS ===== */
#define ENC_L_A 34
#define ENC_L_B 35
#define ENC_R_A 32
#define ENC_R_B 33

Encoder encoderL(ENC_L_A, ENC_L_B, true);
Encoder encoderR(ENC_R_A, ENC_R_B, false);

MotorDriver motorL(LEFT_PWM, LEFT_IN1, LEFT_IN2, 0);
MotorDriver motorR(RIGHT_PWM, RIGHT_IN1, RIGHT_IN2, 1);

PIDController pidL(3.6f, 0.0f);
PIDController pidR(3.5f, 0.0f);

MPU6050 imu;

DiffDriveController drive(
    encoderL, encoderR,
    motorL, motorR,
    pidL, pidR,
    imu,
    WHEEL_RADIUS,
    WHEEL_SEPARATION);

float targetWL = 0.0f;
float targetWR = 0.0f;

unsigned long lastTime = 0;
constexpr unsigned long CONTROL_MS = 50;



void setup()
{
 
    Serial.begin(115200);
    Wire.begin();

    imu.begin();
    motorL.begin();
    motorR.begin();
    encoderL.begin();
    encoderR.begin();

    lastTime = millis();
}

void loop()
{
    if (Serial.available() && Serial.read() == 'V')
    {
        targetWL = Serial.parseFloat();
        targetWR = Serial.parseFloat();
    }

    unsigned long now = millis();
    if (now - lastTime >= CONTROL_MS)
    {
        float dt = (now - lastTime) / 1000.0f;
        lastTime = now;
        drive.update(targetWL, targetWR, dt);
        // Serial.print("E ");
        // Serial.print(encoderL.getTicks());
        // Serial.print(" ");
        // Serial.println(encoderR.getTicks());            
    }
}
