"""Tests for utils/vendor_list_updater/update_manuf.py.

See docs/agents/testing.md#python-utilities.
"""

from pathlib import Path

import pytest

import update_manuf


FIXTURE = Path(__file__).parent / "fixtures" / "manuf.sample"
FIXTURE_URL = FIXTURE.resolve().as_uri()


# ---------------------------------------------------------------------------
# padhex()
# ---------------------------------------------------------------------------


def test_padhex_pads_a_single_hex_digit_to_two():
    assert update_manuf.padhex(hex(5)) == "0x05"


def test_padhex_leaves_a_two_digit_hex_value_unchanged():
    assert update_manuf.padhex(hex(255)) == "0xff"


# ---------------------------------------------------------------------------
# generate_files(): header guards and row encoding
# ---------------------------------------------------------------------------


def _extract_array_body(text, name):
    marker = "const static uint8_t {}[] PROGMEM = {{\n#ifdef ENABLE_MAC_LIST\n".format(name)
    start = text.index(marker) + len(marker)
    end = text.index("#endif", start)
    return text[start:end]


def _parse_byte_rows(body, row_length):
    tokens = [
        token.strip()
        for token in body.strip("\n").replace("\n", ",").split(",")
        if token.strip()
    ]
    values = [int(token, 16) for token in tokens]
    assert len(values) % row_length == 0
    return [values[i : i + row_length] for i in range(0, len(values), row_length)]


def _read_vendors(output):
    body = _extract_array_body(output.read_text(), "data_vendors")
    rows = _parse_byte_rows(body, 8)
    return [bytes(row).rstrip(b"\0").decode("ascii") for row in rows]


def _read_macs(output):
    """Returns (prefix, vendor name) pairs, resolving each row's vendor index."""
    vendors = _read_vendors(output)
    body = _extract_array_body(output.read_text(), "data_macs")
    return [
        (":".join("{:02X}".format(octet) for octet in row[:3]), vendors[row[3] + row[4] * 256])
        for row in _parse_byte_rows(body, 5)
    ]


LARGE_VENDOR_COUNT = 1200


def _large_oui_count(number):
    # The vendors seen last in the file have the most OUIs, so keeping the
    # most used ones differs from keeping the first seen ones.
    if number >= LARGE_VENDOR_COUNT - 10:
        return 3
    if number >= LARGE_VENDOR_COUNT - 30:
        return 2
    return 1


