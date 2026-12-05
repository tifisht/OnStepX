#include "SolarTile.h"
#include "../Pages.common.h"

bool solarTrackingActive = false;
static const char *solarNames[] = {"太阳", "月球", "水星", "金星", "火星", "木星", "土星", "天王星", "海王星"};

static bool solarStatus(int &body, int &active, int &error, int &controllerError) {
  char reply[80];
  return onStep.command(":GXZS#", reply) && sscanf(reply, "%d,%d,%d,%d", &body, &active, &error, &controllerError) == 4;
}

void solarTile(String &data) {
  data.concat(FPSTR(html_solar_tile));
  int body, active, error, controllerError;
  if (solarStatus(body, active, error, controllerError) && body >= 0 && body < 9) {
    char script[180];
    snprintf(script, sizeof(script), "<script>document.getElementById('solar_body').value='%d';document.getElementById('solar_sun_warning').hidden=%s;</script>",
      body, body == 0 ? "false" : "true");
    data.concat(script);
  }
}

void solarTileAjax(String &data) {
  int body, active, error, controllerError;
  if (!solarStatus(body, active, error, controllerError)) {
    data.concat(F("solar_follow_state|状态读取失败\n"));
    return;
  }
  solarTrackingActive = active != 0;
  data.concat(F("solar_follow_state|"));
  if (body >= 0 && body < 9) {
    data.concat(active ? F("星历跟踪中 · ") : F("星历跟踪关闭 · "));
    data.concat(solarNames[body]);
  } else data.concat(F("星历跟踪关闭"));
  if (error != 0) data.concat(F(" · 请重新计算并检查时间、地点与控制器状态"));
  data.concat('\n');
  data.concat(active ? F("solar_follow|selected\nsolar_stop|unselected\n") :
    F("solar_follow|unselected\nsolar_stop|selected\n"));
}

void handleSolarPreview() {
  www.sendHeader("Cache-Control", "no-store");
  String body = www.arg("body");
  if (body.length() != 1 || body[0] < '0' || body[0] > '8') {
    www.send(400, "application/json", "{\"ok\":false,\"error\":2}");
    return;
  }
  char command[12], reply[80], response[240];
  snprintf(command, sizeof(command), ":GXZ%c#", body[0]);
  if (!onStep.command(command, reply)) {
    www.send(503, "application/json", "{\"ok\":false,\"error\":0}");
    return;
  }
  int error, index;
  double ra, dec, altitude, raRate, decRate;
  if (sscanf(reply, "ERR,%d", &error) == 1) {
    snprintf(response, sizeof(response), "{\"ok\":false,\"error\":%d}", error);
    www.send(422, "application/json", response);
    return;
  }
  if (sscanf(reply, "%d,%lf,%lf,%lf,%lf,%lf", &index, &ra, &dec, &altitude, &raRate, &decRate) != 6 ||
      index != body[0] - '0' || !isfinite(ra) || !isfinite(dec) || !isfinite(altitude) || !isfinite(raRate) || !isfinite(decRate)) {
    www.send(503, "application/json", "{\"ok\":false,\"error\":0}");
    return;
  }
  snprintf(response, sizeof(response), "{\"ok\":true,\"body\":%d,\"ra\":%.7f,\"dec\":%.7f,\"alt\":%.4f,\"ra_rate\":%.6f,\"dec_rate\":%.6f}",
    index, ra, dec, altitude, raRate, decRate);
  www.send(200, "application/json", response);
}

void handleSolarAction() {
  www.sendHeader("Cache-Control", "no-store");
  String body = www.arg("body"), action = www.arg("action");
  char operation = 0;
  if (action == "target") operation = 'T';
  if (action == "goto") operation = 'G';
  if (action == "follow") operation = 'F';
  if (action == "stop") operation = 'S';
  if (!operation || body.length() != 1 || body[0] < '0' || body[0] > '8') {
    www.send(400, "application/json", "{\"ok\":false,\"error\":2}");
    return;
  }
  char command[16];
  snprintf(command, sizeof(command), ":SXZ%c,%c#", operation, body[0]);
  if (onStep.commandBool(command)) {
    www.send(200, "application/json", "{\"ok\":true}");
    return;
  }
  int selected, active, error = 0, controllerError = 0;
  solarStatus(selected, active, error, controllerError);
  char response[96];
  snprintf(response, sizeof(response), "{\"ok\":false,\"error\":%d,\"controller_error\":%d}", error, controllerError);
  www.send(409, "application/json", response);
}
