#include "TaskBase.h"
#include <Arduino.h>

TaskBase::TaskBase(const char* name, uint32_t stackSize, UBaseType_t prio, BaseType_t core)
  : _name(name), _stackSize(stackSize), _prio(prio), _core(core),
    _taskHandle(nullptr), _mutex(nullptr), _running(false)
{
  _mutex = xSemaphoreCreateMutex();
}

TaskBase::~TaskBase() {
  stop();
  if (_mutex) {
    vSemaphoreDelete(_mutex);
    _mutex = nullptr;
  }
}

void TaskBase::begin() {
  if (_taskHandle) return;
  _running = true;
  xTaskCreatePinnedToCore(TaskBase::taskEntry, _name, _stackSize, this, _prio, &_taskHandle, _core);
}

void TaskBase::stop() {
  if (!_taskHandle) return;
  _running = false;
  // Warten kurz damit taskLoop sauber aussteigen kann
  vTaskDelay(pdMS_TO_TICKS(10));
  if (_taskHandle) {
    vTaskDelete(_taskHandle);
    _taskHandle = nullptr;
  }
}

void TaskBase::taskEntry(void *param) {
  TaskBase *self = static_cast<TaskBase*>(param);
  if (!self) { vTaskDelete(nullptr); return; }
  self->taskLoop();
  vTaskDelete(nullptr);
}

void TaskBase::lock() {
  if (_mutex) xSemaphoreTake(_mutex, portMAX_DELAY);
}

void TaskBase::unlock() {
  if (_mutex) xSemaphoreGive(_mutex);
}
