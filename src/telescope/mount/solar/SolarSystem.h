#pragma once
#include "../../../Common.h"
#include "SolarEphemeris.h"

#ifdef MOUNT_PRESENT
class SolarSystem {
  public:
    bool command(char *reply, char *command, char *parameter, bool *numericReply, CommandError *error);
    void poll();
    void cancel();
    void beforeCommand(const char *command, const char *parameter);

  private:
    bool calculate(int body, SolarPosition &position);
    void applyRates(const SolarPosition &position);
    int selectedBody = -1;
    bool active = false;
    int lastError = 0;
    CommandError controllerError = CE_NONE;
    unsigned long lastUpdate = 0;
};
extern SolarSystem solarSystem;
#endif
