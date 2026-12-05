#include "../../Common.h"
#include "CommandBridge.h"
#include "../../../../lib/tasks/OnTask.h"
#include "../../../../libApp/commands/ProcessCmds.h"
#include "../../../../telescope/Telescope.h"
#include <freertos/queue.h>
#include <atomic>

extern CommandProcessor processCommandsLocal;

namespace {
enum class RequestKind { Command, Status, BeginUpdate };
struct Request {
  uint32_t id;
  uint32_t deadline;
  RequestKind kind;
  char command[80];
};

struct Response {
  uint32_t id;
  bool completed;
  char text[80];
  ControllerStatus status;
};

QueueHandle_t requests = nullptr;
QueueHandle_t responses = nullptr;
uint32_t nextId = 0;
std::atomic<uint32_t> lastPoll{0};
std::atomic<uint32_t> lastCompleted{0};

void processWebCommand() {
  lastPoll.store(millis(), std::memory_order_relaxed);
  Request request;
  if (xQueueReceive(requests, &request, 0) != pdTRUE) return;
  Response response = {};
  response.id = request.id;
  // Expired queued movement requests are discarded before execution.
  if (int32_t(millis() - request.deadline) < 0) {
    if (request.kind == RequestKind::Status) {
      response.status = telescope.controllerStatus();
      response.completed = true;
    } else if (request.kind == RequestKind::BeginUpdate) {
      response.completed = telescope.beginFirmwareUpdate();
    } else {
      response.completed = processCommandsLocal.executeFrame(request.command, response.text, sizeof(response.text));
    }
  }
  xQueueOverwrite(responses, &response);
  lastCompleted.store(request.id, std::memory_order_relaxed);
}
}

bool initWebCommandBridge() {
  if (requests && responses) return true;
  requests = xQueueCreate(1, sizeof(Request));
  responses = xQueueCreate(1, sizeof(Response));
  if (!requests || !responses || !tasks.add(3, 0, true, 5, processWebCommand, "WebCmd")) {
    if (requests) vQueueDelete(requests);
    if (responses) vQueueDelete(responses);
    requests = nullptr;
    responses = nullptr;
    return false;
  }
  return true;
}

static bool exchangeRequest(RequestKind kind, const char *command, Response &result, unsigned long timeoutMs) {
  if (!requests || !responses || !command || strlen(command) >= sizeof(Request::command) ||
      timeoutMs == 0 || timeoutMs > INT32_MAX) return false;
  Request request = {};
  request.id = ++nextId;
  request.kind = kind;
  request.deadline = millis() + timeoutMs;
  strcpy(request.command, command);
  if (xQueueSend(requests, &request, 0) != pdTRUE) {
    SERIAL_DEBUG.printf("WRN: Web bridge queue busy id=%u last=%u pollAge=%u\n", request.id,
                        lastCompleted.load(), millis() - lastPoll.load());
    return false;
  }
  for (;;) {
    int32_t remaining = int32_t(request.deadline - millis());
    if (remaining <= 0) return false;
    TickType_t wait = pdMS_TO_TICKS(remaining);
    if (wait == 0) wait = 1;
    if (xQueueReceive(responses, &result, wait) != pdTRUE) {
      SERIAL_DEBUG.printf("WRN: Web bridge wait id=%u last=%u pollAge=%u pending=%u timeout=%lu core=%d\n",
                          request.id, lastCompleted.load(), millis() - lastPoll.load(),
                          uxQueueMessagesWaiting(requests), timeoutMs, xPortGetCoreID());
      return false;
    }
    if (result.id != request.id) continue;
    if (!result.completed) SERIAL_DEBUG.printf("WRN: Web bridge rejected id=%u age=%u cmd=%s\n",
                             request.id, millis() - (request.deadline - timeoutMs), command);
    return result.completed;
  }
}

bool exchangeWebCommand(const char *command, char *response, unsigned long timeoutMs) {
  response[0] = 0;
  Response result = {};
  if (!exchangeRequest(RequestKind::Command, command, result, timeoutMs)) return false;
  strcpy(response, result.text);
  return true;
}

bool readControllerStatus(ControllerStatus &status) {
  Response result = {};
  if (!exchangeRequest(RequestKind::Status, "", result, 500)) return false;
  status = result.status;
  return true;
}

bool beginWebFirmwareUpdate() {
  Response result = {};
  return exchangeRequest(RequestKind::BeginUpdate, "", result, 500);
}
