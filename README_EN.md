<div align="center">

[🇩🇪 Deutsch](README.md) | **🇬🇧 English**

# 🚗 Mercedes W169 OBD2 Touch Dashboard
### Real-Time Telemetry on the ESP32-2432S032C (3.2" CYD Capacitive)

[![Hardware](https://shields.io)](#hardware-specifications-esp32-2432s032c)
[![Display](https://shields.io)](#hardware-specifications-esp32-2432s032c)
[![Touch](https://shields.io)](#hardware-specifications-esp32-2432s032c)
[![Vehicle](https://shields.io)](#supported-sensors)
[![License](https://shields.io)](LICENSE)

A compact real-time OBD2 dashboard based on the **ESP32-2432S032C** (3.2-inch *Cheap Yellow Display* with ST7789 IPS panel and capacitive GT911 touchscreen) for the **Mercedes-Benz A-Class (W169, e.g., 180 CDI / OM640)** via a Bluetooth ELM327 adapter.

</div>

> [!NOTE]
> This is the **capacitive 3.2" variant** (`ESP32-2432S032C`, `ST7789`, `GT911` touch).  
> You can find the resistive 2.8" version (`ESP32-2432S028R`, `ILI9341`, `XPT2046`) in the sister repository `ELM327_-ESP32-2432S028R_Touch`.

---

## ✨ Key Features

### 🖥️ Display & Controls
* **10 Freely Assignable Sensor Tiles:** Clean **5×2 grid** (`320×240 px` landscape) – tailored precisely to the standard OBD2 values available on the W169 180 CDI.
* **Smart Swap & Duplicate Protection:** Tapping a tile cycles to the next sensor; if that sensor is already assigned to another tile, both automatically swap positions. Upon startup, the ESP32 also checks flash memory for duplicates.
* **Optimized Typography & Readability:** Large, centered sensor readings (`2×3` for up to 4 digits, auto-scaling for 5+ digits) paired with enlarged, crisp unit labels (`1×2` with slightly expanded letter spacing).
* **Persistent Storage & Touch Reset:** Your chosen tile layout is saved via ESP32 `Preferences` (NVS). Tapping the screen during the 3-second boot logo (`oelprinz.org` / `logo.h`) restores factory defaults (including clearing the saved Bluetooth MAC address).

### ⚡ Performance & Connectivity
* **Bluetooth MAC Fast-Connect:** During the initial connection, the ESP32 discovers the ELM327 adapter's MAC address and stores it permanently in flash memory. On every subsequent boot, it connects directly via the saved MAC address without a time-consuming device name scan.
* **High-Speed Polling:** Dynamic values (RPM, speed, boost pressure, intake pressure, rail pressure) are polled continuously at maximum rate; slow-changing values (coolant, intake air, battery voltage) are updated every 3 seconds.
* **MAP Caching:** Shared use of the intake manifold pressure PID (`0x0B`) for relative boost (`bar`) and absolute intake pressure (`kPa`) without duplicate CAN bus requests.
* **Bus & Display Tuning:** ELM327 timing optimization (`ATAT1` / `ATST0A`) combined with a **40 MHz SPI clock** for smooth display updates.
* **Connection Countdown & Auto-Demo:** Bluetooth connection setup with a live second counter. If no ELM327 adapter or ECU is found, the dashboard automatically switches to demo mode with realistic sample values.

### 🚨 Visual Warnings & Shift-Light LED (with LDR Light Sensor)
* **Color-Coded Warning Levels:** Automatic highlighting on the display for critical values (RPM, coolant temperature, engine load, boost pressure, rail pressure, battery voltage).
* **Automatic Ambient Brightness Control (LDR):** The onboard light sensor (`GPIO 34`) dynamically adjusts RGB LED brightness using smoothing and gamma correction (`RGB_AUTO_BRIGHTNESS` in `config.h`) – glare-free at night and clearly visible in bright daylight.
* **Onboard RGB LED as RPM / Shift-Light Indicator** *(Min/max brightness & yellow ratio `RGB_YELLOW_GREEN_RATIO` adjustable via PWM in `config.h`)*:

| RPM Range | LED Color | Meaning |
| :--- | :---: | :--- |
| `≤ 1250 RPM` | 🟡 **Yellow** | Low RPM |
| `1351 – 2300 RPM` | 🟢 **Green** | Optimal diesel RPM range |
| `2301 – 3000 RPM` | 🟡 **Yellow** | Elevated RPM |
| `> 3000 RPM` | 🔴 **Red** | Shift recommendation |

---

## 📊 Supported Sensors

The dashboard supports all **10 available W169 readings**:

| # | Sensor / Reading | Unit | Polling Priority |
| :---: | :--- | :---: | :--- |
| **1** | Engine RPM | `RPM` | ⚡ High (Real-time) |
| **2** | Vehicle Speed | `km/h` | ⚡ High (Real-time) |
| **3** | Coolant Temperature / Water *(unfiltered ECU reading)* | `°C` | 🕒 Low (every 3 sec) |
| **4** | Engine Load | `%` | Standard |
| **5** | Relative Boost Pressure | `bar` | ⚡ High (via MAP cache) |
| **6** | Absolute Intake Pressure | `kPa` | ⚡ High (via MAP cache) |
| **7** | Intake Air Temperature | `°C` | 🕒 Low (every 3 sec) |
| **8** | Common-Rail Pressure | `bar` | ⚡ High (Real-time) |
| **9** | Battery Voltage | `Volt` | 🕒 Low (every 3 sec) |
| **10** | Mass Air Flow / MAF | `g/s` | Standard |

---

## 🔧 Hardware Specifications (`ESP32-2432S032C`)

* **Microcontroller:** ESP32-D0WDQ6 (ESP-WROOM-32 module, Dual-Core Xtensa® 32-Bit LX6 @ 240 MHz)
* **Memory:** 4 MB SPI Flash, 520 KB SRAM *(no PSRAM)*
* **Wireless:** Wi-Fi 802.11 b/g/n & Bluetooth v4.2 BR/EDR *(Classic for ELM327)* + BLE
* **Display:** 3.2" TFT IPS, `240×320 px` *(rotated in code to `320×240` landscape)*, **ST7789** driver (4-wire SPI @ 40 MHz)
* **Touchscreen:** Capacitive glass panel, **GT911** controller (I2C)
* **USB-UART Bridge:** CH340C / CH340K *(Micro-USB / USB-C depending on revision)*
* **Power Supply:** 5 V via USB or 4-pin JST-1.25mm connector (`P1`)

<details>
<summary><b>📌 Show Full Board GPIO Pinout</b> (click to expand)</summary>
<br>

| Component | Function | ESP32 GPIO | Note |
| :--- | :--- | :---: | :--- |
| **Display (ST7789)** | `MOSI` (SDI) | `GPIO 13` | HSPI |
| | `MISO` (SDO) | `GPIO 12` | HSPI |
| | `SCK` (CLK) | `GPIO 14` | HSPI |
| | `CS` | `GPIO 15` | Chip Select |
| | `DC` (RS) | `GPIO 2` | Data/Command |
| | `BL` (Backlight) | `GPIO 27` | ⚠️ **Important:** Not GPIO 21 like on the 2.8"! |
| **Touch (GT911)** | `SDA` | `GPIO 33` | I2C Data |
| | `SCL` | `GPIO 32` | I2C Clock |
| | `RST` | `GPIO 25` | Touch Reset |
| | `INT` | `GPIO 21` | ⚠️ **Important:** Do not configure as output! |
| **Onboard Peripherals** | RGB LED Red | `GPIO 4` | Active-low (PWM) |
| | RGB LED Green | `GPIO 16` | Active-low (PWM) |
| | RGB LED Blue | `GPIO 17` | Active-low (PWM) |
| | LDR (Light Sensor) | `GPIO 34` | Analog input (Input-only, active LED dimming) |
| | Speaker / Amp | `GPIO 26` | DAC output |
| | SD Card (`CS`) | `GPIO 5` | VSPI (`MOSI=23, MISO=19, SCK=18`) |

</details>

---

## 📁 Project Structure

```text
ELM327_-ESP32-2432S032C_Touch/
├── .gitignore
├── LICENSE
├── README.md
├── README_EN.md
└── w169_obd2_dashboard/
    ├── w169_obd2_dashboard.ino   # Main sketch & UI logic
    ├── config.h                  # Bluetooth, LED, LDR & demo configuration
    └── logo.h                    # Boot logo bitmap (oelprinz.org)
```

---

## 🚀 Installation & Setup

### 1. Required Arduino Libraries
Install the following libraries via the Arduino Library Manager:
* **GFX Library for Arduino** (`Arduino_GFX_Library` by *Moon On Our Nation*)
* **bb_captouch** (by *Larry Bank*)
* **ELMduino** (by *PowerBroker2*)

### 2. Arduino IDE Board Settings
* **Board:** `ESP32 Dev Module`
* **Upload Speed:** `921600` *(use `115200` if you experience upload issues)*
* **CPU Frequency:** `240MHz (WiFi/BT)`
* **Flash Frequency:** `80MHz` | **Flash Mode:** `DIO` | **Flash Size:** `4MB (32Mb)`
* **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)` *(recommended due to BluetoothSerial + graphics bitmap)*
* **PSRAM:** `Disabled`

### 3. Flashing & Configuration
1. Clone the repository or download it as a ZIP archive.
2. Open `w169_obd2_dashboard/w169_obd2_dashboard.ino` in the Arduino IDE *(ensure `config.h` and `logo.h` are in the same folder)*.
3. Adjust `ELM_BT_NAME`, `ELM_BT_PIN`, `RGB_AUTO_BRIGHTNESS`, `RGB_LED_MIN_BRIGHTNESS`, `RGB_LED_MAX_BRIGHTNESS`, and `RGB_YELLOW_GREEN_RATIO` in `config.h` if needed. *(With `DEMO_MODE 0`, the display searches for the adapter first and automatically enters demo mode upon timeout.)*
4. Select the board settings listed above and flash the sketch to your ESP32.

---

## 📄 License

This project is licensed under the **MIT License** – see [LICENSE](LICENSE) for details.
