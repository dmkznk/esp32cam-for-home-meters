#include "power_utils.h"
#include <Arduino.h>
#include "esp_sleep.h"

void goToSleep(uint64_t seconds) {
  uint64_t us = seconds * 1000000ULL;
  Serial.printf("Going to deep sleep for %llu seconds (~%.2f days)\n", seconds, (double)seconds / 86400.0);
  Serial.flush();
  esp_sleep_enable_timer_wakeup(us);
  esp_deep_sleep_start();
}
