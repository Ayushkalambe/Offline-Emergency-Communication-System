#include "packet_manager.h"
#include "config.h"
#include "gps_manager.h"

SOSPacket packet;

uint16_t packetCounter = 1;

void createPacket(String name,
                  String type,
                  int people,
                  String message)
{
    Serial.println();
    Serial.println("Creating SOS Packet...");

    // Packet Type
    packet.packetType = SOS_PACKET;

    // Packet ID
    packet.packetID = packetCounter++;

    // Node ID
    strcpy(packet.nodeID, NODE_ID);

    // Name
    name.toCharArray(packet.name, sizeof(packet.name));

    // Emergency Type
    type.toCharArray(packet.emergencyType,
                     sizeof(packet.emergencyType));

    // Number of People
    packet.people = people;

    // Emergency Message
    message.toCharArray(packet.message,
                        sizeof(packet.message));

    // GPS Data
    if (isGPSFixed())
    {
        packet.latitude = getLatitude();
        packet.longitude = getLongitude();
        packet.satellites = getSatellites();
    }
    else
    {
        packet.latitude = 0.0;
        packet.longitude = 0.0;
        packet.satellites = 0;

        Serial.println("GPS NOT FIXED");
    }

    // Debug Output
    Serial.println();
    Serial.println("========== PACKET ==========");

    Serial.print("Packet Type : ");
    if (packet.packetType == SOS_PACKET)
        Serial.println("SOS");
    else
        Serial.println("ACK");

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

    Serial.println("============================");
}

SOSPacket getPacket()
{
    return packet;
}
