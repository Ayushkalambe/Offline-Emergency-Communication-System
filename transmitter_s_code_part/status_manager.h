#ifndef STATUS_MANAGER_H
#define STATUS_MANAGER_H

#include <Arduino.h>

void initStatus();
void updateStatus();

void setIdleState();

void startSending();
void stopSending();

void successAnimation();
void failureAnimation();

#endif
