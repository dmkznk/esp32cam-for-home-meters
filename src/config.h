#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include "esp_camera.h"
#include "secrets.h"  // <-- All private data comes from here

// Sleep interval
inline constexpr uint64_t SLEEP_SECONDS = 60ULL; // 1 minute
inline framesize_t FRAME_SIZE = FRAMESIZE_XGA;

// Timeouts (ms)
inline constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS    = 20000;
inline constexpr uint32_t TELEGRAM_SEND_TIMEOUT_MS   = 20000;

// Flash LED PWM
inline constexpr uint8_t  FLASH_LED_PIN = 4;
inline constexpr uint8_t  LEDC_CHANNEL  = 7;
inline constexpr uint32_t LEDC_FREQ     = 5000;
inline constexpr uint8_t  LEDC_RES      = 8;

#endif
