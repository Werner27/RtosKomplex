#include <Arduino.h>
#include "LEDTask.h"
#include "AnalogTask.h"
#include "DisplayTask.h"

// Minimaler Setup / Loop: nur Objektinitialisierung und Idle loop
LEDTask ledTask;
AnalogTask analogTask;
DisplayTask displayTask(&ledTask, &analogTask);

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