#include "LEDTask.h"
#include <Arduino.h>

LEDTask::LEDTask(int pin, uint32_t stackSize, UBaseType_t prio, BaseType_t core)
  : TaskBase("LEDTask", stackSize, prio, core),
    _pin(pin), _freqHz(1.0f), _counter(0), _ledOn(false)
{
}

void LEDTask::taskLoop() {
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, LOW);
  TickType_t lastWake = xTaskGetTickCount();

  while (_running) {
    lock();
    float localFreq = _freqHz;
    unlock();

    if (localFreq <= 0.0f) localFreq = 1.0f;
    uint32_t halfPeriodMs = (uint32_t)(500.0f / localFreq);

    // toggle
    _ledOn = !_ledOn;
    digitalWrite(_pin, _ledOn ? HIGH : LOW);

    if (_ledOn) {
      lock();
      _counter++;
      unlock();
    }

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(halfPeriodMs));
  }
}

void LEDTask::setFrequencyHz(float hz) {
  lock();
  _freqHz = hz;
  unlock();
}

void LEDTask::setCounter(uint32_t value) {
  lock();
  _counter = value;
  unlock();
}

void LEDTask::getStatus(bool &ledOn, uint32_t &counter) {
  lock();
  ledOn = _ledOn;
  counter = _counter;
  unlock();
}
