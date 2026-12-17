#include <SPI.h>
#include <Preferences.h>
#include <BluetoothSerial.h>
#include <Arduino_GFX_Library.h>
#include <bb_captouch.h>
#include "ELMduino.h"
#include "config.h"
#include "logo.h"

// --- Farbdefinitionen (RGB565) ---
#define BLACK     0x0000
#define WHITE     0xFFFF
#define RED       0xF800
#define GREEN     0x07E0
#define CYAN      0x07FF
#define YELLOW    0xFFE0
#define ORANGE    0xFD20
#define DARKGREY  0x7BEF
#define LIGHTGREY 0xC618

// --- Anzahl der Kacheln ---
#define TILE_COUNT 12

// --- Globale Objekte ---
BluetoothSerial SerialBT;
ELM327 myELM327;
Preferences prefs;

// Display (HSPI) - ST7789 IPS für ESP32-2432S032C
SPIClass displaySPI(HSPI);
Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, TFT_MISO, &displaySPI, false);
Arduino_GFX *gfx = new Arduino_ST7789(bus, GFX_NOT_DEFINED, TFT_ROTATION, true /* IPS */);

// Kapazitiver Touchscreen (GT911 über I2C)
BBCapTouch bbct;
TOUCHINFO ti;

struct GaugeTile {
  int x;
  int y;
  int w;
  int h;
  SensorType sensor;
  const char* title;
  const char* unit;
  int decimals;
  float lastValue;
};

// 4 Spalten x 3 Zeilen = 12 Kacheln (je 75x74 Pixel auf 320x240)
GaugeTile tiles[TILE_COUNT] = {
  // Reihe 1 (y = 4)
  { 4,   4,   75, 74, SENS_RPM, "", "", 0, -999 },
  { 83,  4,   75, 74, SENS_RPM, "", "", 0, -999 },
  { 162, 4,   75, 74, SENS_RPM, "", "", 0, -999 },
  { 241, 4,   75, 74, SENS_RPM, "", "", 0, -999 },
  // Reihe 2 (y = 83)
  { 4,   83,  75, 74, SENS_RPM, "", "", 0, -999 },
  { 83,  83,  75, 74, SENS_RPM, "", "", 0, -999 },
  { 162, 83,  75, 74, SENS_RPM, "", "", 0, -999 },
  { 241, 83,  75, 74, SENS_RPM, "", "", 0, -999 },
  // Reihe 3 (y = 162)
  { 4,   162, 75, 74, SENS_RPM, "", "", 0, -999 },
  { 83,  162, 75, 74, SENS_RPM, "", "", 0, -999 },
  { 162, 162, 75, 74, SENS_RPM, "", "", 0, -999 },
  { 241, 162, 75, 74, SENS_RPM, "", "", 0, -999 }
};

int activeTileIndex = 0;
unsigned long lastTouchTime = 0;

// --- Variablen für den Verbindungs-Countdown ---
volatile bool countdownActive = false;
volatile int countdownSeconds = 0;
volatile int currentAttempt = 1;

// Background-Task auf Core 1 für den sichtbaren Sekunden-Zähler
void countdownTask(void *parameter) {
  int lastShownSec = -1;
  int lastShownAttempt = -1;

  while (countdownActive) {
    if (countdownSeconds != lastShownSec || currentAttempt != lastShownAttempt) {
      lastShownSec = countdownSeconds;
      lastShownAttempt = currentAttempt;

      gfx->fillRect(15, 60, 290, 55, BLACK);
      gfx->setTextSize(2);
      gfx->setTextColor(YELLOW);
      gfx->setCursor(15, 60);
      gfx->printf("Versuch %d/%d", currentAttempt, BT_CONNECT_RETRIES);

      gfx->setTextColor(CYAN);
      gfx->setCursor(15, 88);
      gfx->printf("Timeout in: %2d s", countdownSeconds);
    }

    vTaskDelay(pdMS_TO_TICKS(1000));
    if (countdownSeconds > 0) {
      countdownSeconds--;
    }
  }
  vTaskDelete(NULL);
}

