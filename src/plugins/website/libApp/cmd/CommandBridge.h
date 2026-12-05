#pragma once
#include "../../../../telescope/ControllerStatus.h"

bool initWebCommandBridge();
bool exchangeWebCommand(const char *command, char *response, unsigned long timeoutMs);
bool readControllerStatus(ControllerStatus &status);
bool beginWebFirmwareUpdate();
