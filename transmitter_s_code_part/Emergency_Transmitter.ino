#include "config.h"

#include "gps_manager.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "packet_manager.h"
#include "lora_manager.h"
#include "status_manager.h"
#include "transmitter_manager.h"

//====================================================
// Send SOS With Retry
//====================================================



//====================================================
// Setup
//====================================================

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

    initStatus();
    initGPS();
    initWiFi();
    initWebServer();
    initLoRa();

    Serial.println();
    Serial.println("==================================");
    Serial.println("System Ready");
    Serial.println("==================================");
}

//====================================================
// Loop
//====================================================

void loop()
{
 
    digitalWrite(2, HIGH);
    delay(500);

    digitalWrite(2, LOW);
    delay(500);

    updateStatus();

    handleWebServer();

    updateGPS();

    //------------------------------------------------
    // GPS Debug
    //------------------------------------------------

    static unsigned long lastPrint = 0;

    if(millis() - lastPrint >= 2000)
    {
        lastPrint = millis();

        if(isGPSFixed())
        {
            Serial.println();

            Serial.print("Latitude : ");
            Serial.println(getLatitude(),6);

            Serial.print("Longitude : ");
            Serial.println(getLongitude(),6);

            Serial.print("Satellites : ");
            Serial.println(getSatellites());

            Serial.println("----------------------------");
        }
        else
        {
            Serial.println("Waiting for GPS Fix...");
        }
    }

    //------------------------------------------------
    // SOS Button
    //------------------------------------------------

    static bool lastButtonState = HIGH;

    bool currentButtonState = digitalRead(BUTTON_PIN);

    if(lastButtonState == HIGH && currentButtonState == LOW)
    {
        Serial.println();
        Serial.println("Physical SOS Button Pressed");

        createPacket(
            DEFAULT_NAME,
            DEFAULT_TYPE,
            DEFAULT_PEOPLE,
            DEFAULT_MESSAGE
        );

        SOSPacket packet = getPacket();

        transmitSOS(packet);
    }

    lastButtonState = currentButtonState;
}
