/*
  Example: SPI transport — lights LED when boxes detected
  Update CS_PIN, SYNC_PIN and RST_PIN to match your wiring for the AI camera.
*/

#include <Arduino.h>
#include <SPI.h>
#include "Seeed_Arduino_SSCMA.h"

SSCMA sscma;
const int LED_PIN = LED_BUILTIN;

// Update these pins to match your wiring
const int CS_PIN = 5;   // example chip-select pin — change as needed
const int SYNC_PIN = 4; // optional: device sync pin (read LOW when no data)
const int RST_PIN = -1; // optional reset pin, -1 to leave unconnected

void setup()
{
    Serial.begin(115200);
    delay(200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("SPI example: starting...");

    // Prepare SPI pins
    SPI.begin();

    if (!sscma.begin(&SPI, CS_PIN, SYNC_PIN, RST_PIN))
    {
        Serial.println("sscma.begin(SPI) failed — check CS/SYNC wiring and model.");
        while (1)
            delay(1000);
    }

    Serial.print("Device: ");
    Serial.println(sscma.name(true));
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
