#include <SPI.h>
#include <LoRa.h>

#include "config.h"
#include "packet_manager.h"
#include "lora_manager.h"
#include "buzzer_manager.h"

void initLoRa()
{
    LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

    Serial.println("Initializing LoRa...");

    if (!LoRa.begin(LORA_FREQ))
    {
        Serial.println("LoRa Initialization Failed");

        while (1);
    }

    Serial.println("LoRa Initialized Successfully");
}

void receivePacket()
{
    int packetSize = LoRa.parsePacket();

    if (packetSize == sizeof(SOSPacket))
    {
        SOSPacket packet;

        LoRa.readBytes((uint8_t*)&packet, sizeof(SOSPacket));

        Serial.println();
        Serial.println("========= NEW SOS =========");

        Serial.print("Packet ID : ");
        Serial.println(packet.packetID);

        Serial.print("Node ID : ");
        Serial.println(packet.nodeID);

        Serial.print("Name : ");
        Serial.println(packet.name);

        Serial.print("Emergency : ");
        Serial.println(packet.emergencyType);

        Serial.print("People : ");
        Serial.println(packet.people);

        Serial.print("Message : ");
        Serial.println(packet.message);

        Serial.print("Latitude : ");
        Serial.println(packet.latitude, 6);

        Serial.print("Longitude : ");
        Serial.println(packet.longitude, 6);

        Serial.print("Satellites : ");
        Serial.println(packet.satellites);

        Serial.print("RSSI : ");
        Serial.print(LoRa.packetRssi());
        Serial.println(" dBm");

        Serial.print("SNR : ");
        Serial.println(LoRa.packetSnr());

        Serial.println("===========================");

        // Flash LED
        digitalWrite(LED_PIN, HIGH);

        // Play alarm
        playEmergencyAlarm();

        digitalWrite(LED_PIN, LOW);
    }
}
