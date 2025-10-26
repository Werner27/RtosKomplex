#include "DisplayTask.h"
#include <Arduino.h>
#include <Wire.h>
// Eine SH1106 Bibliothek wird angenommen; hier ein generischer Aufruf
#include <U8g2lib.h>

// U8g2 setup for SH1106 128x64 I2C
// Anpassung: je nach verwendeter Bibliothek muss Konstruktor ggf. geändert werden
// Beispiel: U8G2_SH1106_128X64_NONAME_F_HW_I2C(rotation, reset, clock, data)
static U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /*reset=*/ U8X8_PIN_NONE);

DisplayTask::DisplayTask(LEDTask *led, AnalogTask *analog, int sda, int scl, uint8_t addr)
  : _led(led), _analog(analog), _taskHandle(nullptr),
    _i2cSda(sda), _i2cScl(scl), _i2cAddr(addr)
{} 

DisplayTask::~DisplayTask() {
  if (_taskHandle) vTaskDelete(_taskHandle);
}

void DisplayTask::begin() {
  Wire.begin(_i2cSda, _i2cScl);
  u8g2.begin();
  xTaskCreatePinnedToCore(DisplayTask::taskEntry, "DisplayTask", 8192, this, 1, &_taskHandle, 1);
}

void DisplayTask::taskEntry(void *param) {
  DisplayTask *self = static_cast<DisplayTask*>(param);
  self->taskLoop();
  vTaskDelete(nullptr);
}

void DisplayTask::taskLoop() {
  TickType_t lastWake = xTaskGetTickCount();
  while (true) {
    // Hole Werte aus LEDTask und AnalogTask
    bool ledOn;
    uint32_t counter;
    _led->getStatus(ledOn, counter);

    uint64_t tsMs;
    float value;
    std::string unit;
    _analog->getLatestValue(tsMs, value, unit);

    // Anzeigeformat vorbereiten
    char buf1[64];
    snprintf(buf1, sizeof(buf1), "LED: %s  Count:%lu", ledOn ? "ON " : "OFF", (unsigned long)counter);

    char buf2[64];
    uint64_t s = tsMs / 1000ULL;
    snprintf(buf2, sizeof(buf2), "T:%llus  Val: %.3f %s", (unsigned long long)s, value, unit.c_str());

    // Rendern mit u8g2
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 12, buf1);
    u8g2.drawStr(0, 28, buf2);
    // ggf. weitere Zeilen für Rohdaten / Status
    u8g2.sendBuffer();

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(500));
  }
}
// Ende von src/DisplayTask.cpp