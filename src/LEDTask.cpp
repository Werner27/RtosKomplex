#include "LEDTask.h"
#include <Arduino.h>

LEDTask::LEDTask(int pin): _pin(pin), _taskHandle(nullptr),
  _freqHz(1.0f), _counter(0), _ledOn(false)
{
  _mutex = xSemaphoreCreateMutex();
}

LEDTask::~LEDTask() {
  if (_taskHandle) vTaskDelete(_taskHandle);
  if (_mutex) vSemaphoreDelete(_mutex);
}

void LEDTask::begin() {
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, LOW);
  xTaskCreatePinnedToCore(LEDTask::taskEntry, "LEDTask", 4096, this, 1, &_taskHandle, 1);
}

void LEDTask::taskEntry(void *param) {
  LEDTask *self = static_cast<LEDTask*>(param);
  self->taskLoop();
  vTaskDelete(nullptr);
}

void LEDTask::taskLoop() {
  TickType_t lastWake = xTaskGetTickCount();
  while (true) {
    float localFreq;
    xSemaphoreTake(_mutex, portMAX_DELAY);
    localFreq = _freqHz;
    xSemaphoreGive(_mutex);

    // Schutz gegen 0 oder zu hohe Werte
    if (localFreq <= 0.0f) localFreq = 1.0f;
    uint32_t halfPeriodMs = (uint32_t)(500.0f / localFreq); // ms for half period

    // toggle LED
    _ledOn = !_ledOn;
    digitalWrite(_pin, _ledOn ? HIGH : LOW);

    // falls LED an, erhöhe Zähler (alternativ an steigender Flanke)
    if (_ledOn) {
      xSemaphoreTake(_mutex, portMAX_DELAY);
      _counter++;
      xSemaphoreGive(_mutex);
    }

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(halfPeriodMs));
  }
}

void LEDTask::setFrequencyHz(float hz) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  _freqHz = hz;
  xSemaphoreGive(_mutex);
}

void LEDTask::setCounter(uint32_t value) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  _counter = value;
  xSemaphoreGive(_mutex);
}

void LEDTask::getStatus(bool &ledOn, uint32_t &counter) {
  xSemaphoreTake(_mutex, portMAX_DELAY);
  ledOn = _ledOn;
  counter = _counter;
  xSemaphoreGive(_mutex);
}
// Ende von src/LEDTask.cpp