#include "led_blinky.h"

void led_blinky(void *pvParameters){
  pinMode(LED_GPIO, OUTPUT);
  
  while(1) {                     
      xSemaphoreTake(ledSemaphore, portMAX_DELAY);             
      digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
      vTaskDelay(500);
      digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
      xSemaphoreGive(ledSemaphore);
      vTaskDelay(10);
    }
}