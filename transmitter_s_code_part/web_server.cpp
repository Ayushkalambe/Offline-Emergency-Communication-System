#include <WiFi.h>
#include <WebServer.h>

#include "web_server.h"
#include "html_page.h"
#include "packet_manager.h"
#include "transmitter_manager.h"

WebServer server(80);

//====================================================
// Home Page
//====================================================

void handleRoot()
{
    server.send(200, "text/html", MAIN_PAGE);
}

//====================================================
// Handle SOS Form Submission
//====================================================

void handleSubmit()
{
    // Read Form Data
    String name = server.arg("name");
    String type = server.arg("type");
    int people = server.arg("people").toInt();
    String message = server.arg("message");

    Serial.println();
    Serial.println("==================================");
    Serial.println("New SOS Request Received");
    Serial.println("==================================");

    // Create SOS Packet
    createPacket(name, type, people, message);

    SOSPacket packet = getPacket();

    // Transmit Packet
    bool delivered = transmitSOS(packet);

    //------------------------------------------------
    // SUCCESS PAGE
    //------------------------------------------------

    if (delivered)
    {
        server.send(
            200,
            "text/html",
            "<!DOCTYPE html>"
            "<html>"
            "<head>"
            "<meta charset='UTF-8'>"
            "<meta name='viewport' content='width=device-width, initial-scale=1'>"
            "<title>SOS Delivered</title>"
            "<style>"
            "body{"
            "font-family:Arial;"
            "background:#f2f2f2;"
            "text-align:center;"
            "padding-top:60px;"
            "}"
            "h1{"
            "color:#28a745;"
            "font-size:32px;"
            "}"
            "p{"
            "font-size:20px;"
            "color:#333;"
            "}"
            "button{"
            "margin-top:30px;"
            "padding:14px 28px;"
            "font-size:18px;"
            "background:#2196F3;"
            "color:white;"
            "border:none;"
            "border-radius:8px;"
            "cursor:pointer;"
            "}"
            "</style>"
            "</head>"
            "<body>"
            "<h1>✓ SOS Delivered</h1>"
            "<p>Your emergency message has been successfully delivered.</p>"
            "<button onclick=\"location.href='/'\">Send Another SOS</button>"
            "</body>"
            "</html>"
        );
    }

    //------------------------------------------------
    // FAILURE PAGE
    //------------------------------------------------

    else
    {
        server.send(
            200,
            "text/html",
            "<!DOCTYPE html>"
            "<html>"
            "<head>"
            "<meta charset='UTF-8'>"
            "<meta name='viewport' content='width=device-width, initial-scale=1'>"
            "<title>SOS Failed</title>"
            "<style>"
            "body{"
            "font-family:Arial;"
            "background:#f2f2f2;"
            "text-align:center;"
            "padding-top:60px;"
            "}"
            "h1{"
            "color:#d32f2f;"
            "font-size:32px;"
            "}"
            "p{"
            "font-size:20px;"
            "color:#333;"
            "}"
            "button{"
            "margin-top:30px;"
            "padding:14px 28px;"
            "font-size:18px;"
            "background:#d32f2f;"
            "color:white;"
            "border:none;"
            "border-radius:8px;"
            "cursor:pointer;"
            "}"
            "</style>"
            "</head>"
            "<body>"
            "<h1>✗ Delivery Failed</h1>"
            "<p>No acknowledgement was received from the receiver.</p>"
            "<p>Please try again.</p>"
            "<button onclick=\"location.href='/'\">Retry</button>"
            "</body>"
            "</html>"
        );
    }
}

//====================================================
// Initialize Web Server
//====================================================

void initWebServer()
{
    server.on("/", HTTP_GET, handleRoot);

    server.on("/submit", HTTP_GET, handleSubmit);

    server.begin();

    Serial.println("Web Server Started");
}

//====================================================
// Handle Clients
//====================================================

void handleWebServer()
{
    server.handleClient();
}
