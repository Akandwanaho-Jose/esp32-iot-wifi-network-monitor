#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#include "WiFiScanner.h"
#include "secrets.h"


// Encode special characters for HTTP transmission
String urlEncode(const String &text) {

    String encoded = "";

    for (unsigned int i = 0; i < text.length(); i++) {

        unsigned char c = text[i];

        if ((c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_' ||
            c == '.' || c == '~') {

            encoded += (char)c;

        } else {

            char buffer[4];

            snprintf(buffer, sizeof(buffer), "%%%02X",
                     (unsigned int)c);

            encoded += buffer;
        }
    }

    return encoded;
}


// Prepare status message containing Wi-Fi names
String createStatus(const NetworkStats &stats) {

    String status = "Connected: " + WiFi.SSID();

    status += "\nStrongest: " + stats.strongestNetwork;

    status += "\nTop detected APs:\n";

    for (int i = 0; i < stats.topCount; i++) {

        String line = String(i + 1) + ". ";

        line += stats.topSSID[i];
        line += " (";
        line += String(stats.topRSSI[i]);
        line += " dBm)\n";

        // Respect ThingSpeak's status limit
        if (status.length() + line.length() > 255) {
            break;
        }

        status += line;
    }

    return status;
}


// Upload network statistics to ThingSpeak
bool uploadToThingSpeak(const NetworkStats &stats) {

    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("Wi-Fi not connected.");

        return false;
    }

    WiFiClientSecure client;

    // Temporary configuration for prototype testing
    client.setInsecure();

    HTTPClient http;

    if (!http.begin(client,
                    "https://api.thingspeak.com/update")) {

        Serial.println("HTTP initialization failed.");

        return false;
    }

    http.setTimeout(10000);

    http.addHeader(
        "Content-Type",
        "application/x-www-form-urlencoded"
    );

    http.addHeader(
        "THINGSPEAKAPIKEY",
        THINGSPEAK_API_KEY
    );


    // Prepare numerical data for the eight charts
    String data = "field1=" + String(stats.totalNetworks);

    data += "&field2=" + String(stats.strongestRSSI);

    data += "&field3=" + String(stats.weakestRSSI);

    data += "&field4=" + String(stats.averageRSSI, 2);

    data += "&field5=" + String(stats.protectedNetworks);

    data += "&field6=" + String(stats.openNetworks);

    data += "&field7=" + String(stats.mostOccupiedChannel);

    data += "&field8=" + String(WiFi.RSSI());


    // Include Wi-Fi names in the status update
    String status = createStatus(stats);

    data += "&status=" + urlEncode(status);


    // Send data
    Serial.println("\nUploading data to ThingSpeak...");

    int responseCode = http.POST(data);

    String response = http.getString();

    bool success = responseCode == 200 &&
                   response.toInt() > 0;


    // Display upload results
    if (success) {

        Serial.println("ThingSpeak upload successful!");

        Serial.println("Entry ID: " + response);

        Serial.println("\nUploaded Network Status:");

        Serial.println(status);

    } else {

        Serial.printf("Upload failed. HTTP code: %d\n",
                      responseCode);

        Serial.println("Response: " + response);
    }

    http.end();

    return success;
}