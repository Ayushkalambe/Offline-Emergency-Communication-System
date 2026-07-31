#include "config.h"
#include "gps_manager.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "lora_manager.h"
#include "buzzer_manager.h"

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("==================================");
    Serial.println("Emergency Communication System");
    Serial.println("Starting...");
    Serial.println("==================================");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(BUZZER_PIN, LOW);

    initGPS();
    initWiFi();
    initWebServer();
    initLoRa();

    Serial.println();
    Serial.println("==================================");
    Serial.println("System Ready");
    Serial.println("==================================");
}

void loop()
{
    // Handle Web Server
    handleWebServer();

    // Update GPS
    updateGPS();

    // Print GPS every 2 seconds
    static unsigned long lastPrint = 0;

    if (millis() - lastPrint >= 2000)
    {
        lastPrint = millis();

        if (isGPSFixed())
        {
            Serial.println();

            Serial.print("Latitude : ");
            Serial.println(getLatitude(), 6);

            Serial.print("Longitude : ");
            Serial.println(getLongitude(), 6);

            Serial.print("Satellites : ");
            Serial.println(getSatellites());

            Serial.println("----------------------------");
        }
        else
        {
            Serial.println("Waiting for GPS Fix...");
        }
    }

    // SOS Button
   static bool lastButtonState = HIGH;

bool currentButtonState = digitalRead(BUTTON_PIN);

if (lastButtonState == HIGH && currentButtonState == LOW)
{
    createPacket(
        DEFAULT_NAME,
        DEFAULT_TYPE,
        DEFAULT_PEOPLE,
        DEFAULT_MESSAGE
    );

    SOSPacket packet = getPacket();

    if(sendPacket(packet))
    {
        playSOSSound();
        Serial.println("Default SOS Sent");
    }
}

lastButtonState = currentButtonState;
}
