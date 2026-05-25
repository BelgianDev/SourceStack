//
// Created by raftdev on 25/05/26.
//

#include "WiFiManager.h"

#include <WiFi.h>

#include "SystemCore.h"

#define MAX_CONNECTION_ATTEMPTS 10

// Injected at build time
#define WIFI_SSID WIFI_SSID_BUILD
#define WIFI_PASSWORD WIFI_PASSWORD_BUILD

WiFiClient netClient;

bool connect() {
    if (WiFiManager::connected())
        return true;

    SystemCore::serviceLog("Connecting to WiFi " + String(WIFI_SSID));

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempt = 0;
    while (WiFi.status() != WL_CONNECTED && attempt < MAX_CONNECTION_ATTEMPTS) {
        delay(500);
        attempt++;
        M5.Lcd.print(".");
    }

    bool connected = WiFiManager::connected();
    SystemCore::serviceLogStatus(connected);

    if (!connected)
        M5.Lcd.printf("Failed to connect to WiFi: %d\n", WiFi.status());

    return connected;
}

bool WiFiManager::connected() {
    return WiFi.status() == WL_CONNECTED;
}

bool WiFiManager::init() {
    if (WiFiManager::connected())
        return true;

    return connect();
}

bool WiFiManager::update() {
    if (WiFiManager::connected())
        return true;

    SystemCore::warnLog("Disconnected from the WiFi network, attempting reconnect.");
    bool connected = connect();

    if (!connected)
        SystemCore::warnLog("Failed to re-establish connection with the WiFi network.");

    return connected;
}

WiFiClient WiFiManager::client() {
    return netClient;
}
