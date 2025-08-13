#include "telegram_client.h"
#include <WiFiClientSecure.h>
#include <Arduino.h>
#include "config.h"

bool sendPhotoToTelegram(camera_fb_t* fb, const String& caption) {
  if (!fb || fb->len == 0) return false;

  const char* host = "api.telegram.org";
  String url = String("/bot") + BOT_TOKEN + "/sendPhoto";

  WiFiClientSecure client;
  client.setTimeout(TELEGRAM_SEND_TIMEOUT_MS / 1000);
  client.setInsecure();

  Serial.printf("Connecting to %s...\n", host);
  if (!client.connect(host, 443)) {
    Serial.println("Connection to Telegram failed");
    return false;
  }

  String boundary = "----ESP32CAMFormBoundary";
  String start_body =
      "--" + boundary + "\r\n"
      "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n" +
      String(CHAT_ID) + "\r\n" +
      "--" + boundary + "\r\n"
      "Content-Disposition: form-data; name=\"caption\"\r\n\r\n" +
      caption + "\r\n" +
      "--" + boundary + "\r\n"
      "Content-Disposition: form-data; name=\"photo\"; filename=\"image.jpg\"\r\n"
      "Content-Type: image/jpeg\r\n\r\n";

  String end_body = "\r\n--" + boundary + "--\r\n";
  uint32_t contentLength = start_body.length() + fb->len + end_body.length();

  client.printf("POST %s HTTP/1.1\r\n", url.c_str());
  client.printf("Host: %s\r\n", host);
  client.println("User-Agent: ESP32-CAM");
  client.printf("Content-Type: multipart/form-data; boundary=%s\r\n", boundary.c_str());
  client.printf("Content-Length: %u\r\n", contentLength);
  client.println("Connection: close\r\n");

  client.print(start_body);
  size_t written = 0;
  while (written < fb->len) {
    size_t toWrite = min((size_t)1024, fb->len - written);
    client.write(fb->buf + written, toWrite);
    written += toWrite;
  }
  client.print(end_body);

  uint32_t start = millis();
  while (client.connected() && !client.available() && (millis() - start) < TELEGRAM_SEND_TIMEOUT_MS) {
    delay(10);
  }

  String response;
  while (client.available()) response += client.readString();

  Serial.println("Telegram response:");
  Serial.println(response);

  return response.indexOf("\"ok\":true") != -1;
}
