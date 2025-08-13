#ifndef TELEGRAM_CLIENT_H
#define TELEGRAM_CLIENT_H

#include <WString.h>
#include "esp_camera.h"

bool sendPhotoToTelegram(camera_fb_t* fb, const String& caption);

#endif
