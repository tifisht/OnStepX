#include "Common.h"
#include "FirmwareUpdate.h"
#include "FirmwareImage.h"
#include "Product.h"
#include "pages/Page.h"
#include "libApp/cmd/CommandBridge.h"
#include "../../telescope/Telescope.h"
#include <Update.h>
#include <esp_ota_ops.h>

namespace {
struct UploadState {
  bool seen = false;
  bool locked = false;
  bool started = false;
  bool complete = false;
  size_t expected = 0;
  size_t received = 0;
  size_t prefixLength = 0;
  uint8_t prefix[36] = {};
  int errorCode = 0;
  const char *error = "";
};
UploadState upload;
uint32_t rebootAt = 0;

const char updatePage[] PROGMEM = R"HTML(
<div class="b"><section class="update-panel">
<h2>固件升级</h2>
<p>当前网页版本 <strong>)HTML" EQ_WEB_VERSION R"HTML(</strong> · OnStepX 10.24c</p>
<p>上传本控制器编译生成的 firmware.bin。升级前停止运动、跟踪与快门拍摄。</p>
<form id="update-form">
<label for="firmware-file">固件文件</label>
<input id="firmware-file" type="file" accept=".bin" required>
<label for="update-password">管理员密码</label>
<input id="update-password" type="password" autocomplete="current-password" required>
<button id="update-start" type="submit">上传并升级</button>
</form>
<progress id="update-progress" max="100" value="0" aria-label="上传进度"></progress>
<p id="update-result" role="status">等待选择文件</p>
</section></div>
<style>
.update-panel{max-width:680px;padding:8px 16px 20px}.update-panel h2{font-weight:500}
#update-form{display:flex;flex-direction:column;gap:10px;align-items:flex-start}
#update-form input{box-sizing:border-box;width:100%;max-width:460px;text-align:left;padding:10px;font-weight:400}
#update-form button{margin:10px 0;padding:10px 20px}#update-progress{width:100%;max-width:460px;accent-color:#82d8cb;margin-top:12px}
#update-result{white-space:pre-wrap;overflow-wrap:anywhere}
</style>
<script>
document.getElementById('update-form').addEventListener('submit', async event => {
  event.preventDefault();
  const file = document.getElementById('firmware-file').files[0];
  const result = document.getElementById('update-result');
  const progress = document.getElementById('update-progress');
  const button = document.getElementById('update-start');
  if (!file) return;
  button.disabled = true;
  progress.value = 0;
  try {
    const infoResponse = await fetch('/firmware.json', {cache:'no-store'});
    if (!infoResponse.ok) throw new Error('无法读取固件信息');
    const info = await infoResponse.json();
    if (file.size < 36 || file.size > info.max_size) throw new Error('文件大小不符合可用固件分区');
    const prefix = new Uint8Array(await file.slice(0,36).arrayBuffer());
    if (prefix[0] !== 233 || prefix[12] !== 0 || prefix[13] !== 0 ||
        prefix[32] !== 50 || prefix[33] !== 84 || prefix[34] !== 205 || prefix[35] !== 171)
      throw new Error('请选择 ESP32 的应用程序 firmware.bin');
    const data = new FormData();
    data.append('firmware', file);
    const request = new XMLHttpRequest();
    request.open('POST', '/update');
    const password = document.getElementById('update-password').value;
    const credentials = new TextEncoder().encode('admin:' + password);
    request.setRequestHeader('Authorization', 'Basic ' + btoa(String.fromCharCode(...credentials)));
    request.setRequestHeader('X-Firmware-Size', String(file.size));
    request.timeout = 180000;
    request.upload.onprogress = event => {
      if (event.lengthComputable) {
        progress.value = Math.round(event.loaded * 100 / event.total);
        result.textContent = progress.value < 100 ? '正在上传 · ' + progress.value + '%' : '上传完成，正在校验固件';
      }
    };
    request.onload = () => {
      try {
        const response = JSON.parse(request.responseText);
        if (request.status !== 200 || !response.ok) throw new Error(response.error || '升级失败');
        progress.value = 100;
        result.textContent = '固件校验通过，控制器即将重启。重新连接 EQ-T 后刷新页面。';
      } catch (error) { result.textContent = error.message; button.disabled = false; }
    };
    request.onerror = request.ontimeout = () => {
      result.textContent = '连接中断，请重新连接热点后查看控制器版本。';
      button.disabled = false;
    };
    result.textContent = '正在开始上传';
    request.send(data);
  } catch (error) { result.textContent = error.message; button.disabled = false; }
});
</script></body></html>
)HTML";

void failUpload(int code, const char *message) {
  if (upload.started) Update.abort();
  if (upload.locked && !rebootAt) telescope.cancelFirmwareUpdate();
  upload.started = false;
  upload.locked = false;
  upload.errorCode = code;
  upload.error = message;
}

