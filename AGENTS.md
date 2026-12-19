# Project Instructions

A personal fork of [SpacehuhnTech's ESP8266 Deauther](https://github.com/SpacehuhnTech/esp8266_deauther) (v2), a firmware for testing 802.11 networks with an ESP8266. This fork extends it with custom clock modes (cryptic, predator and random) and a Ruby font helper that generates the display fonts they use.

## Stack

- **Firmware:** Arduino C++ for the ESP8266 (`deauther:esp8266` board package)
- **Web interface:** plain HTML, CSS and JavaScript, served by the firmware
- **Utilities:** Python 3 (compile script, web converter, vendor list updater) and Ruby 3.3 (font helper, run through Docker)

## Conventions

- Use the firmware only against networks and devices you own or are authorized to test.
- Pull requests target `main` of `darthjee/esp8266_deauther`, never the upstream repository.
- Do not edit the third-party libraries in `esp8266_deauther/src/`, except for the display fonts added by this fork.
- Do not edit generated files by hand. `esp8266_deauther/webfiles.h` and `esp8266_deauther/data/web/` come from `web_interface/`: change the source, then run `utils/web_converter/webConverter.py`.
- Board-specific values (pins, display, LEDs) belong in `esp8266_deauther/A_config.h`, behind the board's `#define`.
