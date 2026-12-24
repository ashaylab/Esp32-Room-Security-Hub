#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define green 19
#define red 5
#define buzzer 4
#define panicbtn 2
#define door 15

volatile int panic = 0;      // 0 = off , 1 = panic mode
volatile int last_time = 0;

volatile int door_alert = 0;     // 0 = off, 1 = constant red ON
volatile int last_door = 0;


//PANIC INTURRUPT SETUP 

void IRAM_ATTR panic_btn(void *arg)
{
    int now = xTaskGetTickCountFromISR();
    if (now - last_time > pdMS_TO_TICKS(200)) {
        panic = !panic;         // changes panic from 0 to 1 
        last_time = now;
    }
}

//DOOR INTURRUPT SETUP

void IRAM_ATTR door_btn(void *arg)
{
    int now = xTaskGetTickCountFromISR();
    if (now - last_door > pdMS_TO_TICKS(200)) {
        door_alert = !door_alert; // Flip 0 -> 1 or 1 -> 0
        last_door = now;
    }
}


void beep(int duration_ms) {
  for (int i = 0; i < duration_ms; i++) {
    gpio_set_level(buzzer, 1);
    esp_rom_delay_us(500); // 1 kHz tone
    gpio_set_level(buzzer, 0);
    esp_rom_delay_us(500);
  }
}

void app_main() {

    gpio_set_direction(green, GPIO_MODE_OUTPUT); //normal light
    gpio_set_direction(red, GPIO_MODE_OUTPUT); //alert or panic light
    gpio_set_direction(buzzer, GPIO_MODE_OUTPUT); //panic buzzer

    gpio_set_direction(door, GPIO_MODE_INPUT); //door checking button
    gpio_set_pull_mode(door, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(door, GPIO_INTR_NEGEDGE);

    gpio_set_direction(panicbtn, GPIO_MODE_INPUT); //panic button setup
    gpio_set_pull_mode(panicbtn, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(panicbtn, GPIO_INTR_NEGEDGE);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(panicbtn, panic_btn, NULL);
    gpio_isr_handler_add(door, door_btn, NULL);

  gpio_set_level(green, 1);

  while(1){
    if(panic==1){
      gpio_set_level(green, 0);
      gpio_set_level(red, 1);
      beep(150);
      vTaskDelay(pdMS_TO_TICKS(150));

      gpio_set_level(red, 0);
      beep(150);
      vTaskDelay(pdMS_TO_TICKS(150));
    }
    else if(door_alert == 1){
      gpio_set_level(green, 0);
      gpio_set_level(red, 1);
      gpio_set_level(buzzer, 0);
      vTaskDelay(pdMS_TO_TICKS(150));
    }
    else {
        gpio_set_level(green, 1);
        gpio_set_level(red, 0);
        gpio_set_level(buzzer, 0);
        vTaskDelay(pdMS_TO_TICKS(50));

      
    }
}
}