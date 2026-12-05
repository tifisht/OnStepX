#pragma once
#include <stddef.h>
#include <stdint.h>

// ESP32 application images have an image header, a segment header, then an app descriptor.
inline bool isEqApplicationImage(const uint8_t *data, size_t length) {
  return length >= 36 && data[0] == 0xe9 && data[1] > 0 && data[1] <= 16 &&
         data[12] == 0 && data[13] == 0 && data[32] == 0x32 && data[33] == 0x54 &&
         data[34] == 0xcd && data[35] == 0xab;
}
