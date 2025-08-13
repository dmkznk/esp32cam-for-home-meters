#ifndef LED_FLASH_H
#define LED_FLASH_H
#include <Arduino.h>

void initFlashPwm();
void flashOn(uint8_t duty); // 0..255
void flashOff();

#endif
