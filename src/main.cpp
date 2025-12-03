/*
  Example: XIAO Sense S3 + AI Camera
  Lights the built-in LED when the loaded model detects a face (boxes > 0).

  Notes:
  - Assumes a model that outputs bounding boxes (e.g., face detection) is already
    installed on the XIAO Sense S3 (see SeeedSense tutorial).
  - Uses I2C transport to talk to the AI camera (default address 0x62).
  - LED pin uses `LED_BUILTIN`. If the board definition doesn't provide that,
    replace `LED_BUILTIN` with the correct pin number.
*/

#include <Arduino.h>
#include <Wire.h>
#include "Seeed_Arduino_SSCMA.h"

SSCMA sscma;

const int LED_PIN = LED_BUILTIN;

void setup()
{
    Serial.begin(115200);
    delay(500);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("Starting Wire and SSCMA...");
    Wire.begin();

    if (!sscma.begin(&Wire))
    {
        Serial.println("SSCMA.begin() failed — check wiring and power.");
    }
    else
    {
        char *nm = sscma.name(true);
        if (nm)
        {
            Serial.print("Device name: ");
            Serial.println(nm);
        }
        else
        {
            Serial.println("Device name: (unknown)");
        }
    }
}

void loop()
{
    // Trigger one inference. This blocks until a response/event or timeout.
    int ret = sscma.invoke(1, false, false);

    if (ret == CMD_OK)
    {
        size_t count = sscma.boxes().size();
        if (count > 0)
        {
            digitalWrite(LED_PIN, HIGH);
            Serial.print("Detected boxes: ");
            Serial.println((unsigned)count);
        }
        else
        {
            digitalWrite(LED_PIN, LOW);
        }
    }
    else
    {
        // Not a fatal error — could be a timeout. Keep LED off and try again.
        digitalWrite(LED_PIN, LOW);
        Serial.print("invoke() returned: ");
        Serial.println(ret);
    }

    delay(500);
}
