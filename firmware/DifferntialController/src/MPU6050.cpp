#include "MPU6050.h"

void MPU6050::begin()
{
    Wire.begin();
    Wire.beginTransmission(ADDR);
    Wire.write(0x6B);
    Wire.write(0x00); 
    Wire.endTransmission();

    Wire.begin();
    Wire.beginTransmission(ADDR);
    Wire.write(0x1B);
    Wire.write(0x00);
    Wire.endTransmission();
}

void MPU6050::update(float)
{
    Wire.beginTransmission(ADDR);
    Wire.write(0x47);
    Wire.endTransmission(false);
    Wire.requestFrom(ADDR, (uint8_t)2);

    int16_t rawZ = (Wire.read() << 8) | Wire.read();
    gyroZ = (rawZ / 131.0f) * DEG_TO_RAD;

}