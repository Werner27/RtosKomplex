#include <Arduino.h>
#include "LEDTask.h"
#include "AnalogTask.h"
#include "DisplayTask.h"

/// LEDTask: stack 4KB, prio 1, core 1
LEDTask ledTask(18, 4096, 1, 1);

// AnalogTask: stack 8KB, prio 2, core 1
AnalogTask analogTask(4, 8192, 2, 1);

// DisplayTask: stack 12KB, prio 3, core 0 (höchste Priorität / größter Stack)
DisplayTask displayTask(&ledTask, &analogTask, 21, 22, 0x3C, 12288, 3, 0);

void setup() {
  Serial.begin(115200);
  delay(100);

  // Initialisierungen in den Klassen (erstellt FreeRTOS-Tasks intern)
  ledTask.begin();
  analogTask.begin();
  displayTask.begin();
}

void loop() {
  // absichtlich minimal: alle Arbeiten laufen in FreeRTOS-Tasks innerhalb der Klassen
  vTaskDelay(pdMS_TO_TICKS(1000));
}
// Ende von src/main.cpp