#include <WiFi.h>
#include "config.h"
#include "wifi_manager.h"

void initWiFi()
{
    WiFi.mode(WIFI_AP);

    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);

    Serial.println();
    Serial.println("========== WiFi ==========");

    Serial.print("SSID : ");
    Serial.println(WIFI_SSID);

    Serial.print("Password : ");
    Serial.println(WIFI_PASSWORD);

    Serial.print("IP : ");
    Serial.println(WiFi.softAPIP());

    Serial.println("==========================");
}