void receiveUpload() {
  HTTPUpload &file = www.upload();
  if (file.status == UPLOAD_FILE_START) {
    if (rebootAt) { upload.errorCode = 409; upload.error = "控制器正在重启"; return; }
    if (upload.seen) { failUpload(400, "每次只能上传一个固件文件"); return; }
    upload = UploadState{};
    upload.seen = true;
    if (!www.authenticate("admin", wifiManager.settings.masterPassword)) {
      failUpload(401, "管理员密码错误"); return;
    }
    const esp_partition_t *partition = esp_ota_get_next_update_partition(nullptr);
    if (!partition) { failUpload(500, "找不到可用 OTA 分区"); return; }
    String sizeHeader = www.header("X-Firmware-Size");
    char *end = nullptr;
    unsigned long size = strtoul(sizeHeader.c_str(), &end, 10);
    if (sizeHeader.length() == 0 || sizeHeader.length() > 10 || *end || size < 36 || size > partition->size) {
      failUpload(400, "固件大小不符合可用分区"); return;
    }
    upload.expected = size;
    if (!beginWebFirmwareUpdate()) {
      failUpload(409, "请先停止运动、跟踪与快门拍摄，再开始升级"); return;
    }
    upload.locked = true;
  } else if (file.status == UPLOAD_FILE_WRITE && upload.seen && !upload.errorCode) {
    telescope.renewFirmwareUpdate();
    if (upload.complete || file.currentSize > upload.expected - upload.received) {
      failUpload(400, "固件长度超过声明大小"); return;
    }
    upload.received += file.currentSize;
    size_t offset = 0;
    if (!upload.started) {
      size_t count = min(sizeof(upload.prefix) - upload.prefixLength, file.currentSize);
      memcpy(upload.prefix + upload.prefixLength, file.buf, count);
      upload.prefixLength += count;
      offset = count;
      if (upload.prefixLength < sizeof(upload.prefix)) return;
      if (!isEqApplicationImage(upload.prefix, sizeof(upload.prefix))) {
        failUpload(400, "文件不是 ESP32 应用固件，请选择 firmware.bin"); return;
      }
      if (!Update.begin(upload.expected, U_FLASH)) {
        failUpload(500, "无法开始写入固件"); return;
      }
      upload.started = true;
      if (Update.write(upload.prefix, sizeof(upload.prefix)) != sizeof(upload.prefix)) {
        failUpload(500, "固件写入失败"); return;
      }
    }
    size_t remaining = file.currentSize - offset;
    if (remaining && Update.write(file.buf + offset, remaining) != remaining) {
      failUpload(500, "固件写入失败"); return;
    }
    delay(1);
  } else if (file.status == UPLOAD_FILE_END && upload.seen && !upload.errorCode) {
    if (!upload.started || upload.received != upload.expected || file.totalSize != upload.expected) {
      failUpload(400, "固件上传不完整"); return;
    }
    upload.complete = true;
  } else if (file.status == UPLOAD_FILE_ABORTED) {
    failUpload(400, "上传已中断");
    upload = UploadState{};
  }
}

void finishUpload() {
  www.sendHeader("Cache-Control", "no-store");
  if (!upload.seen && !upload.errorCode) failUpload(400, "请选择一个固件文件");
  if (!upload.errorCode && (!upload.complete || !upload.started)) failUpload(400, "固件上传不完整");
  if (!upload.errorCode && !Update.end()) failUpload(400, "固件校验失败，当前固件继续运行");
  if (upload.errorCode) {
    String result = F("{\"ok\":false,\"error\":\"");
    result += upload.error;
    result += "\"}";
    www.send(upload.errorCode, "application/json; charset=utf-8", result);
    upload = UploadState{};
    return;
  }
  www.send(200, "application/json; charset=utf-8", "{\"ok\":true,\"rebooting\":true}");
  rebootAt = millis() + 1500;
}
}

void initFirmwareUpdate() {
  const char *headers[] = {"X-Firmware-Size"};
  www.collectHeaders(headers, 1);
  www.on("/update.htm", HTTP_GET, []() {
    www.sendHeader("Cache-Control", "no-store");
    www.setContentLength(CONTENT_LENGTH_UNKNOWN);
    www.send(200, "text/html; charset=utf-8", "");
    www.sendContent(FPSTR(html_head_begin));
    www.sendContent(FPSTR(html_main_css_begin));
    www.sendContent(FPSTR(html_main_css_core));
    www.sendContent(FPSTR(html_main_css_control));
    www.sendContent(FPSTR(html_main_css_end));
    www.sendContent(FPSTR(html_head_end));
    www.sendContent(FPSTR(html_body_begin));
    pageHeader(PAGE_UPDATE);
    www.sendContent(FPSTR(updatePage));
    www.sendContent("");
  });
  www.on("/firmware.json", HTTP_GET, []() {
    const esp_partition_t *partition = esp_ota_get_next_update_partition(nullptr);
    char json[160];
    snprintf(json, sizeof(json), "{\"version\":\"%s\",\"onstep\":\"10.24c\",\"max_size\":%u}",
             EQ_WEB_VERSION, partition ? unsigned(partition->size) : 0);
    www.sendHeader("Cache-Control", "no-store");
    www.send(200, "application/json", json);
  });
  www.on("/update", HTTP_POST, finishUpload, receiveUpload);
}

bool serviceFirmwareUpdate() {
  if (rebootAt && int32_t(millis() - rebootAt) >= 0) ESP.restart();
  return telescope.isFirmwareUpdating();
}
