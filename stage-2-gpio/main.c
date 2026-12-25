#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/adc.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

#define red 5
#define panicbtn 12
#define buzzer 18

volatile int panic = 0;      // 0 = off , 1 = panic mode
volatile int last_time = 0;

//PANIC INTURRUPT SETUP 

void IRAM_ATTR panic_btn(void *arg)
{
    int now = xTaskGetTickCountFromISR();
    if (now - last_time > pdMS_TO_TICKS(200)) {
        panic = !panic;         // changes panic from 0 to 1 
        last_time = now;
    }
}

// BUZZER FUNCTION 

void beep(int duration_ms) {
  for (int i = 0; i < duration_ms; i++) {
    gpio_set_level(buzzer, 1);
    esp_rom_delay_us(500); // 1 kHz tone
    gpio_set_level(buzzer, 0);
    esp_rom_delay_us(500);
  }
}

void app_main() {

  gpio_set_direction(red, GPIO_MODE_OUTPUT); //alert or panic light
  gpio_set_direction(buzzer, GPIO_MODE_OUTPUT);

  gpio_set_direction(panicbtn, GPIO_MODE_INPUT); //panic button setup
  gpio_set_pull_mode(panicbtn, GPIO_PULLUP_ONLY);
  gpio_set_intr_type(panicbtn, GPIO_INTR_NEGEDGE);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(panicbtn, panic_btn, NULL);

  // TIMER FORM :- 

  ledc_timer_config_t timer_form = {
    .speed_mode      = LEDC_LOW_SPEED_MODE,
    .duty_resolution = LEDC_TIMER_12_BIT,
    .timer_num       = LEDC_TIMER_0,
    .freq_hz         = 5000,
    .clk_cfg         = LEDC_AUTO_CLK,
};

// LED FORM :- 

ledc_channel_config_t channel_form = {
    .gpio_num   = 4,
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel    = LEDC_CHANNEL_0,
    .timer_sel  = LEDC_TIMER_0,
    .duty       = 0,
    .hpoint     = 0,
};

ledc_timer_config(&timer_form);       // Form 1 ESP32 ko de diya
ledc_channel_config(&channel_form);   // Form 2 ESP32 ko de diya
ledc_fade_func_install(0);            // Fade wala helper ON kar diya

  
  adc1_config_channel_atten(ADC1_CHANNEL_0,ADC_ATTEN_DB_11);
  adc1_config_width(ADC_WIDTH_BIT_12);

  
  while(1){
      int adc_value = adc1_get_raw(ADC1_CHANNEL_0);
      printf("ADC VALUE  IS %d\n",adc_value);
      ledc_set_duty_and_update(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0,adc_value, 0);

        if(panic==1){
          gpio_set_level(red, 1);
          ledc_set_duty_and_update(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0,0, 0);
          beep(150);
          vTaskDelay(pdMS_TO_TICKS(150));
        }
        else {
          gpio_set_level(red, 0);
          gpio_set_level(buzzer, 0);
          vTaskDelay(pdMS_TO_TICKS(50)); // Let FreeRTOS breathe
          }  
    }
  }
  
