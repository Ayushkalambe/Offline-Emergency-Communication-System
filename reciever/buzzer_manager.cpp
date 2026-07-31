#include <Arduino.h>
#include "config.h"
#include "buzzer_manager.h"

void playEmergencyAlarm()
{
    for (int i = 0; i < 3; i++)
    {
        tone(BUZZER_PIN, 1800);
        delay(300);

        noTone(BUZZER_PIN);
        delay(150);

        tone(BUZZER_PIN, 1200);
        delay(300);

        noTone(BUZZER_PIN);
        delay(150);
    }
}