def _write_large_manuf(path):
    """Writes a manuf file and returns its (prefix, vendor name) pairs."""
    entries = []
    for number in range(LARGE_VENDOR_COUNT):
        for _ in range(_large_oui_count(number)):
            serial = len(entries)
            prefix = "00:{:02X}:{:02X}".format(serial // 256, serial % 256)
            entries.append((prefix, "V{:04d}".format(number)))
    path.write_text("".join("{}\t{}\n".format(*entry) for entry in entries))
    return entries


# ---------------------------------------------------------------------------
# parse_options(): the -s/--small limit
# ---------------------------------------------------------------------------


@pytest.mark.parametrize(
    "arguments, expected",
    [
        ([], None),
        (["-s"], 1000),
        (["--small"], 1000),
        (["-s", "500"], 500),
        (["--small=500"], 500),
    ],
)
def test_parse_options_reads_the_small_limit(arguments, expected):
    options = update_manuf.parse_options(["-o", "oui.h"] + arguments)

    assert options.small == expected


@pytest.mark.parametrize("value", ["0", "-1", "abc", "1.5"])
def test_parse_options_rejects_a_limit_that_is_not_a_positive_integer(value):
    with pytest.raises(SystemExit):
        update_manuf.parse_options(["-o", "oui.h", "-s", value])


@pytest.mark.parametrize("value", ["0", "-1", "abc", "1.5"])
def test_main_leaves_the_output_unwritten_on_an_invalid_limit(tmp_path, value):
    output = tmp_path / "oui.h"

    with pytest.raises(SystemExit):
        update_manuf.main(["-o", str(output), "-u", FIXTURE_URL, "-s", value])

    assert not output.exists()


def test_generate_files_writes_the_header_guards_and_mac_list_define(tmp_path):
    output = tmp_path / "oui.h"

    update_manuf.generate_files(str(output), [], [])

    content = output.read_text()

    assert "#ifndef oui_h" in content
    assert "#define oui_h" in content
    assert "#define ENABLE_MAC_LIST" in content


def test_generate_files_writes_one_null_padded_vendor_row_per_vendor(tmp_path):
    output = tmp_path / "oui.h"

    update_manuf.generate_files(str(output), ["Acme", "Soylent", "VeryLong"], [])

    content = output.read_text()
    rows = _parse_byte_rows(_extract_array_body(content, "data_vendors"), 8)

    assert len(rows) == 3
    assert bytes(rows[0]) == b"Acme\0\0\0\0"
    assert bytes(rows[1]) == b"Soylent\0"
    assert bytes(rows[2]) == b"VeryLong"


def test_generate_files_writes_one_mac_row_per_mac_with_its_vendor_index(tmp_path):
    output = tmp_path / "oui.h"

    update_manuf.generate_files(
        str(output),
        ["Acme", "Globex"],
        [["00:1A:2B", 0], ["AA:BB:CC", 1]],
    )

    content = output.read_text()
    rows = _parse_byte_rows(_extract_array_body(content, "data_macs"), 5)

    assert rows == [
        [0x00, 0x1A, 0x2B, 0x00, 0x00],
        [0xAA, 0xBB, 0xCC, 0x01, 0x00],
    ]


# ---------------------------------------------------------------------------
# generate_lists(): parsing the manuf file, through a file:// URL
# ---------------------------------------------------------------------------


def test_generate_lists_skips_comments_blanks_and_long_prefixes(tmp_path):
    output = tmp_path / "oui.h"

    update_manuf.generate_lists(FIXTURE_URL, str(output), limit=None)

    content = output.read_text()

    vendor_rows = _parse_byte_rows(_extract_array_body(content, "data_vendors"), 8)
    vendors = [bytes(row).rstrip(b"\0").decode("ascii") for row in vendor_rows]
    # "SkippedVendor" never becomes a vendor: its line has a /28 prefix
    # (more than three octets), so it is skipped before registration.
    assert vendors == ["Acme", "Globex", "VeryLong", "Soylent"]

    mac_rows = _parse_byte_rows(_extract_array_body(content, "data_macs"), 5)
    # One mac row per three-octet OUI line; the /28 line never becomes one.
    assert len(mac_rows) == 5
    assert [row[3] for row in mac_rows] == [0, 0, 1, 2, 3]
    assert mac_rows[0][:3] == [0x00, 0x00, 0x00]
    assert mac_rows[4][:3] == [0xD4, 0xA3, 0x33]


def test_generate_lists_with_a_limit_keeps_only_the_most_used_vendors_and_their_macs(
    tmp_path,
):
    output = tmp_path / "oui.h"

    update_manuf.generate_lists(FIXTURE_URL, str(output), limit=2)

    # Acme has two OUIs in the fixture, every other vendor has one; Soylent
    # is the last of those, so the reversed sort puts it first among them.
    assert _read_vendors(output) == ["Acme", "Soylent"]
    assert [vendor for _, vendor in _read_macs(output)] == ["Acme", "Acme", "Soylent"]


def test_generate_lists_with_a_limit_above_the_vendor_count_returns_the_full_list(
    tmp_path,
):
    full = tmp_path / "full.h"
    limited = tmp_path / "limited.h"

    update_manuf.generate_lists(FIXTURE_URL, str(full), limit=None)
    update_manuf.generate_lists(FIXTURE_URL, str(limited), limit=100)

    assert _read_vendors(limited) == ["Acme", "Soylent", "VeryLong", "Globex"]
    assert sorted(_read_macs(limited)) == sorted(_read_macs(full))


@pytest.mark.parametrize("arguments, limit", [(["-s"], 1000), (["-s", "500"], 500)])
def test_main_with_small_truncates_a_large_list_to_the_most_used_vendors(
    tmp_path, arguments, limit
):
    manuf = tmp_path / "large.sample"
    entries = _write_large_manuf(manuf)
    output = tmp_path / "oui.h"

    update_manuf.main(
        ["-o", str(output), "-u", manuf.resolve().as_uri()] + arguments
    )

    vendors = _read_vendors(output)
    counts = [_large_oui_count(int(vendor[1:])) for vendor in vendors]
    assert len(vendors) == limit
    assert len(set(vendors)) == limit
    assert counts == sorted(counts, reverse=True)
    assert counts.count(3) == 10
    assert counts.count(2) == 20
    assert _read_macs(output) == [entry for entry in entries if entry[1] in vendors]


def test_generate_lists_raises_before_writing_when_a_line_has_no_tab(tmp_path):
    bad_fixture = tmp_path / "bad.sample"
    bad_fixture.write_text("not-a-tab-separated-line\n")
    output = tmp_path / "oui.h"

    with pytest.raises(ValueError):
        update_manuf.generate_lists(
            bad_fixture.resolve().as_uri(), str(output), limit=None
        )

    assert not output.exists()
