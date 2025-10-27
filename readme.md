![RTOS-Komplex Logo](logo.png)

# RTOS-Komplex

Kurzbeschreibung  
RTOS-Komplex ist ein strukturiertes C++ Projekt für ESP32 (PlatformIO / Arduino) das FreeRTOS-Tasks in klar getrennten Klassen organisiert. Ziel ist ein wartbares, erweiterbares Beispiel für embedded Software mit realen Bausteinen: LED-Blinker, ADC-Logging und OLED-Anzeige.

Hauptmerkmale
- Saubere Klassenstruktur: jede Task in eigener *.h / *.cpp Datei.  
- Gemeinsame Basis-Klasse TaskBase für Task-Start/Stop, Mutex und Lifecycle.  
- Drei konkrete Tasks:
  - LEDTask: GPIO18 blinkt; einstellbare Frequenz; Zähler; Statusabfrage.  
  - AnalogTask: periodisches ADC-Lesen (GPIO4), Umrechnung in physikalische Einheit, CSV-Logging in LittleFS mit 2‑File-Ringbuffer (~1000 Zeilen pro File).  
  - DisplayTask: SH1106 128×64 I2C OLED (U8g2) zeigt LED-Status/Zähler und Zeit/Physikalwert.  
- Konfigurierbare Stackgrößen, Prioritäten und Core-Zuordnung pro Task.

---

## Projektstruktur

- src/
  - TaskBase.h / TaskBase.cpp
  - LEDTask.h / LEDTask.cpp
  - AnalogTask.h / AnalogTask.cpp
  - DisplayTask.h / DisplayTask.cpp
  - main.cpp
- platformio.ini
- README.md (dies)
- LICENSE (MIT)
- logo.png

---

## Schnellstart

1. Repository klonen.  
2. Öffne das Projekt in VS Code mit PlatformIO.  
3. Prüfe platformio.ini und passe `board` an falls nötig.  
4. Build starten; PlatformIO lädt Bibliotheken automatisch.  
5. Upload via PlatformIO → Upload.

---

## Standard Verkabelung

- LED: GPIO18 → LED (+Vorwiderstand) → GND  
- ADC: GPIO4 als ADC-Eingang (ADCx, boardabhängig prüfen)  
- I2C OLED SH1106: SDA = 21, SCL = 22, VCC = 3.3V, GND = GND, Adresse 0x3C (anpassbar)

---

## Task-Ressourcen (aktuelle Defaults)

- LEDTask  
  - Stack: 4 KB  
  - Priorität: 1  
  - Core: 1  
  - Default-Konstruktor: `LEDTask ledTask;` (nutzt pin=18 und obige Defaults)

- AnalogTask  
  - Stack: 8 KB  
  - Priorität: 2  
  - Core: 1  
  - Default-Konstruktor: `AnalogTask analogTask;` (nutzt adcPin=4 und obige Defaults)

- DisplayTask  
  - Stack: 12 KB  
  - Priorität: 3  
  - Core: 0  
  - Default-Konstruktor: `DisplayTask displayTask(&ledTask, &analogTask);` (nutzt SDA=21, SCL=22, addr=0x3C und obige Defaults)

Hinweis: Stackgrößen, Prioritäten und Core-Zuweisungen sind bewusst gewählt: DisplayTask bekommt mehr Stack und höhere Priorität wegen Font/Buffer-Bedarf; Mess- und LED-Tasks laufen zusammen auf Core 1. Passe nach Bedarf für dein Board an.

---

## API Übersicht (Kurz)

LEDTask
- begin() — Task starten  
- setFrequencyHz(float hz) — Blinkfrequenz setzen  
- setCounter(uint32_t value) — Zähler setzen  
- getStatus(bool &ledOn, uint32_t &counter) — Status abfragen

AnalogTask
- begin() — Task starten  
- setCycleMs(uint32_t ms) — Messzyklus setzen  
- setConversion(float factor, const std::string &unit) — Umrechnungsfaktor und Einheit setzen  
- enableRecording(bool enable) — CSV-Logging an/aus  
- getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut) — letzter Messwert

DisplayTask
- DisplayTask(LEDTask *led, AnalogTask *analog, int sda = 21, int scl = 22, uint8_t addr = 0x3C, uint32_t stackSize = 12288, UBaseType_t prio = 3, BaseType_t core = 0)  
- begin() — I2C und Display initialisieren, dann Task starten

Beispiel:
```cpp
LEDTask ledTask;                     // verwendet Defaults
AnalogTask analogTask;               // verwendet Defaults
DisplayTask displayTask(&ledTask, &analogTask); // verwendet Defaults

void setup() {
  Serial.begin(115200);
  ledTask.begin();
  analogTask.begin();
  displayTask.begin();
}
