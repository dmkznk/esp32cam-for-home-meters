#include <Arduino.h>
#include "config.h"
#include "wifi_utils.h"
#include "camera_utils.h"
#include "led_flash.h"
#include "power_utils.h"
#include "timelapse.h"

// Disable brownout for some ESP32-CAM boards
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "esp_sleep.h"

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Serial.begin(115200);
  delay(1200);
  Serial.println("\nWakeup!");

  initFlashPwm();

  if (!initCamera()) {
    Serial.println("Camera init failed, sleeping anyway.");
    goToSleep(SLEEP_SECONDS);
  }

  if (!connectWiFi()) {
    Serial.println("WiFi connect failed, sleeping anyway.");
    goToSleep(SLEEP_SECONDS);
  }

  runTimelapseCycle();

  goToSleep(SLEEP_SECONDS);
}

void loop() {
  // not used
}