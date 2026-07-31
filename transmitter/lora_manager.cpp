#include <SPI.h>
#include <LoRa.h>

#include "config.h"
#include "lora_manager.h"

void initLoRa()
{
    LoRa.setPins(
        LORA_SS,
        LORA_RST,
        LORA_DIO0
    );

    if (!LoRa.begin(LORA_FREQ))
    {
        Serial.println("LoRa Initialization Failed");

        while (true);
    }

    Serial.println("LoRa Initialized");
}

bool sendPacket(SOSPacket packet)
{
    LoRa.beginPacket();

    LoRa.write((uint8_t*)&packet, sizeof(SOSPacket));

    LoRa.endPacket();

    Serial.println("SOS Packet Sent");

    return true;
}
