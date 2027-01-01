# Development tools

Part of the [Functionalities](../functionalities.md) index.

## What it does

Unlike the clock (device-runtime options a user picks between), these are independent offline build-time tools a maintainer runs by hand on a development machine to produce release binaries or regenerate the firmware's embedded data. They share no runtime behavior with each other — only the fact that each turns some input into something the firmware ships with.

| Option | Summary |
|--------|---------|
| [Compile script](development-tools/compile-script.md) | Builds one release binary per supported board. |
| [Web converter](development-tools/web-converter.md) | Minifies, gzips and embeds the web interface into `webfiles.h` and `data/web/`. |
| [Vendor list updater](development-tools/vendor-list-updater.md) | Regenerates `oui.h` from the Wireshark manufacturer list. |

The [font helper](font-helper.md) is a sibling functionality, not an option here: it generates display fonts, not something these three tools touch, and has its own page.

## How to use it

None of these tools has a display, serial command, or web-interface involvement.
