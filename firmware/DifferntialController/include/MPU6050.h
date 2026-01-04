#pragma once
#include <Arduino.h>
#include <Wire.h>

class MPU6050
{
    public:
        void begin();
        void update(float dt);

        float getYawRate() const { return gyroZ; }

    private:
        static constexpr uint8_t ADDR=0x68;
        float gyroZ = 0.0f;
};