# Mercedes W169 OBD2 Touch-Dashboard (ESP32-2432S032C / 3,2" CYD Kapazitiv)

Ein kompaktes Echtzeit-OBD2-Dashboard auf Basis des **ESP32-2432S032C** (3,2 Zoll Cheap Yellow Display mit ST7789 IPS-Panel und kapazitivem GT911-Touchscreen) für die **Mercedes-Benz A-Klasse (W169, z. B. 180 CDI / OM640)** über einen Bluetooth-ELM327-Adapter.

> **Hinweis:** Dies ist die kapazitive 3,2"-Variante (`ESP32-2432S032C`, `ST7789`, `GT911`-Touch). Die resistive 2,8"-Version (`ESP32-2432S028R`, `ILI9341`, `XPT2046`) findest du im Schwester-Repository `ELM327_-ESP32-2432S028R_Touch`.

## Funktionen
* **10 frei belegbare Sensor-Kacheln** im 5×2-Raster (320×240 Pixel Querformat) – exakt abgestimmt auf die am W169 180 CDI verfügbaren Standard-OBD2-Messwerte
* **High-Speed-Polling & MAP-Caching:**
  * Priorisierte Abfrage: Dynamische Werte (Drehzahl, Geschwindigkeit, Ladedruck, Ansaugdruck, Raildruck) werden permanent mit maximaler Rate abgefragt; träge Werte (Kühlmittel, Ansaugluft, Batteriespannung) nur alle 3 Sekunden
  * Gemeinsame Nutzung des Ansaugdruck-PIDs (`0x0B`) für Ladedruck (`bar`) und Ansaugdruck (`kPa`) ohne doppelte CAN-Abfrage
  * ELM327-Timing-Optimierung (`ATAT1` / `ATST0A`) und **40 MHz SPI-Takt** für flüssige Display-Updates
* **Duplikatschutz & automatischer Kachel-Tausch:** Beim Antippen einer Kachel wechselt sie zum nächsten Sensor; liegt dieser bereits auf einer anderen Kachel, tauschen beide automatisch ihre Plätze. Beim Start prüft der ESP32 zudem den Flash-Speicher auf Duplikate
* **Einheitliche, zentrierte Darstellung:** Alle Messwerte (1- bis 4-stellig) werden in einheitlicher Schriftgröße (`1×2`) zentriert dargestellt
* **Onboard-RGB-LED als Drehzahl-/Schaltblitz-Anzeige:**
  * `≤ 1350 U/min`: **Gelb** (niedrige Drehzahl)
  * `1351 – 2100 U/min`: **Grün** (optimaler Diesel-Drehzahlbereich)
  * `2101 – 3000 U/min`: **Gelb** (erhöhte Drehzahl)
  * `> 3000 U/min`: **Rot** (Schaltempfehlung)
  * Gesamthelligkeit (`RGB_LED_BRIGHTNESS`) und Grün-Anteil beim Gelbton (`RGB_YELLOW_GREEN_RATIO`) sind direkt in der `config.h` per PWM einstellbar
* **Dauerhafte Speicherung & Touch-Reset:** Die gewählte Kachel-Belegung bleibt dank ESP32 `Preferences` (NVS) erhalten; durch Antippen des Bildschirms während des Start-Logos werden die Werkseinstellungen wiederhergestellt
* **Start-Logo (`oelprinz.org`):** 3-sekündiger Splashscreen beim Einschalten inklusive Hinweis zur Reset-Funktion (`logo.h`)
* **Verbindungs-Countdown & Auto-Demo-Modus:** Bluetooth-Verbindungsaufbau mit Live-Sekundenzähler; wird kein ELM327-Adapter oder Steuergerät gefunden, wechselt das Dashboard automatisch in den Demo-Modus mit realistischen Beispielwerten
* **Farbliche Warnstufen:** Automatische Hervorhebung auf dem Display bei kritischen Werten (Drehzahl, Kühlmittel, Motorlast, Ladedruck, Raildruck, Batteriespannung)

## Unterstützte Sensoren (10 verfügbare W169-Werte)
1. Motordrehzahl (`U/min`)
2. Geschwindigkeit (`km/h`)
3. Kühlmitteltemperatur / Wasser (`°C`)
4. Motorlast (`%`)
5. Relativer Ladedruck (`bar`)
6. Absoluter Ansaugdruck (`kPa`)
7. Ansauglufttemperatur (`°C`)
8. Common-Rail-Druck (`bar`)
9. Batteriespannung (`Volt`)
10. Luftmassenmesser / MAF (`g/s`)

