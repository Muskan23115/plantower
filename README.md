# ESP32 Plantower PMSA003 Air Quality Monitor

A simple, effective setup for reading raw particulate matter concentrations using an ESP32, a Plantower PMSA003 air quality sensor, and a 0.96" I2C OLED display.

## Output Example
Here is what the OLED display looks like when the sensor is actively reading particulates in the air:

![Raw Particulate Readings]
<img width="442" height="575" alt="image" src="https://github.com/user-attachments/assets/56d76acb-0fd9-4cb8-a8f4-5b4245c9cdab" />

## Hardware Requirements
* **ESP32 Development Board** (38-pin version used in this setup)
* **Plantower PMSA003 Sensor** (with breakout board/cable)
* **0.96" I2C OLED Display**
* Jumper wires

## Wiring Guide

**Note:** The PMSA003 data lines use 3.3V logic (safe for ESP32), but the sensor *requires* 5V to power its internal fan. 

| Component | Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **OLED (I2C)** | VCC | 3.3V | Logic and display power |
| | GND | GND | Common Ground |
| | SDA | GPIO 21 | Default I2C Data |
| | SCL | GPIO 22 | Default I2C Clock |
| **PMSA003** | VCC | 5V / VIN | **Required** for the sensor's internal fan |
| | GND | GND | Common Ground |
| | TX | GPIO 16 (RX2) | Hardware Serial 2 Receive |
| | RX | GPIO 17 (TX2) | Hardware Serial 2 Transmit |

## Software Setup
Before uploading the code, ensure you have the following libraries installed via the Arduino IDE Library Manager (`Sketch > Include Library > Manage Libraries`):

1. **Adafruit SSD1306** (For driving the OLED)
2. **Adafruit GFX Library** (Core graphics library)
3. **Adafruit PM25 AQI Sensor** (Handles parsing the PMSA003 data stream)

*Note: Make sure to click "Install All" when prompted to include necessary dependencies like Adafruit BusIO.*

## Usage
1. Wire the components according to the table above.
2. Open the `.ino` file in the Arduino IDE.
3. Select your ESP32 board and the correct COM port.
4. Upload the code.
5. The OLED will briefly show a boot screen and then begin displaying real-time raw particulate readings (PM1.0, PM2.5, and PM10) in µg/m³. Data updates every 2 seconds.

CIRCUIT DIAGRAM :

<img width="1362" height="905" alt="image" src="https://github.com/user-attachments/assets/a3ee75b2-186d-4a5f-85fb-193bc0297bed" />
