#include "AnalogTask.h"
#include <Arduino.h>
#include "FS.h"
#include "LittleFS.h"

AnalogTask::AnalogTask(int adcPin, uint32_t stackSize, UBaseType_t prio, BaseType_t core)
  : TaskBase("AnalogTask", stackSize, prio, core),
    _adcPin(adcPin), _cycleMs(500), _convFactor(1.0f), _unit("V"),
    _recordEnabled(false), _lastValue(0.0f), _lastTimestampMs(0),
    _currentFileIndex(0), _maxLinesPerFile(1000), _linesInCurrentFile(0)
{
}

void AnalogTask::taskLoop() {
  analogReadResolution(12);
  analogSetPinAttenuation(_adcPin, ADC_11db);

  initFileSystem();

  TickType_t lastWake = xTaskGetTickCount();

  while (_running) {
    lock();
    uint32_t localCycle = _cycleMs;
    bool rec = _recordEnabled;
    float factor = _convFactor;
    unlock();

    int raw = analogRead(_adcPin);
    float voltage = (raw / 4095.0f) * 3.3f;
    float phys = voltage * factor;
    uint64_t ts = (uint64_t)(esp_timer_get_time() / 1000ULL);

    lock();
    _lastValue = phys;
    _lastTimestampMs = ts;
    unlock();

    if (rec) appendCsvLine(ts, phys);

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(localCycle));
  }
}

void AnalogTask::initFileSystem() {
  if (!LittleFS.begin()) {
    Serial.println("LittleFS Mount failed");
    return;
  }
  for (int i = 0; i < 2; ++i) {
    String p = String("/log") + i + ".csv";
    if (!LittleFS.exists(p)) {
      File f = LittleFS.open(p, "w");
      if (f) f.close();
    }
  }
  _currentFileIndex = 0;
  _linesInCurrentFile = 0;
  File f = LittleFS.open("/log0.csv", "r");
  if (f) {
    while (f.available()) {
      String line = f.readStringUntil('\n');
      if (line.length()) _linesInCurrentFile++;
    }
    f.close();
  }
}

void AnalogTask::appendCsvLine(uint64_t ts, float val) {
  String path = String("/log") + _currentFileIndex + ".csv";
  File f = LittleFS.open(path, "a");
  if (!f) {
    Serial.println("Failed to open csv for append");
    return;
  }
  f.printf("%llu,%.6f\n", (unsigned long long)ts, val);
  f.close();

  _linesInCurrentFile++;
  if (_linesInCurrentFile >= _maxLinesPerFile) {
    _currentFileIndex = (_currentFileIndex + 1) % 2;
    String nextPath = String("/log") + _currentFileIndex + ".csv";
    File nf = LittleFS.open(nextPath, "w");
    if (nf) nf.close();
    _linesInCurrentFile = 0;
  }
}

void AnalogTask::setCycleMs(uint32_t ms) {
  lock();
  _cycleMs = ms;
  unlock();
}

void AnalogTask::setConversion(float factor, const std::string &unit) {
  lock();
  _convFactor = factor;
  _unit = unit;
  unlock();
}

void AnalogTask::enableRecording(bool enable) {
  lock();
  _recordEnabled = enable;
  unlock();
}

bool AnalogTask::getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut) {
  lock();
  timestampMs = _lastTimestampMs;
  value = _lastValue;
  unitOut = _unit;
  unlock();
  return true;
}
