#include <WiFi.h>
#include <WebServer.h>
#include "buzzer_manager.h"
#include "lora_manager.h"

#include "web_server.h"
#include "html_page.h"
#include "packet_manager.h"
String savedName = "";
String savedType = "";
String savedMessage = "";
int savedPeople = 0;

bool dataReady = false;

WebServer server(80);

void handleRoot()
{
    server.send(200, "text/html", MAIN_PAGE);
}

void handleSubmit()
{
    String name = server.arg("name");
    String type = server.arg("type");
    int people = server.arg("people").toInt();
    String message = server.arg("message");

    // Create SOS packet
    createPacket(name, type, people, message);

    // Get packet
    SOSPacket packet = getPacket();

    // Send through LoRa
    if(sendPacket(packet))
    {
        Serial.println("Custom SOS Sent Successfully");

        playSOSSound();

        server.send(200,
                    "text/html",
                    "<h2>SOS Sent Successfully!</h2>"
                    "<p>Your emergency message has been transmitted.</p>");
    }
    else
    {
        server.send(200,
                    "text/html",
                    "<h2>Failed to Send SOS!</h2>");
    }
}
void initWebServer()
{
    server.on("/", handleRoot);

    server.on("/submit", handleSubmit);

    server.begin();

    Serial.println("Web Server Started");
}

void handleWebServer()
{
    server.handleClient();
}
