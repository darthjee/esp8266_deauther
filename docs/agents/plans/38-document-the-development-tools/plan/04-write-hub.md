# Write the development-tools.md hub

Create `docs/agents/functionalities/development-tools.md`, the hub for the three option pages written in steps 01–03, following the hub template (`## Templates` → "Hub file" in `functionalities.md`: an overview, whatever the options share, and a table linking to each option).

Content:

- First line: `Part of the [Functionalities](../functionalities.md) index.` (matches `clock.md`'s opening line).
- **What it does**: unlike the clock (device-runtime options a user picks between), these are independent offline build-time tools a maintainer runs by hand on a development machine to produce release binaries or regenerate the firmware's embedded data; they share no runtime behavior, only the fact that each turns some input into something the firmware ships with. State that plainly so a reader doesn't expect them to interact with each other.
- The options table:

  | Option | Summary |
  |--------|---------|
  | [Compile script](development-tools/compile-script.md) | Builds one release binary per supported board. |
  | [Web converter](development-tools/web-converter.md) | Minifies, gzips and embeds the web interface into `webfiles.h` and `data/web/`. |
  | [Vendor list updater](development-tools/vendor-list-updater.md) | Regenerates `oui.h` from the Wireshark manufacturer list. |

- One line noting the font helper is a sibling functionality, not an option here: link `[Font helper](font-helper.md)` and say it has its own page (it generates display fonts, not something these three tools touch).
- **How to use it**: none of the three has a display, serial command, or web-interface involvement — one line saying so, the same way `clock.md` states it has no serial/web command for itself (phrase it for "none of the options" instead of one mode).
- No **How it works**/**Related files and settings**/**Limitations** at the hub level — each is specific to one option and already covered on that option's own page; leave those sections out of the hub entirely (per the template's "leaving out any that do not apply").

## Files to Change

- `docs/agents/functionalities/development-tools.md` — new file, content as above.
