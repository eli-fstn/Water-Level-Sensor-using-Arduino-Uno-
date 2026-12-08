# Arduino Flood Level Monitoring System

An Arduino-based flood level monitoring system that detects rising water levels using a water level sensor. It displays real-time warning messages through an I2C LCD and activates a buzzer to alert users when the water reaches critical thresholds.

## Features

- **Water Level Detection** – Reads water level measurements through an analog water sensor.
- **LCD Display** – Displays the current water level warning.
- **Audible Alerts** – Uses a buzzer to provide alerts based on the detected water level.
- **Multiple Warning Levels** – Categorizes water levels into Normal, Low Warning, High Warning, and Danger.
- **Serial Monitoring** – Displays sensor readings and warning levels through the Arduino Serial Monitor.

## Components

| Component | Quantity |
|---|---:|
| Arduino Uno (or compatible board) | 1 |
| Water Level Sensor | 1 |
| 16x2 I2C LCD Display | 1 |
| Active Buzzer | 1 |
| Jumper Wires | As needed |
| Breadboard | 1 |

## Pin Connections

| Component | Arduino Pin |
|---|---|
| Water Sensor (S) | A0 |
| Water Sensor (VCC) | 5V |
| Water Sensor (GND) | GND |
| Buzzer (+) | D6 |
| Buzzer (-) | GND |
| LCD VCC | 5V |
| LCD GND | GND |
| LCD SDA | A4 (Uno) |
| LCD SCL | A5 (Uno) |

*Note: LCD SDA and SCL pins may differ depending on your Arduino board.*

## Water Level Warning Thresholds

The system uses analog readings ranging from 0 to 1023 (on a typical 10-bit Arduino ADC).

| Water Level Reading | Warning Level | LCD Message | Buzzer |
|---|---|---|---|
| 0–399 | Normal | Normal condition | Off |
| 400–519 | Low Warning | Water rising | Slow |
| 520–599 | High Warning | Flood risk! | Faster |
| 600–1023 | Danger | Critical level! | Fastest |

### Buzzer Behavior

The buzzer operates using different intervals depending on the warning level.

| Warning Level | Toggle Interval |
|---|---:|
| Normal | Off |
| Low Warning | 500 ms |
| High Warning | 250 ms |
| Danger | 100 ms |

The shorter the interval, the faster the buzzer sounds.

## Installation and Setup

### 1. Install Arduino IDE

Download and install Arduino IDE from the official website:

https://www.arduino.cc/en/software

### 2. Install the Required Library

Open Arduino IDE and navigate to:

**Sketch → Include Library → Manage Libraries**

Search for and install:

- `LiquidCrystal I2C`

The `Wire` library is included with the Arduino platform.

### 3. Connect the Components

Follow the pin connections listed above. Make sure all components share the appropriate power and ground connections.

### 4. Upload the Code

1. Open the Arduino IDE.
2. Copy the Arduino code below into a new sketch.
3. Select your Arduino board under **Tools → Board**.
4. Select the appropriate USB port under **Tools → Port**.
5. Click **Verify** to compile the sketch.
6. Click **Upload** to upload the program.

### 5. Monitor Sensor Readings

Open the Serial Monitor and set the baud rate to **9600**.

The system will display the current analog water sensor reading and its corresponding warning level every 500 milliseconds.

---

## Arduino Source Code

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin assignments
const int buzzer = 6;
const int waterSensor = A0;

// Buzzer intervals (milliseconds)
const unsigned long beatInterval[4] = {
  0, 500, 250, 100
};

bool buzzerOn = false;
unsigned long lastBeat = 0;
unsigned