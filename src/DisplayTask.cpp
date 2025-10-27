#include "DisplayTask.h"
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// U8g2 for SH1106 hardware I2C (full buffer)
static U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

DisplayTask::DisplayTask(LEDTask *led, AnalogTask *analog, int sda, int scl, uint8_t addr,
                         uint32_t stackSize, UBaseType_t prio, BaseType_t core)
  : TaskBase("DisplayTask", stackSize, prio, core),
    _led(led), _analog(analog), _i2cSda(sda), _i2cScl(scl), _i2cAddr(addr)
{
}

void DisplayTask::begin() {
  Wire.begin(_i2cSda, _i2cScl);
  u8g2.begin();
  TaskBase::begin();
}

void DisplayTask::taskLoop() {
  TickType_t lastWake = xTaskGetTickCount();

  while (_running) {
    bool ledOn = false;
    uint32_t counter = 0;
    if (_led) _led->getStatus(ledOn, counter);

    uint64_t tsMs = 0;
    float value = 0.0f;
    std::string unit;
    if (_analog) _analog->getLatestValue(tsMs, value, unit);

    char line1[64];
    snprintf(line1, sizeof(line1), "LED: %s Count:%lu", ledOn ? "ON  " : "OFF", (unsigned long)counter);

    char line2[64];
    uint64_t s = tsMs / 1000ULL;
    snprintf(line2, sizeof(line2), "T:%llus Val: %.3f %s", (unsigned long long)s, value, unit.c_str());

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 12, line1);
    u8g2.drawStr(0, 28, line2);
    u8g2.sendBuffer();

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(500));
  }
}
