# Functionalities

This hub describes what the repository does, one entry per functionality. See [Architecture](architecture.md) for how the code implementing them is organized.

## Functionalities

A functionality name without a link is not documented yet.

### WiFi testing

Use these functionalities only against networks and devices you own or are authorized to test.

| Functionality | Summary |
|----------------|---------|
| [Scanning](functionalities/scanning.md) | Finds nearby access points and the stations connected to them. |
| [Target lists](functionalities/target-lists.md) | Access points, stations and saved names that can be selected for a test. |
| [SSID list](functionalities/ssid-list.md) | Network names used by the beacon and probe tests. |
| [Attacks](functionalities/attacks.md) | Deauth, beacon and probe tests. |
| [Packet monitor](functionalities/packet-monitor.md) | Shows live traffic on a channel on the display. |

### Interfaces and device

| Functionality | Summary |
|----------------|---------|
| [Clock](functionalities/clock.md) | Shows the time in regular, cryptic, predator or random style. |
| [Display and buttons](functionalities/display.md) | Menus and screens, controlled with the buttons. |
| [Serial command line](functionalities/command-line.md) | Runs commands and scripts over serial. |
| [Web interface](functionalities/web-interface.md) | Controls the device from a browser, through its own access point. |
| [Settings and persistence](functionalities/settings.md) | Keeps settings and data across restarts, and resets them. |
| [Status LED](functionalities/status-led.md) | Shows the current activity through the LED. |
| [Board support](functionalities/board-support.md) | Supported boards and their pins, display and LED. |

### Tools

| Functionality | Summary |
|----------------|---------|
| [Font helper](functionalities/font-helper.md) | Generates the display fonts from scripts and PBM images. |
| [Development tools](functionalities/development-tools.md) | Build the firmware and generate its embedded files. |

## Layout

Each functionality has its own file, `docs/agents/functionalities/<name>.md`, with `<name>` in kebab case (e.g. `docs/agents/functionalities/clock.md`).

A functionality with several options is itself a hub: `docs/agents/functionalities/<name>.md` gives the overview and links to one file per option in `docs/agents/functionalities/<name>/`. The clock, for example, looks like this:

```text
docs/agents/functionalities/clock.md             # hub: overview, shared behavior, links to each mode
docs/agents/functionalities/clock/regular.md
docs/agents/functionalities/clock/cryptic.md
docs/agents/functionalities/clock/predator.md
docs/agents/functionalities/clock/random.md
docs/agents/functionalities/clock/set-time.md
```

## Templates

### Functionality file

Sections that do not apply are left out:

- **What it does**: purpose and visible behavior.
- **How to use it**: from the display, the serial command line and the web interface.
- **How it works**: the main classes and the flow between them, without repeating the code.
- **Related files and settings**: source files and the settings that affect it.
- **Limitations**: known constraints, including board or display requirements.

### Hub file

An overview, whatever the options share, and a table linking to each option. Option files use the functionality template above and cover only what is specific to that option.

| Option | Summary |
|--------|---------|
| `[<name>](<name>/<option>.md)` | One line, specific to this option. |
