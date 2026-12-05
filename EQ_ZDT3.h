// EQ_ZDT3_V1, ESP32-WROOM-32UE-N8. GPIO numbers, not module pad numbers.
#pragma once

#if !defined(ESP32) || defined(CONFIG_IDF_TARGET_ESP32S3)
  #error "EQ_ZDT3 requires the classic ESP32"
#endif

#define PINMAP_STR "EQ_ZDT3_V1 N8"
#define SERIAL_A Serial
#define AXIS1_STEP_PIN 18
#define AXIS1_DIR_PIN 17
#define AXIS2_STEP_PIN 27
#define AXIS2_DIR_PIN 26
#define AXIS4_STEP_PIN 19
#define AXIS4_DIR_PIN 25
#define AXIS1_ENABLE_PIN OFF
#define AXIS2_ENABLE_PIN OFF
#define AXIS4_ENABLE_PIN OFF

#define HAL_WIRE_CLOCK 100000
#define EQ_ALLOW_WIFI_BT 1
#define NV_ADDRESS 0x50
// Direct FRAM access leaves internal RAM for Wi-Fi and Bluetooth.
// Keep internal RAM available for simultaneous Wi-Fi and Bluetooth.
#define NV_CACHED false
// Pins match the ESP32 default Wire bus, including subsequent RTC Begin() calls.
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

// These are compile-validation values only. Confirm the ZDT menus and mechanics
// in Motion.h before unlocking motion. No GPIO controls the ZDT microstep menu.
#include "Motion.h"

// Establish shutter release before HAL, I2C, NV, radio, and telescope startup.
// The board's 100k base pulldown holds release while the ESP32 is in reset.
#define PIN_INIT() { \
  digitalWrite(13, LOW); pinMode(13, OUTPUT); \
  digitalWrite(18, LOW); pinMode(18, OUTPUT); \
  digitalWrite(27, LOW); pinMode(27, OUTPUT); \
  digitalWrite(19, LOW); pinMode(19, OUTPUT); \
}

#if defined(EQ_WIFI)
  #define SERIAL_IP_MODE WIFI_ACCESS_POINT
  #define WEB_SERVER ON
  #define AP_SSID "EQ-T"
  #define EQ_AP_SSID_MIGRATION_FROM "EQ-ZDT3"
  #define AP_PASSWORD "eqzdt3setup"
  #define AP_IP_ADDR {192,168,8,1}
  #define AP_GW_ADDR {192,168,8,1}
  #define EQ_AP_MIGRATION_FROM {192,168,0,1}
  #define DISPLAY_LANGUAGE L_cn
#endif
#if defined(EQ_BLUETOOTH)
  #define SERIAL_BT_MODE SLAVE
  #define SERIAL_BT_NAME "EQ-ZDT3"
#endif
