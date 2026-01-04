#include "Encoder.h"

Encoder::Encoder(uint8_t pinA, uint8_t pinB,bool invert)
    : aPin(pinA), bPin(pinB), inverted(invert) {}

void Encoder::begin()
{
    pinMode(aPin, INPUT_PULLUP);
    pinMode(bPin, INPUT_PULLUP);

    attachInterruptArg(
        digitalPinToInterrupt(aPin),
        Encoder::isrThunk,
        this,
        CHANGE);
}

void IRAM_ATTR Encoder::isrThunk(void *arg)
{
    static_cast<Encoder *>(arg)->handleISR();
}

void IRAM_ATTR Encoder::handleISR()
{
    if(inverted)
    {
        if (digitalRead(aPin) == digitalRead(bPin))
            ticks--;
        else
            ticks++;
        return;
    }
    else{
        if (digitalRead(aPin) == digitalRead(bPin))
            ticks++;
        else
            ticks--;
        return;
    }
}
