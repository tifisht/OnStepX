#include "Website.h"
#include "Common.h"
#include "pages/Pages.h"
#include "libApp/cmd/CommandBridge.h"
#include "FirmwareUpdate.h"
#include "Product.h"
#include "pages/mount/SolarTile.h"

namespace {
TaskHandle_t webTask = nullptr;

void pollWeb(void *) {
  uint32_t lastState = 0;
  uint32_t lastSlow = 0;
  uint32_t lastFast = 0;
  uint32_t lastReport = 0;
  for (;;) {
    www.handleClient();
    if (serviceFirmwareUpdate()) { vTaskDelay(1); continue; }
    uint32_t now = millis();
    if (now - lastState >= STATE_POLLING_RATE_MS) {
      lastState = now;
      state.poll();
    }
    if (now - lastSlow >= STATE_SLOW_POLLING_RATE_MS) {
      lastSlow = now;
      state.pollSlow();
    }
    if (now - lastFast >= STATE_FAST_POLLING_RATE_MS) {
      lastFast = now;
      state.pollFast();
    }
    #if DEBUG != OFF
      if (now - lastReport >= 10000) {
        lastReport = now;
        SERIAL_DEBUG.printf("MSG: SWS, heap=%u largest=%u stack=%u clients=%u\n",
                            ESP.getFreeHeap(), ESP.getMaxAllocHeap(),
                            uxTaskGetStackHighWaterMark(nullptr), WiFi.softAPgetStationNum());
      }
    #endif
    vTaskDelay(1);
  }
}
}

void Website::init() {
  if (!initWebCommandBridge()) {
    DLF("ERR: Web command bridge initialization failed");
    return;
  }
  strcpy(firmwareVersion.str, EQ_WEB_VERSION);
  int savedCommandTimeout = nv.readUI(NV_TIMEOUT_CMD);
  int savedWebTimeout = nv.readUI(NV_TIMEOUT_WEB);
  if (savedCommandTimeout > 0 && savedCommandTimeout <= INT16_MAX) cmdTimeout = savedCommandTimeout;
  else nv.write(NV_TIMEOUT_CMD, int16_t(cmdTimeout));
  if (savedWebTimeout > 0 && savedWebTimeout <= INT16_MAX) webTimeout = savedWebTimeout;
  else nv.write(NV_TIMEOUT_WEB, int16_t(webTimeout));
  www.on("/", handleRoot);
  www.on("/index.htm", handleRoot);
  www.on("/index-ajax-get.txt", indexAjaxGet);
  www.on("/index.txt", indexAjax);
  www.on("/mount.htm", handleMount);
  www.on("/mount-ajax-get.txt", mountAjaxGet);
  www.on("/mount-ajax.txt", mountAjax);
  www.on("/solar.json", HTTP_GET, handleSolarPreview);
  www.on("/solar", HTTP_POST, handleSolarAction);
  www.on("/libraryHelp.htm", handleLibraryHelp);
  www.on("/rotator.htm", handleRotator);
  www.on("/rotator-ajax-get.txt", rotatorAjaxGet);
  www.on("/rotator-ajax.txt", rotatorAjax);
  www.on("/focuser.htm", handleFocuser);
  www.on("/focuser-ajax-get.txt", focuserAjaxGet);
  www.on("/focuser-ajax.txt", focuserAjax);
  www.on("/auxiliary.htm", handleAux);
  www.on("/auxiliary-ajax-get.txt", auxAjaxGet);
  www.on("/auxiliary-ajax.txt", auxAjax);
  www.on("/net.htm", handleNetwork);
  initFirmwareUpdate();
  www.on("/motion.json", HTTP_GET, []() {
    ControllerStatus motion;
    www.sendHeader("Cache-Control", "no-store");
    if (!readControllerStatus(motion)) {
      www.send(503, "application/json", "{\"error\":\"controller unavailable\"}");
      return;
    }
    char response[240];
    snprintf(response, sizeof(response),
             "{\"ra\":%u,\"dec\":%u,\"focus\":%u,\"enabled\":%s,\"tracking\":%s,\"parked\":%s,\"updating\":%s,\"error\":%u,\"action_time\":%u}",
             motion.raPhase, motion.decPhase, motion.focusPhase, motion.enabled ? "true" : "false",
             motion.tracking ? "true" : "false", motion.parked ? "true" : "false",
             motion.updating ? "true" : "false", motion.lastActionError, motion.lastActionTime);
    www.send(200, "application/json", response);
  });
  #if DEBUG != OFF
    www.on("/health", []() {
      char response[128];
      snprintf(response, sizeof(response), "{\"heap\":%u,\"largest\":%u,\"uptime\":%lu}",
               ESP.getFreeHeap(), ESP.getMaxAllocHeap(), millis() / 1000UL);
      www.send(200, "application/json", response);
    });
  #endif
  www.onNotFound(handleNotFound);
  www.begin();
  if (xTaskCreatePinnedToCore(pollWeb, "SWS208", 6144, nullptr, 1, &webTask, 0) != pdPASS) {
    DLF("ERR: SWS 2.08l task allocation failed");
    return;
  }
  VLF("MSG: SWS 2.08l EQ ready");
}

Website website;
