#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

void app_main() {
  
  // TIMER FORM :- 

  ledc_timer_config_t timer_form = {
    .speed_mode      = LEDC_LOW_SPEED_MODE,
    .duty_resolution = LEDC_TIMER_8_BIT,
    .timer_num       = LEDC_TIMER_0,
    .freq_hz         = 5000,
    .clk_cfg         = LEDC_AUTO_CLK,
};

// LED FORM :- 

ledc_channel_config_t channel_form = {
    .gpio_num   = 2,
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel    = LEDC_CHANNEL_0,
    .timer_sel  = LEDC_TIMER_0,
    .duty       = 0,
    .hpoint     = 0,
};

ledc_timer_config(&timer_form);       // Form 1 ESP32 ko de diya
ledc_channel_config(&channel_form);   // Form 2 ESP32 ko de diya
ledc_fade_func_install(0);            // Fade wala helper ON kar diya

while(1){
  for (int i = 0; i <= 255; i++) {
    ledc_set_duty_and_update(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, i, 0);
    printf("Value of i is %d\n",i);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    
}
for (int i = 255; i >= 0; i--) {
    ledc_set_duty_and_update(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, i, 0);
    printf("Value of i is %d\n",i);
    vTaskDelay(100 / portTICK_PERIOD_MS);

}
}
}
