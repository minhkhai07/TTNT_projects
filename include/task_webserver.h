#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#define RELAY_PIN 48 // test với led trên YOLO UNO

extern AsyncWebServer server;
extern AsyncWebSocket ws;

void connnectWSV();
void Webserver_sendata(String data);