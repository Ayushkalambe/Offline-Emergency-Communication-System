#include <Arduino.h>
#include "config.h"
#include "buzzer_manager.h"

void playSOSSound()
{
    // Emergency success tone

    tone(BUZZER_PIN, 1000, 120);
    delay(150);

    tone(BUZZER_PIN, 1500, 120);
    delay(150);

    tone(BUZZER_PIN, 2000, 150);
    delay(180);

    tone(BUZZER_PIN, 2500, 250);
    delay(280);

    noTone(BUZZER_PIN);
}