// --- Start-Logo anzeigen (3 Sekunden) ---
void showSplashLogo() {
  gfx->fillScreen(BLACK);
  int x = (320 - LOGO_WIDTH) / 2;
  int y = (240 - LOGO_HEIGHT) / 2;
  gfx->drawBitmap(x, y, oelprinz_logo, LOGO_WIDTH, LOGO_HEIGHT, WHITE);
  delay(3000);
  gfx->fillScreen(BLACK);
}

// --- Metadaten für eine einzelne Kachel aktualisieren ---
void applySensorMetadata(int i) {
  tiles[i].lastValue = -999;
  switch (tiles[i].sensor) {
    case SENS_RPM:         tiles[i].title = "DREHZ.";  tiles[i].unit = "U/min"; tiles[i].decimals = 0; break;
    case SENS_SPEED:       tiles[i].title = "TEMPO";   tiles[i].unit = "km/h";  tiles[i].decimals = 0; break;
    case SENS_COOLANT:     tiles[i].title = "WASSER";  tiles[i].unit = "Grad";  tiles[i].decimals = 0; break;
    case SENS_LOAD:        tiles[i].title = "LAST";    tiles[i].unit = "%";     tiles[i].decimals = 0; break;
    case SENS_BOOST_BAR:   tiles[i].title = "LADE.";   tiles[i].unit = "bar";   tiles[i].decimals = 1; break;
    case SENS_MAP_KPA:     tiles[i].title = "ANSAUG";  tiles[i].unit = "kPa";   tiles[i].decimals = 0; break;
    case SENS_INTAKE_TEMP: tiles[i].title = "LUFT";    tiles[i].unit = "Grad";  tiles[i].decimals = 0; break;
    case SENS_RAIL_BAR:    tiles[i].title = "RAIL";    tiles[i].unit = "bar";   tiles[i].decimals = 0; break;
    case SENS_BATTERY:     tiles[i].title = "BATT.";   tiles[i].unit = "Volt";  tiles[i].decimals = 1; break;
    case SENS_MAF:         tiles[i].title = "MAF";     tiles[i].unit = "g/s";   tiles[i].decimals = 1; break;
    case SENS_OIL_TEMP:    tiles[i].title = "OEL";     tiles[i].unit = "Grad";  tiles[i].decimals = 0; break;
    case SENS_THROTTLE:    tiles[i].title = "DROSS.";  tiles[i].unit = "%";     tiles[i].decimals = 0; break;
    default: break;
  }
}

// --- Gespeicherte Kachel-Belegung aus dem Flash laden ---
void loadTileConfigs() {
  prefs.begin("w169_obd", true);
  for (int i = 0; i < TILE_COUNT; i++) {
    char key[10];
    sprintf(key, "tile_%d", i);
    int savedSensor = prefs.getInt(key, (int)DEFAULT_TILE_SENSORS[i]);
    if (savedSensor < 0 || savedSensor >= SENSOR_COUNT) {
      savedSensor = (int)DEFAULT_TILE_SENSORS[i];
    }
    tiles[i].sensor = (SensorType)savedSensor;
    applySensorMetadata(i);
  }
  prefs.end();
}

// --- Neue Sensorwahl einer Kachel dauerhaft speichern ---
void saveTileSensor(int index, SensorType sensor) {
  prefs.begin("w169_obd", false);
  char key[10];
  sprintf(key, "tile_%d", index);
  prefs.putInt(key, (int)sensor);
  prefs.end();
}

// --- Einzelne Kachel komplett neu zeichnen ---
void drawSingleTileFrame(int i) {
  gfx->fillRect(tiles[i].x, tiles[i].y, tiles[i].w, tiles[i].h, BLACK);
  gfx->drawRoundRect(tiles[i].x, tiles[i].y, tiles[i].w, tiles[i].h, 5, DARKGREY);
  gfx->drawFastHLine(tiles[i].x, tiles[i].y + 16, tiles[i].w, DARKGREY);

  gfx->setTextSize(1);
  gfx->setTextColor(CYAN);
  gfx->setCursor(tiles[i].x + 5, tiles[i].y + 5);
  gfx->print(tiles[i].title);

  gfx->setTextColor(LIGHTGREY);
  gfx->setCursor(tiles[i].x + 5, tiles[i].y + tiles[i].h - 12);
  gfx->print(tiles[i].unit);

  gfx->setCursor(tiles[i].x + 7, tiles[i].y + 28);
  gfx->setTextSize(2);
  gfx->setTextColor(DARKGREY);
  gfx->print("---");
}

