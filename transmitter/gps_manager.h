#ifndef GPS_MANAGER_H
#define GPS_MANAGER_H

void initGPS();
void updateGPS();

double getLatitude();
double getLongitude();

int getSatellites();

bool isGPSFixed();

#endif
