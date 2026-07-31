#ifndef CONFIG_H
#define CONFIG_H

//========================
// Node Information
//========================
#define NODE_ID "TX001"

//========================
// WiFi
//========================
#define WIFI_SSID "Emergency_Node"
#define WIFI_PASSWORD "12345678"

//========================
// Pins
//========================
#define BUTTON_PIN 4
#define BUZZER_PIN 13
//========================
// LoRa Pins
//========================

#define LORA_SS     5
#define LORA_RST    14
#define LORA_DIO0   26

#define LORA_FREQ   433E6
#define DEFAULT_NAME       "UNKNOWN"
#define DEFAULT_TYPE       "GENERAL"
#define DEFAULT_PEOPLE     1
#define DEFAULT_MESSAGE    "Emergency! Immediate rescue required."
#endif
