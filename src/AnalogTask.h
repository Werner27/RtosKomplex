#pragma once
#include <stdint.h>
#include <string>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

class AnalogTask {
public:
  AnalogTask(int adcPin = 4);
  ~AnalogTask();

  void begin();
  void setCycleMs(uint32_t ms);             // Zykluszeit für ADC lesen
  void setConversion(float factor, const std::string &unit); // Faktor und Einheit
  void enableRecording(bool enable);        // CSV-Aufzeichnung ein/aus
  bool getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut);

private:
  static void taskEntry(void *param);
  void taskLoop();

  int _adcPin;
  TaskHandle_t _taskHandle;

  volatile uint32_t _cycleMs;
  float _convFactor;     // default: Volt conversion factor
  std::string _unit;     // Einheit der physikalischen Größe
  volatile bool _recordEnabled;

  // letzter Messwert
  volatile float _lastValue;
  volatile uint64_t _lastTimestampMs;

  // LittleFS / File-Buffer-Verwaltung
  void initFileSystem();
  void appendCsvLine(uint64_t ts, float val);
  int _currentFileIndex;
  int _maxLinesPerFile;
  int _linesInCurrentFile;

  // Mutex
  SemaphoreHandle_t _mutex;
};
// Ende von src/AnalogTask.h