void drawDashboardLayout() {
  gfx->fillScreen(BLACK);
  for (int i = 0; i < TILE_COUNT; i++) {
    drawSingleTileFrame(i);
  }
}

void updateTile(int index, float val, uint16_t color) {
  if (tiles[index].decimals == 0 && (int)val == (int)tiles[index].lastValue) return;
  if (tiles[index].decimals > 0 && abs(val - tiles[index].lastValue) < 0.09) return;

  tiles[index].lastValue = val;

  int boxX = tiles[index].x + 3;
  int boxY = tiles[index].y + 21;
  int boxW = tiles[index].w - 6;
  int boxH = 34;

  gfx->fillRect(boxX, boxY, boxW, boxH, BLACK);

  gfx->setCursor(boxX + 4, boxY + 7);
  gfx->setTextSize(2);
  gfx->setTextColor(color);

  if (tiles[index].decimals == 0) {
    gfx->print((int)val);
  } else {
    gfx->print(val, tiles[index].decimals);
  }
}

// --- Kapazitiven GT911-Touchscreen abfragen und Kachel umschalten ---
void handleTouch() {
  if (bbct.getSamples(&ti)) {
    if (ti.count > 0) {
      if (millis() - lastTouchTime < 300) return;
      lastTouchTime = millis();

      // Koordinaten-Transformation für TFT_ROTATION = 1 (320x240 Querformat)
      int touchX = ti.y[0];
      int touchY = 240 - ti.x[0];

      for (int i = 0; i < TILE_COUNT; i++) {
        if (touchX >= tiles[i].x && touchX <= (tiles[i].x + tiles[i].w) &&
            touchY >= tiles[i].y && touchY <= (tiles[i].y + tiles[i].h)) {
          
          int nextSensor = ((int)tiles[i].sensor + 1) % SENSOR_COUNT;
          tiles[i].sensor = (SensorType)nextSensor;
          
          applySensorMetadata(i);
          saveTileSensor(i, tiles[i].sensor);
          drawSingleTileFrame(i);

          gfx->drawRoundRect(tiles[i].x, tiles[i].y, tiles[i].w, tiles[i].h, 5, WHITE);
          delay(80);
          gfx->drawRoundRect(tiles[i].x, tiles[i].y, tiles[i].w, tiles[i].h, 5, DARKGREY);
          break;
        }
      }
    }
  }
}

