#include "coreiot.h"

// ----------- CONFIGURE THESE! -----------
const char* coreIOT_Server = "app.coreiot.io";  
const char* coreIOT_Token = "g14piik3js3eq55lkbf2";   // Device Access Token
const int   mqttPort = 1883;

const char* LOCAL_SERVER   = "192.168.1.25";   
const int   LOCAL_PORT     = 1883;
const char* LOCAL_USERNAME = nullptr;         
const char* LOCAL_PASSWORD = nullptr;
String device_name = "YOLO";
String local_topic = "home/" + device_name + "/dht11";
// ----------------------------------------
WiFiClient espClientCore;
WiFiClient espClientLocal;

PubSubClient clientCore(espClientCore);
PubSubClient clientLocal(espClientLocal);

void reconnectCore() {
  while (!clientCore.connected()) {
    Serial.print("[CoreIOT] Attempting MQTT connection...");

    String clientId = "ESP32-Core-";
    clientId += String(random(0xffff), HEX);

    if (clientCore.connect(clientId.c_str(), coreIOT_Token, NULL)) {
      Serial.println("connected");
      clientCore.subscribe("v1/devices/me/rpc/request/+");

    } else {
      Serial.print("failed, rc=");
      Serial.println(clientCore.state());
      delay(3000);
    }
  }
}

void reconnectLocal() {
  while (!clientLocal.connected()) {
    Serial.print("[LocalMQTT] Attempting connection...");

    String clientId = "ESP32-Local-";
    clientId += String(random(0xffff), HEX);

    if (clientLocal.connect(clientId.c_str(),
                            LOCAL_USERNAME,
                            LOCAL_PASSWORD)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.println(clientLocal.state());
      delay(3000);
    }
  }
}



void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.println("] ");

  // Allocate a temporary buffer for the message
  char message[length + 1];
  memcpy(message, payload, length);
  message[length] = '\0';
  Serial.print("Payload: ");
  Serial.println(message);

  // Parse JSON
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  const char* method = doc["method"];
  if (strcmp(method, "setStateLED") == 0) {
    // Check params type (could be boolean, int, or string according to your RPC)
    // Example: {"method": "setValueLED", "params": "ON"}
    const char* params = doc["params"];

    if (strcmp(params, "ON") == 0) {
      Serial.println("Device turned ON.");
      //TODO

    } else {   
      Serial.println("Device turned OFF.");
      //TODO

    }
  } else {
    Serial.print("Unknown method: ");
    Serial.println(method);
  }
}


void setup_coreiot() {

  while (1) {
    if (xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY)) {
      break;
    }
    delay(500);
  }

  Serial.println("WiFi Connected!");

  // CoreIOT
  clientCore.setServer(CORE_IOT_SERVER.c_str(), CORE_IOT_PORT.toInt());
  clientCore.setCallback(callback);

  // Local MQTT
  clientLocal.setServer(LOCAL_SERVER, LOCAL_PORT);
}

void publishBoth(const char* payload) {

  if (clientCore.connected()) {
    clientCore.publish("v1/devices/me/telemetry", payload);
  }

  if (clientLocal.connected()) {
    clientLocal.publish(local_topic.c_str(), payload);
  }
}

void coreiot_task(void *pvParameters) {

  setup_coreiot();

  while (1) {

    if (!clientCore.connected()) reconnectCore();
    if (!clientLocal.connected()) reconnectLocal();

    clientCore.loop();
    clientLocal.loop();

    String payload = "{\"temperature\":" + String(glob_temperature) +
                     ",\"humidity\":" + String(glob_humidity) + "}";

    publishBoth(payload.c_str());

    Serial.println("Published to CoreIOT + Local: " + payload);

    vTaskDelay(10000 / portTICK_PERIOD_MS);
  }
}
