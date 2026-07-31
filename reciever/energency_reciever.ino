#include "config.h"
#include "lora_manager.h"
#include "buzzer_manager.h"

void setup()
{
    Serial.begin(115200);

    delay(1000);

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println();
    Serial.println("===============================");
    Serial.println("Emergency Receiver");
    Serial.println("===============================");

    initLoRa();

    Serial.println("Receiver Ready");
}

void loop()
{
    receivePacket();
}
