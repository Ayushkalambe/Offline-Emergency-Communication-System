#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include "packet_manager.h"

//==============================
// LoRa Functions
//==============================

void initLoRa();

// Basic Send
bool sendPacket(SOSPacket &packet);

// Wait for ACK
bool waitForACK(uint16_t packetID);

// Check for Incoming Packet (Future Mesh)
bool receivePacket(SOSPacket &packet);

#endif
