#pragma once
#include <stdint.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

class LEDTask {
public:
  LEDTask(int pin = 18);
  ~LEDTask();

  void begin();                         // startet den internen FreeRTOS-Task
  void setFrequencyHz(float hz);        // setze Blinkfrequenz
  void setCounter(uint32_t value);      // setze Zähler
  void getStatus(bool &ledOn, uint32_t &counter); // lese aktuellen LED-Status und Zähler

private:
  static void taskEntry(void *param);
  void taskLoop();

  int _pin;
  TaskHandle_t _taskHandle;

  // geschützte Task-variablen (atomar/synchronisiert)
  volatile float _freqHz;
  volatile uint32_t _counter;
  volatile bool _ledOn;

  // synchronisation
  SemaphoreHandle_t _mutex;
};
// Ende von src/LEDTask.h
