#pragma once

#include <Arduino.h>

// Network statistics
struct NetworkStats {
    int totalNetworks;
    int strongestRSSI;
    int weakestRSSI;
    float averageRSSI;
    int protectedNetworks;
    int openNetworks;
    int mostOccupiedChannel;

    String strongestNetwork;

    //  variables for the top five networks
    String topSSID[5];
    int topRSSI[5];
    int topCount;
};

// Function declarations
void initializeScanner();

bool scanNetworks(NetworkStats &stats);

void displayStatistics(const NetworkStats &stats);