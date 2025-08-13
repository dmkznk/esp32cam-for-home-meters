#include "ocr_client.h"
#include "config.h"  
#include <WiFiClientSecure.h>
#include <Arduino.h>

static const char* OCR_HOST = "api.ocr.space";

String checkTextInImage(camera_fb_t* fb) {
  if (!fb || fb->len == 0) return "";

  WiFiClientSecure client;
  client.setInsecure();
  if (!client.connect(OCR_HOST, 443)) {
    Serial.println("OCR connection failed");
    return "";
  }

  String boundary = "----ESP32OCRFormBoundary";
  String start_body =
    "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"apikey\"\r\n\r\n" + String(OCR_API_KEY) + "\r\n"
    "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"language\"\r\n\r\neng\r\n"
    "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"isOverlayRequired\"\r\n\r\nfalse\r\n"
    "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"OCREngine\"\r\n\r\n2\r\n"
    "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"file\"; filename=\"image.jpg\"\r\n"
    "Content-Type: image/jpeg\r\n\r\n";

  String end_body = "\r\n--" + boundary + "--\r\n";
  int contentLength = start_body.length() + fb->len + end_body.length();

  client.printf("POST /parse/image HTTP/1.1\r\n");
  client.println("Host: api.ocr.space");
  client.println("User-Agent: ESP32-CAM");
  client.printf("Content-Type: multipart/form-data; boundary=%s\r\n", boundary.c_str());
  client.printf("Content-Length: %d\r\n", contentLength);
  client.println("Connection: close\r\n");

  client.print(start_body);
  size_t written = 0;
  while (written < fb->len) {
    size_t toWrite = min((size_t)1024, fb->len - written);
    client.write(fb->buf + written, toWrite);
    written += toWrite;
  }
  client.print(end_body);

  String response;
  unsigned long timeout = millis();
  while (!client.available() && millis() - timeout < 10000) delay(10);
  while (client.available()) response += client.readString();

  // Extract "ParsedText"
  int startIdx = response.indexOf("\"ParsedText\":\"");
  if (startIdx != -1) {
    startIdx += 14;
    int endIdx = response.indexOf("\"", startIdx);
    if (endIdx != -1) {
      String parsed = response.substring(startIdx, endIdx);
      parsed.replace("\\r\\n", "\n");
      parsed.replace("\\n", "\n");
      parsed.replace("\\t", " ");
      parsed.replace("\\\"", "\"");
      return parsed;
    }
  }
  return "";
}
