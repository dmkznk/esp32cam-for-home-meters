#ifndef OCR_CLIENT_H
#define OCR_CLIENT_H

#include <WString.h>
#include "esp_camera.h"

String checkTextInImage(camera_fb_t* fb);

#endif
