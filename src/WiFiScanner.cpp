#include <Arduino.h>
#include <WiFi.h>
#include "WiFiScanner.h"


// Classify signal strength
String getSignalQuality(int rssi) {

    if (rssi >= -50)
        return "Excellent";
    else if (rssi >= -60)
        return "Very Good";
    else if (rssi >= -70)
        return "Good";
    else if (rssi >= -80)
        return "Weak";
    else
        return "Very Weak";
}


// Identify network authentication type
String getSecurityType(wifi_auth_mode_t type) {

    switch (type) {

        case WIFI_AUTH_OPEN:
            return "Open";

        case WIFI_AUTH_WEP:
            return "WEP";

        case WIFI_AUTH_WPA_PSK:
            return "WPA";

        case WIFI_AUTH_WPA2_PSK:
            return "WPA2";

        case WIFI_AUTH_WPA_WPA2_PSK:
            return "WPA/WPA2";

        case WIFI_AUTH_WPA2_ENTERPRISE:
            return "WPA2 Enterprise";

        case WIFI_AUTH_WPA3_PSK:
            return "WPA3";

        case WIFI_AUTH_WPA2_WPA3_PSK:
            return "WPA2/WPA3";

        default:
            return "Other";
    }
}


// Store the five strongest detected access points
void addTopNetwork(NetworkStats &stats, String ssid, int rssi) {

    int position = stats.topCount;

    // Find the correct ranking position
    for (int i = 0; i < stats.topCount; i++) {

        if (rssi > stats.topRSSI[i]) {
            position = i;
            break;
        }
    }

    // Ignore access points outside the top five
    if (position >= 5) {
        return;
    }

    if (stats.topCount < 5) {
        stats.topCount++;
    }

    // Shift weaker networks down
    for (int i = stats.topCount - 1; i > position; i--) {

        stats.topSSID[i] = stats.topSSID[i - 1];
        stats.topRSSI[i] = stats.topRSSI[i - 1];
    }

    // Insert the new network
    stats.topSSID[position] = ssid;
    stats.topRSSI[position] = rssi;
}


// Initialize Wi-Fi scanner
void initializeScanner() {

    WiFi.mode(WIFI_STA);
}


// Scan and analyse surrounding Wi-Fi networks
bool scanNetworks(NetworkStats &stats) {

    // Reset statistics before each scan
    stats = NetworkStats{};

    Serial.println("\nScanning Wi-Fi networks...");

    int networks = WiFi.scanNetworks();

    // Handle failed or empty scans
    if (networks <= 0) {

        Serial.println(networks == 0 ?
            "No networks detected." : "Scan failed.");

        WiFi.scanDelete();

        return false;
    }

    // Initialize statistical variables
    stats.strongestRSSI = WiFi.RSSI(0);
    stats.weakestRSSI = WiFi.RSSI(0);
    stats.strongestNetwork = WiFi.SSID(0);

    int totalRSSI = 0;

    int channelCount[15] = {0};

    Serial.printf("Access points detected: %d\n", networks);


    // Process each detected access point
    for (int i = 0; i < networks && i < 255; i++) {

        String ssid = WiFi.SSID(i);

        int rssi = WiFi.RSSI(i);

        int channel = WiFi.channel(i);

        wifi_auth_mode_t security = WiFi.encryptionType(i);

        // Handle access points without a visible SSID
        if (ssid.length() == 0) {
            ssid = "Hidden SSID";
        }

        stats.totalNetworks++;


        // Store the strongest access points
        addTopNetwork(stats, ssid, rssi);


        // Display individual network details
        Serial.printf("\nNetwork %d\n", i + 1);

        Serial.println("SSID: " + ssid);

        Serial.println("BSSID: " + WiFi.BSSIDstr(i));

        Serial.printf("RSSI: %d dBm\n", rssi);

        Serial.printf("Channel: %d\n", channel);

        Serial.println("Security: " + getSecurityType(security));

        Serial.println("Quality: " + getSignalQuality(rssi));

        Serial.println("--------------------------------");


        // Calculate total RSSI
        totalRSSI += rssi;


        // Identify the strongest network
        if (i == 0 || rssi > stats.strongestRSSI) {

            stats.strongestRSSI = rssi;

            stats.strongestNetwork = ssid;
        }


        // Identify the weakest network
        if (rssi < stats.weakestRSSI) {

            stats.weakestRSSI = rssi;
        }


        // Count open and protected access points
        if (security == WIFI_AUTH_OPEN) {

            stats.openNetworks++;

        } else {

            stats.protectedNetworks++;
        }


        // Count access points per channel
        if (channel >= 1 && channel <= 14) {

            channelCount[channel]++;
        }
    }


    // Calculate average signal strength
    stats.averageRSSI =
        (float)totalRSSI / stats.totalNetworks;


    // Identify the most occupied channel
    int highestCount = 0;

    for (int ch = 1; ch <= 14; ch++) {

        if (channelCount[ch] > highestCount) {

            highestCount = channelCount[ch];

            stats.mostOccupiedChannel = ch;
        }
    }


    // Release scan results from memory
    WiFi.scanDelete();

    return true;
}


// Display statistical summary
void displayStatistics(const NetworkStats &stats) {

    Serial.println("\n================================");
    Serial.println("       NETWORK ANALYSIS");
    Serial.println("================================");

    Serial.printf("Total access points: %d\n",
                  stats.totalNetworks);

    Serial.println("Strongest network: " +
                   stats.strongestNetwork);

    Serial.printf("Strongest RSSI: %d dBm\n",
                  stats.strongestRSSI);

    Serial.printf("Weakest RSSI: %d dBm\n",
                  stats.weakestRSSI);

    Serial.printf("Average RSSI: %.2f dBm\n",
                  stats.averageRSSI);

    Serial.printf("Protected networks: %d\n",
                  stats.protectedNetworks);

    Serial.printf("Open networks: %d\n",
                  stats.openNetworks);

    Serial.printf("Most occupied channel: %d\n",
                  stats.mostOccupiedChannel);

    Serial.println("================================");


    // Display the five strongest access points
    Serial.println("\nTOP 5 ACCESS POINTS");
    Serial.println("--------------------------------");

    for (int i = 0; i < stats.topCount; i++) {

        Serial.printf("%d. %s (%d dBm) - %s\n",
                      i + 1,
                      stats.topSSID[i].c_str(),
                      stats.topRSSI[i],
                      getSignalQuality(stats.topRSSI[i]).c_str());
    }

    Serial.println("--------------------------------");
}