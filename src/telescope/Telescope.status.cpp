#include "Telescope.h"
#include "mount/Mount.h"
#include "mount/guide/Guide.h"
#include "mount/park/Park.h"
#include "focuser/Focuser.h"
#include "auxiliary/Features.h"

ControllerStatus Telescope::controllerStatus() {
  ControllerStatus result;
  result.updating = isFirmwareUpdating();
  result.lastActionError = lastActionError;
  result.lastActionTime = lastActionTime;
  #ifdef MOUNT_PRESENT
    result.raPhase = axis1.motionPhase();
    result.decPhase = axis2.motionPhase();
    result.enabled = mount.isEnabled();
    result.tracking = mount.isTracking();
    result.parked = park.state == PS_PARKED;
    // Pulse guiding runs at a base frequency without an auto-slew ramp.
    if (guide.activeAxis1() && result.raPhase == 0) result.raPhase = 4;
    if (guide.activeAxis2() && result.decPhase == 0) result.decPhase = 4;
  #endif
  #ifdef FOCUSER_PRESENT
    result.focusPhase = axis4.motionPhase();
  #endif
  return result;
}

void Telescope::recordActionResult(const char *command, CommandError error) {
  bool action = strchr("MTQh", command[0]) != nullptr;
  if (command[0] == 'F' || command[0] == 'f') action = strchr("+-QZHhFAapc123456", command[1]) != nullptr;
  if (!action || error == CE_NULL) return;
  // A stop following a refused start leaves the refusal visible to the user.
  if (command[0] == 'Q' && (error == CE_NONE || error == CE_1)) return;
  lastActionError = error;
  lastActionTime = millis();
}

bool Telescope::beginFirmwareUpdate() {
  if (!ready || isFirmwareUpdating()) return false;
  #ifdef MOUNT_PRESENT
    if (mount.isTracking() || mount.isSlewing() || guide.activeAxis1() || guide.activeAxis2() ||
        axis1.isSlewing() || axis2.isSlewing()) return false;
  #endif
  #ifdef FOCUSER_PRESENT
    if (axis4.isSlewing()) return false;
  #endif
  #ifdef FEATURES_PRESENT
    if (features.exposureActive()) return false;
  #endif
  renewFirmwareUpdate();
  return true;
}
