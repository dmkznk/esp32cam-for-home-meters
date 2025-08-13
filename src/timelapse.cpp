#include "timelapse.h"
#include <Arduino.h>
#include "camera_utils.h"
#include "led_flash.h"
#include "ocr_client.h"
#include "telegram_client.h"

static bool is181Sent = false;
static bool is182Sent = false;

void runTimelapseCycle() {
  while (!is181Sent || !is182Sent) {
    flashOn(75);                   // ~30%
    camera_fb_t* fb = captureFrame();
    flashOff();

    if (!fb) {
      Serial.println("Camera capture failed.");
      delay(5000);
      continue;
    }

    String parsedText = checkTextInImage(fb);
    Serial.println("OCR parsed:\n" + parsedText);

    if (parsedText.length()) {
      if (parsedText.indexOf("1.8. 1") != -1 && !is181Sent) {
        if (sendPhotoToTelegram(fb, parsedText)) {
          is181Sent = true;
          Serial.println("1.8. 1 image sent!");
        }
      } else if (parsedText.indexOf("1.8.2") != -1 && !is182Sent) {
        if (sendPhotoToTelegram(fb, parsedText)) {
          is182Sent = true;
          Serial.println("1.8.2 image sent!");
        }
      }
    }

    // (Optional) always send OCR for debugging
    sendPhotoToTelegram(fb, "No match. OCR: " + parsedText);

    esp_camera_fb_return(fb);
    delay(5000);
  }
}
