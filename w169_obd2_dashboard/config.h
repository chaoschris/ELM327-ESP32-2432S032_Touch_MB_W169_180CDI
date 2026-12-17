#ifndef CONFIG_H
#define CONFIG_H

// --- Test-Modus für den Schreibtisch (1 = ohne Auto/ELM327 starten, 0 = normaler Betrieb) ---
#define DEMO_MODE 0

// --- Bluetooth Einstellungen ---
#define ELM_BT_NAME        "OBDII"   // Bluetooth-Name des ELM327-Adapters
#define ELM_BT_PIN         "1234"    // Standard-PIN ("1234" oder "0000")
#define ESP_DEVICE_NAME    "W169_OBD_Display"
#define BT_CONNECT_RETRIES 3         // Anzahl der Verbindungsversuche

// --- OBD2 Protokoll (Mercedes W169 180 CDI) ---
#define OBD_PROTOCOL     ISO_15765_11_BIT_500_KBAUD
#define OBD_TIMEOUT_MS   5000        // Erhöht auf 5000 ms für langsameres Steuergerät-Wakeup

// --- Display Pinout für ESP32-2432S032C (3,2 Zoll Kapazitiv) ---
#define TFT_BL   27  // Backlight liegt beim 3.2" fest auf GPIO 27
#define TFT_DC    2
#define TFT_CS   15
#define TFT_SCK  14
#define TFT_MOSI 13
#define TFT_MISO 12
#define TFT_ROTATION 1 // 1 = Querformat (320x240)

// --- Touchscreen Pinout (GT911 I2C am ESP32-2432S032C) ---
#define TOUCH_SDA 33
#define TOUCH_SCL 32
#define TOUCH_RST 25
#define TOUCH_INT 21

// --- Ausschließlich beim W169 180 CDI verfügbare OBD2-Sensoren (10 Stück) ---
enum SensorType {
  SENS_RPM = 0,       // Motordrehzahl (U/min)
  SENS_SPEED,         // Geschwindigkeit (km/h)
  SENS_COOLANT,       // Kühlmitteltemperatur / Wasser (Grad C)
  SENS_LOAD,          // Motorlast (%)
  SENS_BOOST_BAR,     // Relativer Ladedruck (bar)
  SENS_MAP_KPA,       // Absoluter Ansaugdruck (kPa)
  SENS_INTAKE_TEMP,   // Ansauglufttemperatur (Grad C)
  SENS_RAIL_BAR,      // Common-Rail-Druck (bar)
  SENS_BATTERY,       // Batteriespannung (Volt)
  SENS_MAF,           // Luftmassenmesser / MAF (g/s)
  SENSOR_COUNT        // Gesamtanzahl (automatisch 10)
};

// --- Standard-Belegung beim allerersten Start (alle 10 Werte im 5x2 Raster) ---
const SensorType DEFAULT_TILE_SENSORS[10] = {
  SENS_RPM,          // Kachel 0 (oben links)
  SENS_SPEED,        // Kachel 1
  SENS_COOLANT,      // Kachel 2
  SENS_LOAD,         // Kachel 3
  SENS_BOOST_BAR,    // Kachel 4 (oben rechts)
  SENS_MAP_KPA,      // Kachel 5 (unten links)
  SENS_INTAKE_TEMP,  // Kachel 6
  SENS_RAIL_BAR,     // Kachel 7
  SENS_BATTERY,      // Kachel 8
  SENS_MAF           // Kachel 9 (unten rechts)
};

// --- Warnschwellenwerte & Kalibrierung ---
#define ATMOSPHERIC_KPA     100.0
#define WARN_RPM_MAX       4000.0
#define WARN_COOLANT_MAX    105.0
#define WARN_LOAD_MAX        85.0
#define WARN_BOOST_HIGH       1.1
#define WARN_RAIL_HIGH     1450.0
#define WARN_BATT_MIN        12.2

#endif
