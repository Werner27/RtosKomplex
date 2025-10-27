#pragma once
#include "TaskBase.h"
#include <string>

class AnalogTask : public TaskBase {
public:
  AnalogTask(int adcPin = 4, uint32_t stackSize = 8192, UBaseType_t prio = 2, BaseType_t core = 1);
  ~AnalogTask() override = default;

  void setCycleMs(uint32_t ms);
  void setConversion(float factor, const std::string &unit);
  void enableRecording(bool enable);
  bool getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut);

protected:
  void taskLoop() override;

private:
  void initFileSystem();
  void appendCsvLine(uint64_t ts, float val);

  int _adcPin;
  uint32_t _cycleMs;
  float _convFactor;
  std::string _unit;
  bool _recordEnabled;

  float _lastValue;
  uint64_t _lastTimestampMs;

  int _currentFileIndex;
  int _maxLinesPerFile;
  int _linesInCurrentFile;
};
