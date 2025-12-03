/*
  Example: UART transport — lights LED when boxes detected
  Notes:
  - Uses `Serial1` as the hardware serial port to talk to the AI camera.
  - You may need to set Serial1 RX/TX pins for your board: `Serial1.begin(baud, config, rxPin, txPin);`
*/

#include <Arduino.h>
#include "Seeed_Arduino_SSCMA.h"

SSCMA sscma;
const int LED_PIN = LED_BUILTIN;

// Adjust if your wiring uses different pins for UART
const unsigned long UART_BAUD = SSCMA_UART_BAUD;

void setup()
{
    Serial.begin(115200);
    delay(200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("UART example: starting...");

    // Start Serial1 at the required baud rate. If your board requires explicit
    // RX/TX pins, use the 4-argument Serial1.begin(...) variant before calling sscma.begin().
    Serial1.begin(UART_BAUD);
    delay(10);

    if (!sscma.begin(&Serial1))
    {
        Serial.println("sscma.begin(Serial1) failed — check wiring and model.");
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
