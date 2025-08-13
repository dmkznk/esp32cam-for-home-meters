#ifndef CAMERA_UTILS_H
#define CAMERA_UTILS_H
#include "esp_camera.h"

bool initCamera();
camera_fb_t* captureFrame(); // caller must return buffer with esp_camera_fb_return(fb)

#endif
