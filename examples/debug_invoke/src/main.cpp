/*
  Debug sketch for SSCMA invoke() timeouts (CMD_ETIMEDOUT == 3)

  What it does:
  - Initializes I2C transport
  - Prints device ID/name and available() bytes
  - Registers a fetch callback that prints raw framed payloads as they arrive
  - Calls invoke() repeatedly and prints the return code

  Use this to determine whether responses are arriving but not parsed, or not arriving at all.
*/

#include <Arduino.h>
#include <Wire.h>
#include "Seeed_Arduino_SSCMA.h"

SSCMA sscma;

void print_payload(const char *resp, size_t len)
{
    Serial.print("[FETCH] payload (len=");
    Serial.print(len);
    Serial.print("): ");
    // payload already null-terminated by fetch()
    Serial.println(resp);
}

void setup()
{
    Serial.begin(115200);
    delay(200);
    Serial.println("Debug: Starting Wire + SSCMA");

    Wire.begin();
    bool ok = sscma.begin(&Wire);
    Serial.print("sscma.begin(&Wire) => ");
    Serial.println(ok ? "OK" : "FAIL");

    char *id = sscma.ID(true);
    char *name = sscma.name(true);
    Serial.print("ID: ");
    Serial.println(id ? id : "<null>");
    Serial.print("Name: ");
    Serial.println(name ? name : "<null>");

    // Print buffer sizes / availability
    Serial.print("available() => ");
    Serial.println(sscma.available());

    // Use fetch() to print raw responses when they arrive
    // We'll poll fetch() manually in loop; here we just inform user.
    Serial.println("Setup complete. Entering loop — watch for [FETCH] lines.");
}

void loop()
{
    // Poll for any incoming framed payloads and print them
    sscma.fetch([](const char *resp, size_t len) { print_payload(resp, len); });

    Serial.println("Calling invoke()...");
    int ret = sscma.invoke(1, false, false);
    Serial.print("invoke() returned: ");
    Serial.println(ret);

    if (ret == CMD_ETIMEDOUT)
    {
        Serial.println("Timeout — checking available() and attempting to read any buffered data.");
        int avail = sscma.available();
        Serial.print("available() => ");
        Serial.println(avail);
        // call fetch a few times to see if anything shows up
        for (int i = 0; i < 5; i++)
        {
            sscma.fetch([](const char *resp, size_t len) { print_payload(resp, len); });
            delay(200);
        }
    }

    delay(1000);
}
