void receivePacket()
{
    int packetSize = LoRa.parsePacket();

    if (packetSize == sizeof(SOSPacket))
    {
        SOSPacket packet;

        LoRa.readBytes((uint8_t*)&packet, sizeof(SOSPacket));

        // -------------------------------
        // Human Readable Output
        // -------------------------------

        Serial.println();
        Serial.println("========= NEW SOS =========");

        Serial.print("Packet ID : ");
        Serial.println(packet.packetID);

        Serial.print("Node ID : ");
        Serial.println(packet.nodeID);

        Serial.print("Name : ");
        Serial.println(packet.name);

        Serial.print("Emergency : ");
        Serial.println(packet.emergencyType);

        Serial.print("People : ");
        Serial.println(packet.people);

        Serial.print("Message : ");
        Serial.println(packet.message);

        Serial.print("Latitude : ");
        Serial.println(packet.latitude, 6);

        Serial.print("Longitude : ");
        Serial.println(packet.longitude, 6);

        Serial.print("Satellites : ");
        Serial.println(packet.satellites);

        Serial.print("RSSI : ");
        Serial.print(LoRa.packetRssi());
        Serial.println(" dBm");

        Serial.print("SNR : ");
        Serial.println(LoRa.packetSnr());

        Serial.println("===========================");

        // -------------------------------
        // JSON for Dashboard
        // -------------------------------

        Serial.print("JSON:");

        Serial.print("{");

        Serial.print("\"packetID\":");
        Serial.print(packet.packetID);

        Serial.print(",\"nodeID\":\"");
        Serial.print(packet.nodeID);

        Serial.print("\",\"name\":\"");
        Serial.print(packet.name);

        Serial.print("\",\"emergency\":\"");
        Serial.print(packet.emergencyType);

        Serial.print("\",\"people\":");
        Serial.print(packet.people);

        Serial.print(",\"message\":\"");
        Serial.print(packet.message);

        Serial.print("\",\"latitude\":");
        Serial.print(packet.latitude, 6);

        Serial.print(",\"longitude\":");
        Serial.print(packet.longitude, 6);

        Serial.print(",\"satellites\":");
        Serial.print(packet.satellites);

        Serial.print(",\"rssi\":");
        Serial.print(LoRa.packetRssi());

        Serial.print(",\"snr\":");
        Serial.print(LoRa.packetSnr());

        Serial.println("}");

        // -------------------------------
        // Alarm
        // -------------------------------

        digitalWrite(LED_PIN, HIGH);

        playEmergencyAlarm();

        digitalWrite(LED_PIN, LOW);
    }
}
