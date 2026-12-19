# Architecture

## Overview

A single Arduino sketch. `esp8266_deauther.ino` creates the global objects, initializes them in `setup()`, then calls each component's `update()` from `loop()`. Users control it through the OLED display and buttons, the serial command line, or the web interface.

## Source Code Layout

The firmware lives under `esp8266_deauther/`, which has a flat structure.

### Core

- `esp8266_deauther.ino`: entrypoint, global objects, autosave and reset button
- `A_config.h`: board definitions, pins, display and LED options, defaults
- `settings.{h,cpp}`: persistent settings
- `EEPROMHelper.h`: EEPROM access and boot-loop detection
- `functions.h`, `language.h`, `SimpleList.h`, `debug.h`: shared helpers, strings, list type and debug macros

### WiFi

- `Scan`: scans for access points and stations, and handles sniffed packets
- `Attack`: runs the test attacks
- `Accesspoints`, `Stations`, `Names`, `SSIDs`: the lists they work on
- `oui.h`: generated manufacturer list

### Interfaces

- `DisplayUI.{h,cpp}`: menus, buttons, screens and display modes
- `Clock.{h,cpp}`: formats the time and picks the font for each clock mode (regular, cryptic, predator, random, set)
- `CLI.{h,cpp}`: serial commands, also used by the web interface through `/run`
- `wifi.{h,cpp}`: access point and web server
- `webfiles.h`: generated web files embedded in the firmware
- `led.{h,cpp}`: status LED

### `src/`

Vendored libraries: ArduinoJson 5, the OLED driver, DS3231, NeoPixel, DotStar, my92xx and SimpleButton.

## Web Interface

`web_interface/` has one HTML page and one script per feature, plus shared `site.js`, `style.css` and translations in `lang/`. `utils/web_converter/webConverter.py` turns it into `data/web/` and `webfiles.h`.

## Font Helper

`utils/font_helper/` runs YAML scripts from `fonts/<name>/script.yml`. Each entry maps to a class in `source/font_helper/command/`. The generated array is copied into `OLEDDisplayFonts.h`, then selected in `Clock::setMode`.
