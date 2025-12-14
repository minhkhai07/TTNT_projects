#include <Arduino.h>
#include <WiFi.h>
#include <LittleFS.h>
#include "task_webserver.h"

#define RELAY_PIN 48 // test với led trên YOLO UNO

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  if (!LittleFS.begin()) {
    Serial.println("LittleFS failed!");
    return;
  }
  WiFi.mode(WIFI_AP);
  WiFi.softAP(String(SSID_AP), String(PASS_AP));
  connnectWSV();
}

void loop() {}