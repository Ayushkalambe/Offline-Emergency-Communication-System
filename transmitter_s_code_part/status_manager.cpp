#include "status_manager.h"
#include "config.h"
#include <Arduino.h>

#include "status_manager.h"
#include "config.h"
unsigned long previousMillis = 0;
bool ledState = true;

// Status States
enum StatusState
{
    STATUS_IDLE,
    STATUS_SENDING
};

StatusState currentState = STATUS_IDLE;

//====================================================
// Initialize
//====================================================

void initStatus()
{
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(BUZZER_PIN, LOW);

    // Boot Animation

    digitalWrite(RED_LED_PIN, HIGH);
    delay(150);

    digitalWrite(GREEN_LED_PIN, HIGH);
    delay(150);

    digitalWrite(RED_LED_PIN, LOW);
    delay(150);

    digitalWrite(GREEN_LED_PIN, LOW);
    delay(150);

    digitalWrite(BUZZER_PIN, HIGH);
    delay(120);
    digitalWrite(BUZZER_PIN, LOW);

    setIdleState();
}

//====================================================
// Idle
//====================================================

void setIdleState()
{
    currentState = STATUS_IDLE;

    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, HIGH);

    digitalWrite(BUZZER_PIN, LOW);

    ledState = true;
}

//====================================================
// Start Sending
//====================================================

void startSending()
{
    currentState = STATUS_SENDING;

    previousMillis = millis();

    ledState = true;
}

//====================================================
// Stop Sending
//====================================================

void stopSending()
{
    digitalWrite(BUZZER_PIN, LOW);

    setIdleState();
}

//====================================================
// Update Status
//====================================================

void updateStatus()
{
    unsigned long currentMillis = millis();

    switch(currentState)
    {

        //------------------------------------------------
        // Idle Heartbeat
        //------------------------------------------------

        case STATUS_IDLE:

            if(currentMillis - previousMillis >= 3000)
            {
                previousMillis = currentMillis;

                digitalWrite(GREEN_LED_PIN, LOW);
                digitalWrite(RED_LED_PIN, LOW);

                delay(100);

                digitalWrite(GREEN_LED_PIN, HIGH);
                digitalWrite(RED_LED_PIN, HIGH);
            }

            break;

        //------------------------------------------------
        // Sending Animation
        //------------------------------------------------

        case STATUS_SENDING:

            if(currentMillis - previousMillis >= 250)
            {
                previousMillis = currentMillis;

                ledState = !ledState;

                digitalWrite(GREEN_LED_PIN, ledState);
                digitalWrite(RED_LED_PIN, ledState);

                digitalWrite(BUZZER_PIN, ledState);
            }

            break;
    }
}

//====================================================
// Success Animation
//====================================================

void successAnimation()
{
    digitalWrite(BUZZER_PIN, LOW);

    for(int i=0;i<3;i++)
    {
        digitalWrite(GREEN_LED_PIN, HIGH);
        digitalWrite(RED_LED_PIN, LOW);

        digitalWrite(BUZZER_PIN, HIGH);

        delay(120);

        digitalWrite(GREEN_LED_PIN, LOW);
        digitalWrite(BUZZER_PIN, LOW);

        delay(120);
    }

    setIdleState();
}

//====================================================
// Failure Animation
//====================================================

void failureAnimation()
{
    digitalWrite(BUZZER_PIN, LOW);

    for(int i=0;i<3;i++)
    {
        digitalWrite(RED_LED_PIN, HIGH);
        digitalWrite(GREEN_LED_PIN, LOW);

        digitalWrite(BUZZER_PIN, HIGH);

        delay(350);

        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(BUZZER_PIN, LOW);

        delay(180);
    }

    setIdleState();
}
