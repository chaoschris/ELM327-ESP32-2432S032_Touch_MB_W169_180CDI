# Mercedes W169 OBD2 Touch-Dashboard (ESP32-2432S032C / 3,2" CYD Kapazitiv)

Ein kompaktes Echtzeit-OBD2-Dashboard auf Basis des **ESP32-2432S032C** (3,2 Zoll Cheap Yellow Display mit ST7789 IPS-Panel und kapazitivem GT911-Touchscreen) für die **Mercedes-Benz A-Klasse (W169, z. B. 180 CDI)** über einen Bluetooth-ELM327-Adapter.

> **Hinweis:** Dies ist die kapazitive 3,2"-Variante (`ESP32-2432S032C`, `ST7789`, `GT911`-Touch). Die resistive 2,8"-Version (`ESP32-2432S028R`, `ILI9341`, `XPT2046`) findest du im Schwester-Repository `ELM327_-ESP32-2432S028R_Touch`.

## Funktionen
* **12 frei belegbare Sensor-Kacheln** im 4×3-Raster (320×240 Pixel Querformat)
* **Kapazitive Touch-Umschaltung:** Durch Antippen einer Kachel wird direkt zum nächsten Sensor gewechselt
* **Dauerhafte Speicherung:** Die gewählte Belegung bleibt dank ESP32 `Preferences` (NVS) auch nach dem Ausschalten erhalten
* **Start-Logo (`oelprinz.org`):** 3-sekündiger Splashscreen beim Einschalten
* **Verbindungs-Countdown:** Mehrstufiger Bluetooth-Verbindungsaufbau mit Live-Sekundenzähler und integriertem Schreibtisch-Demo-Modus (`DEMO_MODE`)
* **Farbliche Warnstufen:** Automatische Hervorhebung bei kritischen Werten (Drehzahl, Kühlmittel, Öltemperatur, Ladedruck, Raildruck, Batteriespannung)

## Unterstützte Sensoren (12 Stück)
1. Motordrehzahl (`U/min`)
2. Geschwindigkeit (`km/h`)
3. Kühlmitteltemperatur (`°C`)
4. Motorlast (`%`)
5. Relativer Ladedruck (`bar`)
6. Absoluter Ansaugdruck (`kPa`)
7. Ansauglufttemperatur (`°C`)
8. Common-Rail-Druck (`bar`)
9. Batteriespannung (`Volt`)
10. Luftmassenmesser / MAF (`g/s`)
11. Motoröltemperatur (`°C`)
12. Drosselklappenstellung (`%`)

## Hardware-Pinout (`ESP32-2432S032C`)
* **Display (ST7789, HSPI):** `MOSI = 13`, `MISO = 12`, `SCK = 14`, `CS = 15`, `DC = 2`, `BL = 27`
* **Touchscreen (GT911, I2C):** `SDA = 33`, `SCL = 32`, `RST = 25`, `INT = 21`

## Benötigte Arduino-Bibliotheken
* **GFX Library for Arduino** (`Arduino_GFX_Library`)
* **bb_captouch** (Larry Bank)
* **ELMduino** (PowerBroker2)

## Installation & Einrichtung
1. Repository klonen oder herunterladen.
2. `w169_obd2_dashboard/w169_obd2_dashboard.ino` in der Arduino IDE öffnen.
3. In der `config.h` bei Bedarf `ELM_BT_NAME` und `ELM_BT_PIN` anpassen sowie für den Fahrzeugeinsatz `DEMO_MODE 0` prüfen.
4. Als Board **ESP32 Dev Module** auswählen und flashen.
