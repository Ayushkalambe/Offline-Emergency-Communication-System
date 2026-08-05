#include <TinyGPS++.h>

#include "gps_manager.h"

TinyGPSPlus gps;
HardwareSerial GPSSerial(2);

//====================================================
// Initialize GPS
//====================================================

void initGPS()
{
    GPSSerial.begin(9600, SERIAL_8N1, 16, 17);

    Serial.println("GPS Initialized");
}

//====================================================
// Read GPS Data
//====================================================

void updateGPS()
{
    while (GPSSerial.available())
    {
        gps.encode(GPSSerial.read());
    }
}

//====================================================
// Get Latitude
//====================================================

double getLatitude()
{
    return gps.location.lat();
}

//====================================================
// Get Longitude
//====================================================

double getLongitude()
{
    return gps.location.lng();
}

//====================================================
// Get Satellites
//====================================================

int getSatellites()
{
    return gps.satellites.value();
}

//====================================================
// GPS Fix Status
//====================================================

bool isGPSFixed()
{
    return gps.location.isValid() &&
           gps.location.isUpdated() &&
           gps.satellites.value() >= 4;
}
