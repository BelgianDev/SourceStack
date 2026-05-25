//
// Created by raftdev on 24/05/26.
//

#include "SystemCore.h"

#include "M5Unified.h"

#define SUCCESS_COLOR GREEN
#define ERROR_COLOR RED

[[noreturn]] void SystemCore::halt() {
    Serial.println("--- SYSTEM HALT ---");

    M5.Lcd.setTextColor(RED);
    M5.Lcd.println("\n\nSystem halted");

    while (true) {}
}

void SystemCore::serviceLog(String message) {
    Serial.print(message + "...");

    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.print(message + "...");
}

void SystemCore::serviceLogStatus(bool success) {
    Serial.println(success ? " DONE" : " FAILED");

    M5.Lcd.setTextColor(success ? SUCCESS_COLOR : ERROR_COLOR);
    M5.Lcd.println(success ? " DONE" : " FAILED");
    M5.Lcd.setTextColor(WHITE);
}

void SystemCore::warnLog(String message) {
    Serial.println("WARN: " + message);

    M5.Lcd.setTextColor(YELLOW);
    M5.Lcd.println("WARN: " + message);
    M5.Lcd.setTextColor(WHITE);
}