## Hardware-Spezifikationen (`ESP32-2432S032C`)
* **Mikrocontroller:** ESP32-D0WDQ6 (ESP-WROOM-32 Modul, Dual-Core Xtensa® 32-Bit LX6 @ 240 MHz)
* **Speicher:** 4 MB SPI Flash, 520 KB SRAM (kein PSRAM)
* **Funk:** Wi-Fi 802.11 b/g/n & Bluetooth v4.2 BR/EDR (Classic für ELM327) + BLE
* **Display:** 3,2 Zoll TFT IPS, Auflösung 240×320 Pixel (im Code auf 320×240 Querformat rotiert), Treiber-IC **ST7789** (4-Draht-SPI @ 40 MHz)
* **Touchscreen:** Kapazitives Glaspanel, Controller-IC **GT911** (I2C)
* **USB-UART-Wandler:** CH340C / CH340K (Micro-USB / USB-C je nach Revision)
* **Stromversorgung:** 5 V über USB oder 4-Pin JST-1.25mm Buchse (`P1`)

### Vollständiges GPIO-Pinout des Boards

| Komponente | Funktion | ESP32 GPIO | Hinweis |
| :--- | :--- | :--- | :--- |
| **Display (ST7789)** | `MOSI` (SDI) | `GPIO 13` | HSPI |
| | `MISO` (SDO) | `GPIO 12` | HSPI |
| | `SCK` (CLK) | `GPIO 14` | HSPI |
| | `CS` | `GPIO 15` | Chip Select |
| | `DC` (RS) | `GPIO 2` | Data/Command |
| | `BL` (Backlight) | `GPIO 27` | **Wichtig:** Nicht GPIO 21 wie beim 2,8"! |
| **Touch (GT911)** | `SDA` | `GPIO 33` | I2C Daten |
| | `SCL` | `GPIO 32` | I2C Takt |
| | `RST` | `GPIO 25` | Touch Reset |
| | `INT` | `GPIO 21` | **Wichtig:** Nicht als Output schalten! |
| **Onboard-Peripherie** | RGB-LED Rot | `GPIO 4` | Low-aktiv (PWM) |
| | RGB-LED Grün | `GPIO 16` | Low-aktiv (PWM) |
| | RGB-LED Blau | `GPIO 17` | Low-aktiv (PWM) |
| | LDR (Lichtsensor) | `GPIO 34` | Analog-Eingang (Input-only) |
| | Lautsprecher / Amp | `GPIO 26` | DAC-Ausgang |
| | SD-Karte (`CS`) | `GPIO 5` | VSPI (`MOSI=23, MISO=19, SCK=18`) |

## Projektstruktur
```text
ELM327_-ESP32-2432S032C_Touch/
├── .gitignore
├── LICENSE
├── README.md
└── w169_obd2_dashboard/
    ├── w169_obd2_dashboard.ino
    ├── config.h
    └── logo.h
```

## Benötigte Arduino-Bibliotheken
* **GFX Library for Arduino** (`Arduino_GFX_Library` von Moon On Our Nation)
* **bb_captouch** (von Larry Bank)
* **ELMduino** (von PowerBroker2)

## Arduino IDE Board-Einstellungen
* **Board:** `ESP32 Dev Module`
* **Upload Speed:** `921600` (bei Verbindungsproblemen `115200`)
* **CPU Frequency:** `240MHz (WiFi/BT)`
* **Flash Frequency:** `80MHz`
* **Flash Mode:** `DIO`
* **Flash Size:** `4MB (32Mb)`
* **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)` *(empfohlen wegen BluetoothSerial + Grafik-Bitmap)*
* **PSRAM:** `Disabled`

## Installation & Einrichtung
1. Repository klonen oder herunterladen.
2. `w169_obd2_dashboard/w169_obd2_dashboard.ino` in der Arduino IDE öffnen (die Dateien `config.h` und `logo.h` müssen im selben Ordner liegen).
3. In der `config.h` bei Bedarf `ELM_BT_NAME`, `ELM_BT_PIN` sowie `RGB_LED_BRIGHTNESS` und `RGB_YELLOW_GREEN_RATIO` anpassen (mit `DEMO_MODE 0` sucht das Display zuerst nach dem Adapter und wechselt bei Timeout automatisch in den Demo-Modus).
4. Oben genannte Board-Einstellungen wählen und Sketch auf den ESP32 flashen.

## Lizenz
Dieses Projekt steht unter der **MIT-Lizenz** – Details siehe [LICENSE](LICENSE).
