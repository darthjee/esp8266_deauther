"""Tests for utils/vendor_list_updater/update_manuf.py.

See docs/agents/specs/component-tests/python-utilities.md.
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

    update_manuf.generate_lists(FIXTURE_URL, str(output), small=False)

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


def test_generate_lists_with_small_orders_vendors_by_descending_oui_count_without_shortening(
    tmp_path,
):
    output = tmp_path / "oui.h"

    update_manuf.generate_lists(FIXTURE_URL, str(output), small=True)

    content = output.read_text()
    vendor_rows = _parse_byte_rows(_extract_array_body(content, "data_vendors"), 8)
    vendors = [bytes(row).rstrip(b"\0").decode("ascii") for row in vendor_rows]

    # Acme has two OUIs in the fixture, every other vendor has one: -s moves
    # it to the front but keeps every vendor (the README's "top 10 000"
    # claim is unimplemented -- that mismatch is #78's business).
    assert vendors == ["Acme", "Soylent", "VeryLong", "Globex"]


def test_generate_lists_raises_before_writing_when_a_line_has_no_tab(tmp_path):
    bad_fixture = tmp_path / "bad.sample"
    bad_fixture.write_text("not-a-tab-separated-line\n")
    output = tmp_path / "oui.h"

    with pytest.raises(ValueError):
        update_manuf.generate_lists(
            bad_fixture.resolve().as_uri(), str(output), small=False
        )

    assert not output.exists()
