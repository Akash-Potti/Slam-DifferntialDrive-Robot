#pragma once
#include <Arduino.h>

class Encoder
{
public:
    Encoder(uint8_t pinA, uint8_t pinB,bool inverted = false);
    void begin();
    inline long getTicks() const { return ticks; }
    inline void reset() { ticks = 0; }

    void IRAM_ATTR handleISR();

private:
    volatile long ticks = 0;
    uint8_t aPin, bPin;
    bool inverted;
    static void IRAM_ATTR isrThunk(void *arg);
};
