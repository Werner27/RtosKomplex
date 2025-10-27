#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

class TaskBase {
public:
  TaskBase(const char* name, uint32_t stackSize = 4096, UBaseType_t prio = 1, BaseType_t core = 1);
  virtual ~TaskBase();

  // Start / Stop — als virtual deklarieren, damit Ableitungen override verwenden können
  virtual void begin();
  virtual void stop();

protected:
  // Einstiegspunkt (statisch für xTaskCreate)
  static void taskEntry(void *param);

  // von abgeleiteten Klassen zu implementieren
  virtual void taskLoop() = 0;

  // Mutex-Hilfen für abgeleitete Klassen
  void lock();
  void unlock();

  // Task-Parameter und Synchronisation
  const char* _name;
  uint32_t _stackSize;
  UBaseType_t _prio;
  BaseType_t _core;

  TaskHandle_t _taskHandle;
  SemaphoreHandle_t _mutex;
  volatile bool _running;
};
