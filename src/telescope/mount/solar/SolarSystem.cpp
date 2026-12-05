#include "SolarSystem.h"
#ifdef MOUNT_PRESENT
#include "../Mount.h"
#include "../site/Site.h"
#include "../goto/Goto.h"
#include "../guide/Guide.h"
#include "../park/Park.h"
#include "../limits/Limits.h"

SolarSystem solarSystem;

bool SolarSystem::calculate(int body, SolarPosition &position) {
  controllerError = CE_NONE;
  if (!site.isDateTimeReady()) { lastError = 1; return false; }
  JulianDate date = site.getDateTime();
  // OnStep longitude is west-positive. Astronomy Engine uses east-positive.
  if (!calculateSolarPosition(body, date.day + date.hour / 24.0, radToDeg(site.location.latitude),
      -radToDeg(site.location.longitude), site.location.elevation, position)) {
    lastError = 2;
    return false;
  }
  lastError = 0;
  controllerError = CE_NONE;
  return true;
}

void SolarSystem::applyRates(const SolarPosition &position) {
  mount.trackingRate = hzToSidereal(SIDEREAL_RATE_HZ);
  // Ephemeris derivatives use SI seconds; OnStep offsets use sidereal seconds.
  mount.trackingRateOffsetRA = position.raArcsecondsPerSecond / (15.0 * SIDEREAL_RATIO);
  mount.trackingRateOffsetDec = position.decArcsecondsPerSecond / (15.0 * SIDEREAL_RATIO);
  lastUpdate = millis();
}

void SolarSystem::cancel() {
  if (!active) return;
  active = false;
  mount.trackingRateOffsetRA = 0.0F;
  mount.trackingRateOffsetDec = 0.0F;
  mount.trackingRate = hzToSidereal(SIDEREAL_RATE_HZ);
  mount.update();
}

void SolarSystem::beforeCommand(const char *command, const char *parameter) {
  if (!active) return;
  bool replacement = command[0] == 'T' || command[0] == 'h' || command[0] == 'Q';
  if (command[0] == 'M' && strchr("nsewpSNA", command[1])) replacement = true;
  if (command[0] == 'S' && (command[1] == 'r' || command[1] == 'd')) replacement = true;
  if (command[0] == 'S' && command[1] == 'X' && parameter[0] == 'T' &&
      (parameter[1] == 'R' || parameter[1] == 'D')) replacement = true;
  if (command[0] == 'L' && command[1] == 'I' && parameter[0] == 'G') replacement = true;
  if (replacement) {
    cancel();
    lastError = 0;
    controllerError = CE_NONE;
  }
}

void SolarSystem::poll() {
  if (!active) return;
  if (mount.motorFault()) {
    cancel();
    goTo.abort();
    mount.tracking(false);
    lastError = 5;
    return;
  }
  if (park.state != PS_UNPARKED || (!mount.isTracking() && goTo.state == GS_NONE) ||
      guide.state > GU_PULSE_GUIDE) {
    cancel();
    return;
  }
  if ((unsigned long)(millis() - lastUpdate) < 30000UL) return;
  SolarPosition position;
  if (!calculate(selectedBody, position)) {
    cancel();
    goTo.abort();
    mount.tracking(false);
    return;
  }
  Coordinate target = {};
  target.r = hrsToRad(position.raHours);
  target.d = degToRad(position.decDegrees);
  goTo.setGotoTarget(&target);
  applyRates(position);
}

bool SolarSystem::command(char *reply, char *command, char *parameter, bool *numericReply, CommandError *error) {
  if (command[0] == 'G' && command[1] == 'X' && parameter[0] == 'Z' && parameter[2] == 0) {
    *numericReply = false;
    if (parameter[1] == 'S') {
      snprintf(reply, 80, "%d,%d,%d,%d", selectedBody, active, lastError, (int)controllerError);
      return true;
    }
    int body = parameter[1] - '0';
    SolarPosition position;
    if (!calculate(body, position)) snprintf(reply, 80, "ERR,%d", lastError);
    else snprintf(reply, 80, "%d,%.7f,%.7f,%.4f,%.6f,%.6f", body, position.raHours,
      position.decDegrees, position.altitudeDegrees, position.raArcsecondsPerSecond, position.decArcsecondsPerSecond);
    return true;
  }
  if (command[0] != 'S' || command[1] != 'X' || parameter[0] != 'Z' || parameter[2] != ',') return false;
  char action = parameter[1];
  if (!strchr("TGFS", action)) return false;
  if (parameter[3] < '0' || parameter[3] > '8' || parameter[4] != 0) {
    *error = CE_PARAM_RANGE;
    return true;
  }
  if (action == 'S') {
    cancel();
    goTo.abort();
    guide.stop();
    mount.tracking(false);
    lastError = 0;
    controllerError = CE_NONE;
    return true;
  }
  int body = parameter[3] - '0';
  SolarPosition position;
  if (!calculate(body, position)) { *error = CE_0; return true; }
  if (!transform.isEquatorial()) { lastError = 3; *error = CE_0; return true; }
  if (goTo.state != GS_NONE || mount.isSlewing() || guide.activeAxis1() || guide.activeAxis2()) {
    lastError = 4; *error = CE_0; return true;
  }
  if (action != 'T' && (park.state != PS_UNPARKED || mount.motorFault())) {
    lastError = 5; *error = CE_0; return true;
  }
  #if LIMIT_STRICT == ON
    if (action == 'F' && !limits.isEnabled()) { lastError = 5; *error = CE_0; return true; }
  #endif
  Coordinate target = {};
  target.r = hrsToRad(position.raHours);
  target.d = degToRad(position.decDegrees);
  if (action == 'G') {
    bool wasEnabled = mount.isEnabled();
    mount.enable(true);
    controllerError = goTo.request(target);
    if (controllerError != CE_NONE) {
      if (goTo.state != GS_NONE) {
        goTo.abort();
        cancel();
        mount.tracking(false);
      }
      if (!wasEnabled) mount.enable(false);
      lastError = 6; *error = controllerError; return true;
    }
  }
  cancel();
  selectedBody = body;
  goTo.setGotoTarget(&target);
  if (action != 'T') {
    applyRates(position);
    active = true;
    mount.tracking(true);
    if (!mount.isTracking()) {
      cancel();
      goTo.abort();
      lastError = 5; *error = CE_0; return true;
    }
  }
  return true;
}
#endif
