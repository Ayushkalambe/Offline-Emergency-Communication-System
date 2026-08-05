#ifndef PACKET_MANAGER_H
#define PACKET_MANAGER_H

#include <Arduino.h>
#include <stdint.h>

#define SOS_PACKET 0
#define ACK_PACKET 1

struct SOSPacket
{
    uint8_t packetType;

    uint16_t packetID;

    char nodeID[16];

    char name[32];

    char emergencyType[32];

    uint8_t people;

    char message[128];

    float latitude;

    float longitude;

    uint8_t satellites;
};

//==================================================
// Packet Functions
//==================================================

void createPacket(String name,
                  String type,
                  int people,
                  String message);

SOSPacket getPacket();

#endif
