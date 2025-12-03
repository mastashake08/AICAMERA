/*
  Example: I2C transport — lights LED when boxes detected
  Copy this file to `src/main.cpp` or build/upload following the examples README.
*/

#include <Arduino.h>
#include <Wire.h>
#include "Seeed_Arduino_SSCMA.h"

SSCMA sscma;
const int LED_PIN = LED_BUILTIN;

void setup()
{
    Serial.begin(115200);
    delay(200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("I2C example: starting...");
    Wire.begin();

    if (!sscma.begin(&Wire))
    {
        Serial.println("sscma.begin() failed — check wiring and model.");
        while (1)
            delay(1000);
    }
    else
    {
        Serial.print("Device: ");
        Serial.println(sscma.name(true));
    }
}

void loop()
{
    int ret = sscma.invoke(1, false, false);
    if (ret == CMD_OK)
    {
        auto &boxes = sscma.boxes();
        if (boxes.size() > 0)
        {
            digitalWrite(LED_PIN, HIGH);
            Serial.print("Boxes: ");
            Serial.println((unsigned)boxes.size());
        }
        else
        {
            digitalWrite(LED_PIN, LOW);
        }
    }
    else
    {
        digitalWrite(LED_PIN, LOW);
        Serial.print("invoke() err: ");
        Serial.println(ret);
    }
    delay(500);
}
