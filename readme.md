![RTOS-Komplex Logo](docs/logo.png)

# RTOS-Komplex

Kurzbeschreibung  
Ein strukturiertes ESP32 C++ Projekt für PlatformIO / Visual Studio Code mit drei FreeRTOS-Tasks, sauber in Klassen gekapselt und jeweils in eigenen Header- und Implementationsdateien organisiert:

- **LEDTask**: Blinkende LED (GPIO18) mit einstellbarer Frequenz und Zähler, Statusabfrage.  
- **AnalogTask**: Zyklisches ADC-Lesen (GPIO4), Umrechnung in physikalische Größe, CSV-Logging in LittleFS mit 2‑File-Ringbuffer (je ~1000 Zeilen).  
- **DisplayTask**: SH1106 128x64 I2C OLED Anzeige von LED- und Sensorwerten.

---

## Repository Struktur

- src/main.cpp — Minimaler Programmeinstieg, Initialisierung der Klassen  
- src/LEDTask.h / src/LEDTask.cpp — LED-Task  
- src/AnalogTask.h / src/AnalogTask.cpp — ADC-Task + Logging  
- src/DisplayTask.h / src/DisplayTask.cpp — Display-Task (U8g2 / SH1106)  
- platformio.ini — Build- und Bibliothekskonfiguration  
- README.md — Diese Datei  
- LICENSE — MIT License  
- logo.png — Projektlogo (bitte in Repo-Wurzel ablegen)

---

## Schnellstart

1. Repository klonen.  
2. Öffne das Projekt in Visual Studio Code mit PlatformIO.  
3. Passe bei Bedarf das Board in platformio.ini an (z. B. `board = esp32doit-devkit-v1`).  
4. Build starten, Bibliotheken werden automatisch geladen.  
5. Hochladen über PlatformIO Upload.

---

## Verkabelung

- **LED**: GPIO18 → LED (+Vorwiderstand) → GND  
- **ADC**: GPIO4 als ADC-Eingang (ADC1_CH0)  
- **I2C OLED SH1106**: SDA = 21, SCL = 22, VCC = 3.3V, GND = GND, I2C-Adresse 0x3C (anpassbar)

---

## API Beispiele

LEDTask
- **begin()** — Task starten  
- **setFrequencyHz(float hz)** — Blinkfrequenz setzen  
- **setCounter(uint32_t value)** — Zähler setzen  
- **getStatus(bool &ledOn, uint32_t &counter)** — Status abfragen

AnalogTask
- **begin()** — Task starten  
- **setCycleMs(uint32_t ms)** — Messzyklus setzen  
- **setConversion(float factor, const std::string &unit)** — Umrechnungsfaktor und Einheit setzen  
- **enableRecording(bool enable)** — CSV-Aufzeichnung ein/aus  
- **getLatestValue(uint64_t &timestampMs, float &value, std::string &unitOut)** — letzter Messwert mit Zeitstempel

DisplayTask
- **DisplayTask(LEDTask *led, AnalogTask *analog, int sda = 21, int scl = 22, uint8_t addr = 0x3C)** — Konstruktor erwartet Pointer auf LEDTask und AnalogTask  
- **begin()** — Task starten

Beispielcode
```cpp
ledTask.setFrequencyHz(2.0f);
ledTask.setCounter(0);
analogTask.setCycleMs(200);
analogTask.setConversion(1.0f, "V");
analogTask.enableRecording(true);
