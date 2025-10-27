#pragma once
#include "TaskBase.h"
#include "LEDTask.h"
#include "AnalogTask.h"
#include <stdint.h>

class DisplayTask : public TaskBase {
public:
  DisplayTask(LEDTask *led, AnalogTask *analog, int sda = 21, int scl = 22, uint8_t addr = 0x3C,
              uint32_t stackSize = 8192, UBaseType_t prio = 3, BaseType_t core = 0);
  ~DisplayTask() override = default;

  void begin() override;

protected:
  void taskLoop() override;

private:
  LEDTask *_led;
  AnalogTask *_analog;
  int _i2cSda;
  int _i2cScl;
  uint8_t _i2cAddr;
};
