#include "task_webserver.h"
#include <LittleFS.h>
#include <DNSServer.h>
#include <vector>

struct DoorEvent {
  String id;
  String email;
  String time;
  String date;
};

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
DNSServer dnsServer;
const byte DNS_PORT = 53;
std::vector<DoorEvent> history;

void addDoorEvent(String id, String email) {
  time_t now = time(nullptr);
  struct tm *t = localtime(&now);
  char bufTime[16], bufDate[16];
  sprintf(bufTime, "%02d:%02d", t->tm_hour, t->tm_min);
  sprintf(bufDate, "%02d/%02d/%04d", t->tm_mday, t->tm_mon+1, t->tm_year+1900);

  DoorEvent e { id, email, String(bufTime), String(bufDate) };
  history.push_back(e);

  if (history.size() > 200) history.erase(history.begin());

  String json = "{\"type\":\"open\",\"id\":\"" + id + "\",\"email\":\"" + email + "\",\"time\":\"" + String(bufTime) + "\"}";
  if (ws.count()) ws.textAll(json);
}

void Webserver_sendata(String data) {
  if (ws.count()) ws.textAll(data);
}

void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type,
               void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WS client connected #%u\n", client->id());
    for (auto &e : history) {
      String json = "{\"type\":\"open\",\"id\":\"" + e.id + "\",\"email\":\"" + e.email + "\",\"time\":\"" + e.time + "\"}";
      client->text(json);
    }
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("WS client disconnected #%u\n", client->id());
  }
}

void connnectWSV() {
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
  server.on("/open", HTTP_POST, [](AsyncWebServerRequest *req) {
    String email = req->arg("email");
    String id    = req->arg("id");

    digitalWrite(RELAY_PIN, HIGH);
    delay(3000);
    digitalWrite(RELAY_PIN, LOW);
    
    addDoorEvent(id, email);
    req->send(200, "text/html",
      "<h1 style='color:green;text-align:center;padding:100px;font-size:3em;'>"
      "CỬA ĐÃ MỞ!<br><br>Chào " + email + "</h1>"
      "<a href='/' style='color:#006633;font-size:2em;'>Quay lại</a>");
  });

  server.begin();
}