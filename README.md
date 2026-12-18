<div align="center">

**🇩🇪 Deutsch** | [🇬🇧 English](README_EN.md)

# 🚗 Mercedes W169 OBD2 Touch-Dashboard
### Echtzeit-Telemetrie auf dem ESP32-2432S032C (3,2" CYD Kapazitiv)

[![Hardware](https://shields.io)](#hardware-spezifikationen-esp32-2432s032c)
[![Display](https://shields.io)](#hardware-spezifikationen-esp32-2432s032c)
[![Touch](https://shields.io)](#hardware-spezifikationen-esp32-2432s032c)
[![Fahrzeug](https://shields.io)](#unterstützte-sensoren)
[![Lizenz](https://shields.io)](LICENSE)

Ein kompaktes Echtzeit-OBD2-Dashboard auf Basis des **ESP32-2432S032C** (3,2 Zoll *Cheap Yellow Display* mit ST7789 IPS-Panel und kapazitivem GT911-Touchscreen) für die **Mercedes-Benz A-Klasse (W169, z. B. 180 CDI / OM640)** über einen Bluetooth-ELM327-Adapter.

</div>

> [!NOTE]
> Dies ist die **kapazitive 3,2"-Variante** (`ESP32-2432S032C`, `ST7789`, `GT911`-Touch).  
> Die resistive 2,8"-Version (`ESP32-2432S028R`, `ILI9341`, `XPT2046`) findest du im Schwester-Repository `ELM327_-ESP32-2432S028R_Touch`.

---

## ✨ Hauptfunktionen

### 🖥️ Display & Bedienung
* **10 frei belegbare Sensor-Kacheln:** Übersichtliches **5×2-Raster** (`320×240 px` Querformat) – exakt abgestimmt auf die am W169 180 CDI verfügbaren Standard-OBD2-Messwerte.
* **Smart-Swap & Duplikatschutz:** Beim Antippen einer Kachel wechselt sie zum nächsten Sensor; liegt dieser bereits auf einer anderen Kachel, tauschen beide automatisch ihre Plätze. Beim Start prüft der ESP32 zudem den Flash-Speicher auf Duplikate.
* **Optimierte Typografie & Lesbarkeit:** Große, zentrierte Messwerte (`2×3` bis 4-stellig, automatische Anpassung ab 5 Stellen) kombiniert mit vergrößerten, gestochen scharfen Einheiten (`1×2` mit leicht erweitertem Zeichenabstand).
* **Dauerhafte Speicherung & Touch-Reset:** Die gewählte Belegung bleibt dank ESP32 `Preferences` (NVS) erhalten. Durch Antippen des Bildschirms während des 3-sekündigen Start-Logos (`oelprinz.org` / `logo.h`) werden die Werkseinstellungen (inkl. gespeicherter Bluetooth-MAC) wiederhergestellt.

### ⚡ Performance & Konnektivität
* **Bluetooth-MAC-Schnellverbindung:** Beim ersten Verbindungsaufbau ermittelt der ESP32 die MAC-Adresse des ELM327-Adapters per Scan und speichert sie dauerhaft im Flash. Ab dem zweiten Start erfolgt die Verbindung ohne zeitraubenden Namensscan direkt über die gespeicherte MAC-Adresse.
* **High-Speed-Polling:** Dynamische Werte (Drehzahl, Geschwindigkeit, Ladedruck, Ansaugdruck, Raildruck) werden permanent mit maximaler Rate abgefragt; träge Werte (Kühlmittel, Ansaugluft, Batteriespannung) nur alle 3 Sekunden.
* **MAP-Caching:** Gemeinsame Nutzung des Ansaugdruck-PIDs (`0x0B`) für Ladedruck (`bar`) und Ansaugdruck (`kPa`) ohne doppelte CAN-Abfrage.
* **Bus- & Display-Tuning:** ELM327-Timing-Optimierung (`ATAT1` / `ATST0A`) kombiniert mit **40 MHz SPI-Takt** für flüssige Display-Updates.
* **Verbindungs-Countdown & Auto-Demo:** Bluetooth-Verbindungsaufbau mit Live-Sekundenzähler. Wird kein ELM327-Adapter oder Steuergerät gefunden, wechselt das Dashboard automatisch in den Demo-Modus mit realistischen Beispielwerten.

### 🚨 Optische Warnungen & Schaltblitz-LED (mit LDR-Lichtsensor)
* **Farbliche Warnstufen:** Automatische Hervorhebung auf dem Display bei kritischen Werten (Drehzahl, Kühlmittel, Motorlast, Ladedruck, Raildruck, Batteriespannung).
* **Automatische Helligkeitsregelung (LDR):** Der Onboard-Lichtsensor (`GPIO 34`) passt die Helligkeit der RGB-LED mit sanfter Glättung und Gamma-Kurve automatisch an das Umgebungslicht an (`RGB_AUTO_BRIGHTNESS` in `config.h`) – blendfrei bei Nachtfahrten und gut sichtbar bei Tageslicht.
* **Onboard-RGB-LED als Drehzahl-/Schaltblitz-Anzeige** *(Min-/Max-Helligkeit & Gelb-Mischung `RGB_YELLOW_GREEN_RATIO` per PWM in `config.h` anpassbar)*:

| Drehzahlbereich | LED-Farbe | Bedeutung |
| :--- | :---: | :--- |
| `≤ 1250 U/min` | 🟡 **Gelb** | Niedrige Drehzahl |
| `1251 – 2300 U/min` | 🟢 **Grün** | Optimaler Diesel-Drehzahlbereich |
| `2301 – 3000 U/min` | 🟡 **Gelb** | Erhöhte Drehzahl |
| `> 3000 U/min` | 🔴 **Rot** | Schaltempfehlung |

---

## 📊 Unterstützte Sensoren

Das Dashboard unterstützt alle **10 verfügbaren W169-Messwerte**:

| # | Sensor / Messwert | Einheit | Polling-Priorität |
| :---: | :--- | :---: | :--- |
| **1** | Motordrehzahl | `U/min` | ⚡ High (Echtzeit) |
| **2** | Geschwindigkeit | `km/h` | ⚡ High (Echtzeit) |
| **3** | Kühlmitteltemperatur / Wasser *(ungefilterter ECU-Wert)* | `°C` | 🕒 Low (alle 3 Sek.) |
| **4** | Motorlast | `%` | Standard |
| **5** | Relativer Ladedruck | `bar` | ⚡ High (via MAP-Cache) |
| **6** | Absoluter Ansaugdruck | `kPa` | ⚡ High (via MAP-Cache) |
| **7** | Ansauglufttemperatur | `°C` | 🕒 Low (alle 3 Sek.) |
| **8** | Common-Rail-Druck | `bar` | ⚡ High (Echtzeit) |
| **9** | Batteriespannung | `Volt` | 🕒 Low (alle 3 Sek.) |
| **10** | Luftmassenmesser / MAF | `g/s` | Standard |

---

## 🔧 Hardware-Spezifikationen (`ESP32-2432S032C`)

* **Mikrocontroller:** ESP32-D0WDQ6 (ESP-WROOM-32 Modul, Dual-Core Xtensa® 32-Bit LX6 @ 240 MHz)
* **Speicher:** 4 MB SPI Flash, 520 KB SRAM *(kein PSRAM)*
* **Funk:** Wi-Fi 802.11 b/g/n & Bluetooth v4.2 BR/EDR *(Classic für ELM327)* + BLE
* **Display:** 3,2" TFT IPS, `240×320 px` *(im Code auf `320×240` Querformat rotiert)*, Treiber **ST7789** (4-Draht-SPI @ 40 MHz)
* **Touchscreen:** Kapazitives Glaspanel, Controller **GT911** (I2C)
* **USB-UART-Wandler:** CH340C / CH340K *(Micro-USB / USB-C je nach Revision)*
* **Stromversorgung:** 5 V über USB oder 4-Pin JST-1.25mm Buchse (`P1`)

<details>
<summary><b>📌 Vollständiges GPIO-Pinout des Boards anzeigen</b> (hier klicken)</summary>
<br>

| Komponente | Funktion | ESP32 GPIO | Hinweis |
| :--- | :--- | :---: | :--- |
| **Display (ST7789)** | `MOSI` (SDI) | `GPIO 13` | HSPI |
| | `MISO` (SDO) | `GPIO 12` | HSPI |
| | `SCK` (CLK) | `GPIO 14` | HSPI |
| | `CS` | `GPIO 15` | Chip Select |
| | `DC` (RS) | `GPIO 2` | Data/Command |
| | `BL` (Backlight) | `GPIO 27` | ⚠️ **Wichtig:** Nicht GPIO 21 wie beim 2,8"! |
| **Touch (GT911)** | `SDA` | `GPIO 33` | I2C Daten |
| | `SCL` | `GPIO 32` | I2C Takt |
| | `RST` | `GPIO 25` | Touch Reset |
| | `INT` | `GPIO 21` | ⚠️ **Wichtig:** Nicht als Output schalten! |
| **Onboard-Peripherie** | RGB-LED Rot | `GPIO 4` | Low-aktiv (PWM) |
| | RGB-LED Grün | `GPIO 16` | Low-aktiv (PWM) |
| | RGB-LED Blau | `GPIO 17` | Low-aktiv (PWM) |
| | LDR (Lichtsensor) | `GPIO 34` | Analog-Eingang (Input-only, aktive LED-Dimmung) |
| | Lautsprecher / Amp | `GPIO 26` | DAC-Ausgang |
| | SD-Karte (`CS`) | `GPIO 5` | VSPI (`MOSI=23, MISO=19, SCK=18`) |

</details>

---

## 📁 Projektstruktur

```text
ELM327_-ESP32-2432S032C_Touch/
├── .gitignore
├── LICENSE
├── README.md
├── README_EN.md
└── w169_obd2_dashboard/
    ├── w169_obd2_dashboard.ino   # Hauptprogramm & UI-Logik
    ├── config.h                  # Bluetooth-, LED-, LDR- & Demo-Konfiguration
    └── logo.h                    # Start-Logo Bitmap (oelprinz.org)
```

---

## 🚀 Installation & Einrichtung

### 1. Benötigte Arduino-Bibliotheken
Installiere folgende Bibliotheken über den Arduino Library Manager:
* **GFX Library for Arduino** (`Arduino_GFX_Library` von *Moon On Our Nation*)
* **bb_captouch** (von *Larry Bank*)
* **ELMduino** (von *PowerBroker2*)

### 2. Arduino IDE Board-Einstellungen
* **Board:** `ESP32 Dev Module`
* **Upload Speed:** `921600` *(bei Verbindungsproblemen `115200`)*
* **CPU Frequency:** `240MHz (WiFi/BT)`
* **Flash Frequency:** `80MHz` | **Flash Mode:** `DIO` | **Flash Size:** `4MB (32Mb)`
* **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)` *(empfohlen wegen BluetoothSerial + Grafik-Bitmap)*
* **PSRAM:** `Disabled`

### 3. Flashen & Konfigurieren
1. Repository klonen oder als ZIP herunterladen.
2. `w169_obd2_dashboard/w169_obd2_dashboard.ino` in der Arduino IDE öffnen *(die Dateien `config.h` und `logo.h` müssen im selben Ordner liegen)*.
3. In der `config.h` bei Bedarf `ELM_BT_NAME`, `ELM_BT_PIN` sowie `RGB_AUTO_BRIGHTNESS`, `RGB_LED_MIN_BRIGHTNESS`, `RGB_LED_MAX_BRIGHTNESS` und `RGB_YELLOW_GREEN_RATIO` anpassen. *(Mit `DEMO_MODE 0` sucht das Display zuerst nach dem Adapter und wechselt bei Timeout automatisch in den Demo-Modus.)*
4. Oben genannte Board-Einstellungen wählen und Sketch auf den ESP32 flashen.

---

## 📄 Lizenz

Dieses Projekt steht unter der **MIT-Lizenz** – Details siehe [LICENSE](LICENSE).
