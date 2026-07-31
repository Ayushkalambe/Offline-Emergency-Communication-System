#ifndef PACKET_MANAGER_H
#define PACKET_MANAGER_H

#include <Arduino.h>

struct SOSPacket
{
    uint16_t packetID;

    char nodeID[10];

    char name[30];

    char emergencyType[20];

    uint8_t people;

    char message[100];

    float latitude;

    float longitude;

    uint8_t satellites;
};

SOSPacket getPacket();

void createPacket(String name,
                  String type,
                  int people,
                  String message);

#endif