bool pollSensorForTile(int index) {
  float raw = 0;
  float finalVal = 0;
  uint16_t color = WHITE;

  switch (tiles[index].sensor) {
    case SENS_RPM:
      raw = myELM327.rpm();
      finalVal = raw;
      color = (finalVal > WARN_RPM_MAX) ? RED : GREEN;
      break;
    case SENS_SPEED:
      raw = myELM327.kph();
      finalVal = raw;
      break;
    case SENS_COOLANT:
      raw = myELM327.engineCoolantTemp();
      finalVal = raw;
      color = (finalVal > WARN_COOLANT_MAX) ? RED : ORANGE;
      break;
    case SENS_LOAD:
      raw = myELM327.engineLoad();
      finalVal = raw;
      color = (finalVal > WARN_LOAD_MAX) ? YELLOW : WHITE;
      break;
    case SENS_BOOST_BAR:
      raw = myELM327.manifoldPressure();
      finalVal = (raw - ATMOSPHERIC_KPA) / 100.0;
      if (finalVal < 0.0) finalVal = 0.0;
      color = (finalVal > WARN_BOOST_HIGH) ? CYAN : WHITE;
      break;
    case SENS_MAP_KPA:
      raw = myELM327.manifoldPressure();
      finalVal = raw;
      break;
    case SENS_INTAKE_TEMP:
      raw = myELM327.intakeAirTemp();
      finalVal = raw;
      break;
    case SENS_RAIL_BAR:
      raw = myELM327.fuelRailGuagePressure();
      finalVal = raw / 100.0;
      color = (finalVal > WARN_RAIL_HIGH) ? YELLOW : WHITE;
      break;
    case SENS_BATTERY:
      raw = myELM327.batteryVoltage();
      finalVal = raw;
      color = (finalVal < WARN_BATT_MIN) ? RED : GREEN;
      break;
    case SENS_MAF:
      raw = myELM327.mafRate();
      finalVal = raw;
      break;
    case SENS_OIL_TEMP:
      raw = myELM327.oilTemp();
      finalVal = raw;
      color = (finalVal > WARN_OIL_MAX) ? RED : ORANGE;
      break;
    case SENS_THROTTLE:
      raw = myELM327.throttle();
      finalVal = raw;
      break;
    default:
      return true;
  }

  if (myELM327.nb_rx_state == ELM_SUCCESS) {
    updateTile(index, finalVal, color);
    return true;
  } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) {
    return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
Serial.println("Starte W169 Dashboard (12-Tile Layout + Logo)...");
// WICHTIG: GPIO 21 NICHT auf OUTPUT setzen, da dies TOUCH_INT ist!
pinMode(TFT_BL, OUTPUT);
digitalWrite(TFT_BL, HIGH);
loadTileConfigs();
displaySPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI);
gfx->begin();
// Logo für 3 Sekunden anzeigen
showSplashLogo();
// Kapazitiven GT911-Touchscreen initialisieren
bbct.init(TOUCH_SDA, TOUCH_SCL, TOUCH_RST, TOUCH_INT);
gfx->setTextSize(2);
gfx->setTextColor(WHITE);
gfx->setCursor(15, 25);
gfx->println("Suche ELM327 BT...");
#if DEMO_MODE == 1
gfx->setTextColor(YELLOW);
gfx->setCursor(15, 70);
gfx->println("DEMO-MODUS AKTIV");
delay(800);
drawDashboardLayout();
#else
bool btConnected = false;
countdownSeconds = 12;
countdownActive = true;
xTaskCreatePinnedToCore(countdownTask, "CountdownTask", 4096, NULL, 2, NULL, 1);
for (int attempt = 1; attempt <= BT_CONNECT_RETRIES; attempt++) {
currentAttempt = attempt;
countdownSeconds = 12;
if (attempt > 1) {
SerialBT.end();
vTaskDelay(pdMS_TO_TICKS(500));
}
SerialBT.begin(ESP_DEVICE_NAME, true);
SerialBT.setPin(ELM_BT_PIN, 4);
if (SerialBT.connect(ELM_BT_NAME)) {
btConnected = true;
break;
}
}
countdownActive = false;
vTaskDelay(pdMS_TO_TICKS(150));
gfx->fillRect(15, 60, 290, 55, BLACK);
if (!btConnected) {
gfx->setTextColor(RED);
gfx->setCursor(15, 70);
gfx->println("BT-Fehler!");
gfx->setTextSize(1);
gfx->setTextColor(LIGHTGREY);
gfx->setCursor(15, 100);
gfx->printf("Geraet '%s' nicht gefunden.", ELM_BT_NAME);
while (1) delay(100);
}
gfx->setTextColor(GREEN);
gfx->setCursor(15, 70);
gfx->println("BT OK! W169 CAN...");
int obdSec = OBD_TIMEOUT_MS / 1000;
bool obdOk = false;
for (int s = obdSec; s > 0; s--) {
gfx->fillRect(15, 100, 290, 25, BLACK);
gfx->setTextColor(CYAN);
gfx->setCursor(15, 100);
gfx->printf("OBD-Init: %d s", s);
if (myELM327.begin(SerialBT, false, 1000, OBD_PROTOCOL)) {
obdOk = true;
break;
}
}
if (!obdOk) {
gfx->fillRect(15, 100, 290, 30, BLACK);
gfx->setTextColor(RED);
gfx->setCursor(15, 100);
gfx->println("ELM327 antwortet nicht!");
while (1) delay(100);
}
drawDashboardLayout();
#endif
}
void loop() {
handleTouch();
#if DEMO_MODE == 1
static unsigned long lastDemoUpdate = 0;
if (millis() - lastDemoUpdate > 300) {
lastDemoUpdate = millis();
updateTile(activeTileIndex, 123.4, GREEN);
activeTileIndex = (activeTileIndex + 1) % TILE_COUNT;
}
#else
if (pollSensorForTile(activeTileIndex)) {
activeTileIndex++;
if (activeTileIndex >= TILE_COUNT) {
activeTileIndex = 0;
}
}
#endif
}
