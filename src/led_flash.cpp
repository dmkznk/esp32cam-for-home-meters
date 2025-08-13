#include "led_flash.h"
#include "config.h"
#include <Arduino.h>

void initFlashPwm() {
  ledcSetup(LEDC_CHANNEL, LEDC_FREQ, LEDC_RES);
  ledcAttachPin(FLASH_LED_PIN, LEDC_CHANNEL);
}

void flashOn(uint8_t duty) { 
    ledcWrite(LEDC_CHANNEL, duty);
 }

void flashOff() { 
    ledcWrite(LEDC_CHANNEL, 0);
 }
