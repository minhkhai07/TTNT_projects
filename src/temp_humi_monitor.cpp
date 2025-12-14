#include "temp_humi_monitor.h"
#include "task_webserver.h"
#define DHTPIN 6
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void temp_humi_monitor(void *pvParameters){
    dht.begin();
    while (1) {
        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("[DHT] Lỗi đọc cảm biến!");
        } else {
            Serial.printf("[DHT] Temp: %.2f°C, Hum: %.2f%%\n", temperature, humidity);
            glob_temperature = temperature;
            glob_humidity = humidity;
        }
        vTaskDelay(3000 / portTICK_PERIOD_MS);
    }
}
