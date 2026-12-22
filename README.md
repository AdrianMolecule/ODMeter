# Optical Density (OD) Meter — Arduino Nano

An open-source, low-cost **Optical Density (OD) Meter** built around an **Arduino Nano** and a **BH1750FVI digital ambient light sensor**. Designed for measuring optical density ($\text{OD} = -\log_{10}(\text{Sample} / \text{Buffer})$) in standard 10 mm cuvettes with persistent EEPROM calibration and serial terminal control.

---

## Repository Structure

* **`ODMeterCOde/`** — PlatformIO firmware project (`platformio.ini`, `src/standaloneOdReaderMain.cpp`, `include/main.h`)
* **Documentation & BOM** — Bill of Materials (`.docx`) and exact wiring reference diagrams
* **PCB & Schematics** — EasyEDA Pro project files

---

## Hardware & Bill of Materials (BOM)

| Component | Specification | Qty | Notes |
| :--- | :--- | :---: | :--- |
| **Microcontroller** | Arduino Nano (ATmega328P) | 1 | 5V logic, powered via USB |
| **Light Sensor** | GY-302 BH1750FVI Module | 1 | I2C address `0x23`, aligned with cuvette optical window |
| **Light Source** | 1W High-Power Orange LED | 1 | ~600–610 nm excitation LED |
| **Current-Limiting Resistors** | `20 Ω`, `0.5W` (wired in parallel) | 2 | Equivalent to `10 Ω, 1W` (~240 mA on the 5V rail) |
or • 1 × 1N4007 (or 1N4001–1N4007) silicon rectifier diode in series (striped cathode band pointing toward the LED)
• 2 × 15 Ω (0.5W or 0.25W) resistors wired in parallel = 7.5 Ω equivalent
| **Cuvette** | Standard `10 mm` path-length cuvette | 1–2 | For blank buffer and test samples |
| **OLED Display** *(Optional)* | 0.96" I2C OLED (`128x64`, SSD1306) | 1 | Optional standalone readout on the same I2C bus |

---

## Wiring Guide

### 1. GY-302 BH1750 Light Sensor
| Arduino Nano Pin | BH1750 Pin | Wire Color | Function |
| :--- | :--- | :--- | :--- |
| **`5V`** | **`VCC`** | Red | Sensor power |
| **`GND`** | **`GND`** | Black | Common ground |
| **`A5`** | **`SCL`** | Orange | I2C Clock |
| **`A4`** | **`SDA`** | Yellow | I2C Data |
| *(Unconnected)* | **`ADDR`** | — | Defaults to I2C address `0x23` |

### 2. 1W Orange LED Light Source
* **Nano `5V`** $\rightarrow$ **Two `20 Ω` (`0.5W`) resistors in parallel** $\rightarrow$ **1W Orange LED Anode (`+`). Option 2 15Ohm paralell resistors and a 1N4007 diode in series so the resistors are cooler**
* **1W Orange LED Cathode (`-`)** $\rightarrow$ **Nano `GND`**

*(Note: Powering the LED from the regulated/USB-fed `5V` rail rather than `VIN` prevents reverse current draw through the onboard voltage regulator).*
Option3 and better is using DC 3.3/3.7V 5V LED Driver 30-1500MA Constant Current Adjustable Module PWM Control Board instead the resistor

Make sure the wires are soldered to come out of the sensor and the top of the arduino so they fit in the 3D

---

## Building & Uploading Firmware (PlatformIO)

1. Open the **`ODMeterCOde/`** subfolder directly in **Visual Studio Code** with the **PlatformIO IDE** extension installed.
2. PlatformIO will automatically install the required **`claws/BH1750`** library specified in `platformio.ini`.
3. Connect your Arduino Nano via USB and click **Upload** (`→`).
4. Open the **Serial Monitor** at **`115200` baud** (with newline `\n` line endings).

---

## Usage & Calibration Instructions

1. **Warm-Up:** Allow ~15 minutes after powering on for the LED light source to reach thermal stability (a live countdown prints in the serial output).
2. **Trigger Blank Calibration:** Cover the optical path/sensor so light drops below **20 lux**.
3. **Insert Blank Cuvette:** When prompted (`Light Detected... You have ONLY 5 seconds so Insert Buffer Now`), uncover the sensor and insert your blank buffer cuvette within 5 seconds.
4. **Save Calibration:** The meter averages 10,000 readings and automatically saves the baseline buffer lux value to **EEPROM** so it persists across reboots.
5. **Measure Samples:** Once `Calibration Done... Insert Sample` appears, insert your sample cuvette to read live **OD**, **Sample Lux**, **Buffer Lux**, and **Sample/Buffer ratio**.

---

## Serial Terminal Commands

Send commands over Serial (`115200` baud) terminated with a newline:

| Command | Description |
| :--- | :--- |
| **`b <value>`** | Manually overwrite and save the blank buffer lux value to EEPROM (e.g., `b 10000`) |
| **`ledon`** | Turn on the Arduino Nano onboard LED (`D13`) |
| **`ledoff`** | Turn off the Arduino Nano onboard LED (`D13`) |
| **`?`** or **`help`** | Display the list of available serial commands |
| **`i`** | Print step-by-step calibration and usage instructions |
