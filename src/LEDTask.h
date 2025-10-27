#pragma once
#include "TaskBase.h"
#include <stdint.h>

class LEDTask : public TaskBase {
public:
  LEDTask(int pin = 18, uint32_t stackSize = 4096, UBaseType_t prio = 1, BaseType_t core = 1);
  ~LEDTask() override = default;

  void setFrequencyHz(float hz);
  void setCounter(uint32_t value);
  void getStatus(bool &ledOn, uint32_t &counter);

protected:
  void taskLoop() override;

private:
  int _pin;
  float _freqHz;
  uint32_t _counter;
  bool _ledOn;
};
