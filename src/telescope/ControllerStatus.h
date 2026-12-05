#pragma once
#include <stdint.h>

struct ControllerStatus {
  uint8_t raPhase = 0;
  uint8_t decPhase = 0;
  uint8_t focusPhase = 0;
  bool enabled = false;
  bool tracking = false;
  bool parked = false;
  bool updating = false;
  uint8_t lastActionError = 0;
  uint32_t lastActionTime = 0;
};
