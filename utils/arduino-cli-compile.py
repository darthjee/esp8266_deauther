#!/usr/bin/env python3

# inside esp8266_deauther/esp8266_deauther
# call this script
# python3 ../utils/arduino-cli-compile.py 2.5.0

import subprocess
import sys
from pathlib import Path

boards = [
    "NODEMCU",
    "WEMOS_D1_MINI",
    "HACKHELD_VEGA",
    "MALTRONICS",
    "DISPLAY_EXAMPLE_I2C",
    "DISPLAY_EXAMPLE_SPI",
    "DSTIKE_DEAUTHER_V1",
    "DSTIKE_DEAUTHER_V2",
    "DSTIKE_DEAUTHER_V3",
    "DSTIKE_DEAUTHER_V3_5",
    "DSTIKE_D_DUINO_B_V5_LED_RING",
    "DSTIKE_DEAUTHER_BOY",
    "DSTIKE_NODEMCU_07",
    "DSTIKE_NODEMCU_07_V2",
    "DSTIKE_DEAUTHER_OLED",
    "DSTIKE_DEAUTHER_OLED_V1_5_S",
    "DSTIKE_DEAUTHER_OLED_V1_5",
    "DSTIKE_DEAUTHER_OLED_V2",
    "DSTIKE_DEAUTHER_OLED_V2_5",
    "DSTIKE_DEAUTHER_OLED_V3",
    "DSTIKE_DEAUTHER_OLED_V3_5",
    "DSTIKE_DEAUTHER_OLED_V4",
    "DSTIKE_DEAUTHER_OLED_V5",
    "DSTIKE_DEAUTHER_OLED_V6",
    "DSTIKE_DEAUTHER_MOSTER",
    "DSTIKE_DEAUTHER_MOSTER_V2",
    "DSTIKE_DEAUTHER_MOSTER_V3",
    "DSTIKE_DEAUTHER_MOSTER_V4",
    "DSTIKE_DEAUTHER_MOSTER_V5",
    "DSTIKE_USB_DEAUTHER",
    "DSTIKE_USB_DEAUTHER_V2",
    "DSTIKE_DEAUTHER_WATCH",
    "DSTIKE_DEAUTHER_WATCH_V2",
    "DSTIKE_DEAUTHER_MINI",
    "DSTIKE_DEAUTHER_MINI_EVO",
    "LYASI_7W_E27_LAMP",
    "AVATAR_5W_E14_LAMP",
]


def run_cli(*args):
    """Run arduino-cli with inherited output. Return the failure, or None."""
    try:
        result = subprocess.run(["arduino-cli", *args], check=False)
    except OSError as error:
        return str(error)

    return f"exit {result.returncode}" if result.returncode != 0 else None


def build(board, folder, release):
    """Compile one board into `release`. Return the failure, or None."""
    intermediate = folder / "esp8266_deauther.ino.bin"

    failure = run_cli("cache", "clean")
    if failure:
        return failure

    try:
        # A leftover would be released under this board's name
        intermediate.unlink(missing_ok=True)

        failure = run_cli(
            "compile",
            "--fqbn", "deauther:esp8266:generic",
            "--build-property", f"build.extra_flags=-DESP8266 -D{board}",
            "--output-dir", str(folder))
        if failure:
            return failure

        if not intermediate.is_file():
            return "no binary produced"

        intermediate.replace(release)
    except OSError as error:
        return str(error)

    return None


def remove(path):
    """Delete a file if it is there. Return whether that succeeded."""
    try:
        path.unlink(missing_ok=True)
    except OSError as error:
        print(error, file=sys.stderr)
        return False

    return True


if len(sys.argv) != 2:
    print("usage: arduino-cli-compile.py <version>", file=sys.stderr)
    sys.exit(2)

version = sys.argv[1]
folder = Path(f"../build_{version}")

try:
    folder.mkdir(parents=True, exist_ok=True)
except OSError as error:
    print(error, file=sys.stderr)
    sys.exit(1)

failed_boards = []

for board in boards:
    print(f"Compiling {board}...", flush=True)

    release = folder / f"esp8266_deauther_{version}_{board}.bin"

    if release.exists():
        print("Already compiled")
        continue

    failure = build(board, folder, release)

    if failure:
        print(f"FAILED ({failure})")
        failed_boards.append(board)
        continue

    print("OK")

# A list, so that one failed removal does not skip the other
cleaned = [remove(folder / f"esp8266_deauther.ino.{extension}")
           for extension in ("elf", "map")]

if failed_boards:
    print(f"Failed boards: {', '.join(failed_boards)}")

if failed_boards or not all(cleaned):
    sys.exit(1)

print("Finished :)")
