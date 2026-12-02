#include <Arduino.h>
#include <WiFi.h>

#include "WiFiScanner.h"
#include "secrets.h"

const int UPDATE_INTERVAL = 30000;

// ThingSpeak function declaration
bool uploadToThingSpeak(const NetworkStats &stats);

// Connect to Wi-Fi
bool connectWiFi() {

    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.print("Connecting to Wi-Fi");

    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startTime < 20000) {

        Serial.print(".");
        delay(500);
    }

    if (WiFi.status() == WL_CONNECTED) {

        Serial.println("\nWi-Fi connected!");

        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());

        return true;
    }

    Serial.println("\nConnection failed.");

    return false;
}

void setup() {
    Serial.begin(115200);

    initializeScanner();

    WiFi.setAutoReconnect(true);

    Serial.println("================================");
    Serial.println(" ESP32 IoT WiFi Network Analyzer");
    Serial.println("================================");

    connectWiFi();
}

void loop() {

    NetworkStats stats;

    // Collect and analyse network data
    if (scanNetworks(stats)) {

        displayStatistics(stats);

        // Upload if Wi-Fi is available
        if (connectWiFi()) {
            uploadToThingSpeak(stats);
        }
    }

    Serial.println("\nWaiting for next scan...");

    delay(UPDATE_INTERVAL);
}