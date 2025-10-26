#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "LEDTask.h"
#include "AnalogTask.h"

class DisplayTask {
public:
  DisplayTask(LEDTask *led, AnalogTask *analog, int sda = 21, int scl = 22, uint8_t addr = 0x3C);
  ~DisplayTask();

  void begin();

private:
  static void taskEntry(void *param);
  void taskLoop();

  LEDTask *_led;
  AnalogTask *_analog;
  TaskHandle_t _taskHandle;

  // I2C / Display specifics
  int _i2cSda;
  int _i2cScl;
  uint8_t _i2cAddr;
};
// Ende von src/DisplayTask.h