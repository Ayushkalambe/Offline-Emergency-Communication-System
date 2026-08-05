#include <SPI.h>
#include <LoRa.h>

#include "config.h"
#include "lora_manager.h"
#include "status_manager.h"

//====================================================
// Initialize LoRa
//====================================================

void initLoRa()
{
    LoRa.setPins(
        LORA_SS,
        LORA_RST,
        LORA_DIO0
    );

    Serial.println();
    Serial.println("Initializing LoRa...");

    if (!LoRa.begin(LORA_FREQ))
    {
        Serial.println("LoRa Initialization Failed");

        while (true);
    }

    LoRa.enableCrc();

    Serial.println("LoRa Initialized Successfully");
}

//====================================================
// Send Packet
//====================================================

bool sendPacket(SOSPacket &packet)
{
    LoRa.beginPacket();

    LoRa.write(
        (uint8_t*)&packet,
        sizeof(SOSPacket)
    );

    int result = LoRa.endPacket();

    if(result)
    {
        Serial.print("Packet Sent : ");
        Serial.println(packet.packetID);

        return true;
    }

    Serial.println("LoRa Transmission Failed");

    return false;
}

//====================================================
// Wait For ACK
//====================================================

bool waitForACK(uint16_t packetID)
{
    unsigned long startTime = millis();

    Serial.println("Waiting for ACK...");

    while (millis() - startTime < ACK_TIMEOUT)
    {
        // Keep LEDs & buzzer alive while waiting
        updateStatus();

        int packetSize = LoRa.parsePacket();

        if(packetSize == sizeof(SOSPacket))
        {
            SOSPacket incoming;

            LoRa.readBytes(
                (uint8_t*)&incoming,
                sizeof(SOSPacket)
            );

            if(incoming.packetType != ACK_PACKET)
                continue;

            if(incoming.packetID != packetID)
                continue;

            Serial.println();
            Serial.println("========== ACK RECEIVED ==========");

            Serial.print("Packet ID : ");
            Serial.println(incoming.packetID);

            Serial.print("From Node : ");
            Serial.println(incoming.nodeID);

            Serial.print("RSSI : ");
            Serial.print(LoRa.packetRssi());
            Serial.println(" dBm");

            Serial.print("SNR : ");
            Serial.println(LoRa.packetSnr());

            Serial.println("==================================");

            return true;
        }

        delay(5);
    }

    Serial.println();
    Serial.println("ACK Timeout");

    return false;
}

//====================================================
// Receive Packet
//====================================================

bool receivePacket(SOSPacket &packet)
{
    int packetSize = LoRa.parsePacket();

    if(packetSize != sizeof(SOSPacket))
        return false;

    LoRa.readBytes(
        (uint8_t*)&packet,
        sizeof(SOSPacket)
    );

    return true;
}
