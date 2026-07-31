#include <TinyGPS++.h>

#include "gps_manager.h"

TinyGPSPlus gps;

HardwareSerial GPSSerial(2);

void initGPS()
{
    GPSSerial.begin(9600, SERIAL_8N1, 16, 17);

    Serial.println("GPS Initialized");
}

void updateGPS()
{
    while (GPSSerial.available())
    {
        gps.encode(GPSSerial.read());
    }
}

double getLatitude()
{
    return gps.location.lat();
}

double getLongitude()
{
    return gps.location.lng();
}

int getSatellites()
{
    return gps.satellites.value();
}

bool isGPSFixed()
{
    return gps.location.isValid();
}
