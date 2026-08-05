#include <Arduino.h>

#include "transmitter_manager.h"

#include "config.h"
#include "lora_manager.h"
#include "status_manager.h"

//====================================================
// Transmit SOS Packet
//====================================================

bool transmitSOS(SOSPacket &packet)
{
    bool delivered = false;

    //------------------------------------------------
    // Start Sending Animation
    //------------------------------------------------

    startSending();

    //------------------------------------------------
    // Retry Loop
    //------------------------------------------------

    for (uint8_t attempt = 1; attempt <= MAX_RETRIES; attempt++)
    {
        Serial.println();
        Serial.println("==================================");
        Serial.print("Transmission Attempt : ");
        Serial.print(attempt);
        Serial.print(" / ");
        Serial.println(MAX_RETRIES);
        Serial.println("==================================");

        //------------------------------------------------
        // Send Packet
        //------------------------------------------------

        if (!sendPacket(packet))
        {
            Serial.println("Packet Transmission Failed");
            continue;
        }

        Serial.println("Packet Sent");
        Serial.println("Waiting For ACK...");

        //------------------------------------------------
        // Wait For ACK
        //------------------------------------------------

        if (waitForACK(packet.packetID))
        {
            delivered = true;
            break;
        }

        Serial.println("ACK Not Received");

        if (attempt < MAX_RETRIES)
        {
            Serial.println("Retrying...");
        }

        delay(500);
    }

    //------------------------------------------------
    // Stop Sending Animation
    //------------------------------------------------

    stopSending();

    //------------------------------------------------
    // Result
    //------------------------------------------------

    if (delivered)
    {
        Serial.println();
        Serial.println("==================================");
        Serial.println("SOS Delivered Successfully");
        Serial.println("==================================");

        successAnimation();
    }
    else
    {
        Serial.println();
        Serial.println("==================================");
        Serial.println("SOS Delivery Failed");
        Serial.println("==================================");

        failureAnimation();
    }

    return delivered;
}
