#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include "packet_manager.h"

void initLoRa();

bool sendPacket(SOSPacket packet);

#endif
