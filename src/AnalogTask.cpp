#include "AnalogTask.h"
#include <Arduino.h>
#include "FS.h"
#include "LittleFS.h"

AnalogTask::AnalogTask(int adcPin): _adcPin(adcPin), _taskHandle(nullptr),
  _cycleMs(500), _convFactor(1.0f), _unit("V"), _recordEnabled(false),
  _lastValue(0.0f), _lastTimestampMs(0),
  _currentFileIndex(0), _maxLinesPerFile(1000), _linesInCurrentFile(0)
{
  _mutex = xSemaphoreCreateMutex();
}

AnalogTask::~AnalogTask() {
  if (_taskHandle) vTaskDelete(_taskHandle);
  if (_mutex) vSemaphoreDelete(_mutex);
  LittleFS.end();
}

void AnalogTask::begin() {
  // ADC-Pin konfigurieren
  // GPIO4 ist ADC1_CH0 auf ESP32 (abhängig von Board/Variant)
  analogReadResolution(12); // 0..4095
  analogSetPinAttenuation(_adcPin, ADC_11db); // erweitert Messbereich bis ~3.3V

  initFileSystem();

  xTaskCreatePinnedToCore(AnalogTask::taskEntry, "AnalogTask", 8192, this, 1, &_taskHandle, 1);
}

void AnalogTask::initFileSystem() {
  if (!LittleFS.begin()) {
    Serial.println("LittleFS Mount failed");
    return;
  }
  // check existing files and set index
  // we'll use names: /log0.csv and /log1.csv
  if (!LittleFS.exists("/log0.csv")) {
    File f = LittleFS.open("/log0.csv", "w");
    if (f) f.close();
  }
  if (!LittleFS.exists("/log1.csv")) {
    File f = LittleFS.open("/log1.csv", "w");
    if (f) f.close();
  }
  // count lines in current file 0 at start
  _currentFileIndex = 0;
  // count lines quickly (costly on large files) - simple approach: read once at boot
  File f = LittleFS.open((_currentFileIndex==0?"/log0.csv":"/log1.csv"), "r");
  _linesInCurrentFile = 0;
  if (f) {
    while (f.available()) {
      String line = f.readStringUntil('\n');
      if (line.length()) _linesInCurrentFile++;
    }
    f.close();
  }
}

void AnalogTask::taskEntry(void *param) {
  AnalogTask *self = static_cast<AnalogTask*>(param);
  self->taskLoop();
  vTaskDelete(nullptr);
}

void AnalogTask::taskLoop() {
  TickType_t lastWake = xTaskGetTickCount();
  while (true) {
    uint32_t localCycle;
    xSemaphoreTake(_mutex, portMAX_DELAY);
    localCycle = _cycleMs;
    xSemaphoreGive(_mutex);

    // ADC lesen
    int raw = analogRead(_adcPin);
    // 12-bit (0..4095), Vref ~3.3V on many dev boards; better to use calibration in real projects
    float voltage = (raw / 4095.0f) * 3.3f;
    float phys = voltage * _convFactor;

    uint64_t ts = (uint64_t) (esp_timer_get_time() / 1000ULL); // ms

    xSemaphoreTake(_mutex, portMAX_DELAY);
    _lastValue = phys;
    _lastTimestampMs = ts;
    bool rec = _recordEnabled;
    xSemaphoreGive(_mutex);

    if (rec) {
      appendCsvLine(ts, phys);
    }

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(localCycle));
  }
}

void AnalogTask::appendCsvLine(uint64_t ts, float val) {
  // rotate files when lines exceed threshold
  String path = String("/log") + String(_currentFileIndex) + ".csv";

  File f = LittleFS.open(path, "a");
  if (!f) {
    Serial.println("Failed to open csv for append");
    return;
  }
  // CSV: timestamp(ms);value
  f.printf("%llu,%.6f\n", (unsigned long long)ts, val);
  f.close();

  _linesInCurrentFile++;
  if (_linesInCurrentFile >= _maxLinesPerFile) {
    // switch file
    _currentFileIndex = (_currentFileIndex + 1) % 2;
    // truncate next file
    String nextPath = String("/log") + String(_currentFileIndex) + ".csv";
    File nf = LittleFS.open(nextPath, "w");
    if (nf) nf.close();
    _linesInCurrentFile = 0;
  }
}

void AnalogTask::setCycleMs(uint32_t ms) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  _cycleMs = ms;
  xSemaphoreGive(_mutex);
}

void AnalogTask::setConversion(float factor, const std::string &unit) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  _convFactor = factor;
  _unit = unit;
  xSemaphoreGive(_mutex);
}

void AnalogTask::enableRecording(bool enable) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  _recordEnabled = enable;
  xSemaphoreGive(_mutex);
}

bool AnalogTask::getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut) {
  bool ok = true;
  xSemaphoreTake(_mutex, 10 / portTICK_PERIOD_MS);
  timestampMs = _lastTimestampMs;
  value = _lastValue;
  unitOut = _unit;
  xSemaphoreGive(_mutex);
  return ok;
}
