# Außenthermometer – ESP32

An ESP32-based outdoor thermometer with a large TFT display, temperature history, graphical visualization and acoustic gesture control.

## Overview

This project is a standalone outdoor thermometer based on an ESP32 microcontroller.

It measures the ambient temperature using an NTC thermistor and displays the current reading on a 1.8-inch TFT display. In addition to the current temperature, the device records a temperature history and visualizes it in a graphical chart.

The device is designed for good readability, with a large temperature display, high-contrast colors and a simplified user interface.

Acoustic gesture control and an automatic display sleep mode provide convenient operation and reduce power consumption.

## Features

- Temperature measurement using an NTC thermistor
- Two-point sensor calibration
- Averaging of sensor voltage measurements
- Exponential moving average (EMA) for temperature smoothing
- Large temperature display with decimal values
- Frost indication with a snowflake symbol
- Temperature history with one-minute resolution
- Circular buffer storing up to seven days of measurements
- Temperature chart with selectable time ranges:
  - 1 hour
  - 6 hours
  - 24 hours
  - 4 days
- Acoustic gesture recognition using a microphone
- Automatic display sleep after five minutes of inactivity
- Wake-up by acoustic gesture or push button
- Separate control of the TFT display and its backlight

## Hardware

| Component | Description | ESP32 connection |
|---|---|---|
| Microcontroller | ESP32-WROOM-32 | — |
| Temperature sensor | NTC thermistor, 10 kΩ divider | GPIO 34 |
| TFT display | ST7735, 1.8", 128 × 160 pixels | SPI |
| Display CS | Chip Select | GPIO 5 |
| Display RST | Reset | GPIO 4 |
| Display DC | Data / Command | GPIO 16 |
| Display backlight | Backlight control | GPIO 25 |
| Microphone | MAX4466 | GPIO 35 |
| Push button | User input | GPIO 17 |
| Voltage measurement | Voltage divider | GPIO 32 |

The TFT display is operated in landscape orientation.

## User Interface

The device provides two main display pages:

### Current temperature

The main screen displays the current outdoor temperature in large characters.

The display uses different colors depending on the temperature:

- Blue for temperatures below 0 °C
- Orange for temperatures at or above 0 °C

A snowflake symbol indicates frost conditions. A thermometer symbol is used in the heading.

### Temperature history

The second page displays the recorded temperature history as a line chart.

The displayed time range can be changed between 1 hour, 6 hours, 24 hours and 4 days.

The history is stored in a circular buffer. One averaged temperature value is recorded per minute.

## Acoustic Gesture Control

A MAX4466 microphone module is used to detect claps.

The microphone signal is sampled continuously. Its amplitude is evaluated in short time windows to identify individual claps and distinguish between different gestures.

| Gesture | Function |
|---|---|
| Single clap | Switch the chart time range |
| Double clap | Switch between temperature and chart pages |
| Triple clap | Recognized, currently without an assigned function |
| Clap while display is off | Wake up the display |

The push button can also be used to switch between display pages and wake up the device.

## Display Power Management

To reduce power consumption, the display is automatically switched off after five minutes without user interaction.

The implementation uses the ST7735 display sleep functionality and separately controls the backlight through GPIO 25.

When the device is activated again, the display returns to the current temperature page.

## Software Architecture

The firmware is written in C++ using the Arduino framework for ESP32.

The code is organized into separate modules:

| Module | Responsibility |
|---|---|
| `main.cpp` | Main loop, sensor acquisition, gesture recognition and screen saver |
| `NTC.cpp` | NTC resistance calculation, temperature conversion and calibration |
| `EMA.cpp` | Exponential moving average |
| `app_data.cpp` | Current temperature and historical data management |
| `TFTDisplay.cpp` | Display initialization, user interface and graph rendering |
| `Button.cpp` | Push-button input and debouncing |

The main loop coordinates sensor acquisition, microphone sampling, button input and display management.

Sensor measurements and display updates are handled independently of the acoustic gesture evaluation.

## Temperature Measurement and Data Processing

The NTC thermistor is measured using the ESP32 ADC.

The voltage divider consists of the NTC thermistor and a fixed 10 kΩ resistor. The measured voltages are used to calculate the thermistor resistance.

Temperature conversion uses the Beta equation.

The sensor parameters can be adjusted through a two-point calibration procedure.

To reduce measurement noise, multiple voltage measurements are averaged before calculating the temperature.

An exponential moving average with a time constant of five seconds is applied to smooth the displayed temperature.

## Temperature History

The firmware records one averaged temperature value per minute.

The history is stored in a circular buffer containing 10,080 entries, corresponding to seven days of measurements.

The graph uses the stored values to calculate the visible temperature range and renders the data on the TFT display.

When more data points are available than the display can show, the values are reduced by averaging groups of measurements.

## Development Environment

- PlatformIO
- Visual Studio Code
- C++
- Arduino framework for ESP32

### Libraries

- Adafruit ST7735 and ST7789 Library
- Adafruit GFX Library

### Build and Upload

Open the project in Visual Studio Code with the PlatformIO extension installed.

Build and upload the firmware using the PlatformIO project tasks.

The serial monitor is configured for 115200 baud.

## Version

**Version 1.0.0**

This release represents the first stable functional version of the outdoor thermometer, including temperature measurement, graphical history, acoustic gesture control and automatic display power management.

Future extensions, such as long-term daily statistics and weather forecasts, are planned separately and are not part of this release.