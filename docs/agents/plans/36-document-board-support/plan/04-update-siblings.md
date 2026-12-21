# Update the sibling pages

Three pages were written while this one did not exist. Two state it outright and must stop doing so; the third only needs a pointer.

## `status-led.md`

In **Related files and settings**, the last bullet reads:

```markdown
- Per-board pins and colour overrides: not documented yet, owned by [#36](https://github.com/darthjee/esp8266_deauther/issues/36). `esp8266_deauther/A_config.h` is the source until then.
```

Replace it with a bullet pointing at `board-support.md` for the per-board LED pins, types and colour overrides. Drop the issue link and the "until then" clause: both exist only because the page was missing.

## `display.md`

In **Related files and settings**:

```markdown
- Board support (not documented yet): pin wiring, display controller setup and which boards define which buttons and LED.
```

Replace it with a link to `board-support.md`, keeping the same description of what it covers.

Leave that page's **Limitations** alone. Its statements that only two board definitions set `BUTTON_B` and three set `HIGHLIGHT_LED` are correct and were re-checked: `BUTTON_B` comes from `HACKHELD_VEGA` and `DSTIKE_DEAUTHER_BOY`, and `HIGHLIGHT_LED` from three branches covering six board macros.

## `clock.md`

In **Related files and settings**, the bullet `esp8266_deauther/A_config.h: which boards define RTC_DS3231` gains a link to `board-support.md`. Nothing else changes: the page's **How it works** section already names the four boards inline, and it reads better self-contained. Do not rewrite it to defer to the new page.

## Files to Change

- `docs/agents/functionalities/status-led.md` — the per-board placeholder bullet becomes a link.
- `docs/agents/functionalities/display.md` — the board-support placeholder bullet becomes a link.
- `docs/agents/functionalities/clock.md` — the `A_config.h` bullet gains a link.
