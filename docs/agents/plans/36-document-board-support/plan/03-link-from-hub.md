# Link the page from the hub

`docs/agents/functionalities.md` lists every functionality, and its own note says "A functionality name without a link is not documented yet". The `Board support` row in the **Interfaces and device** table is still plain text.

Turn the name into a link to `functionalities/board-support.md`, keeping the row's summary ("Supported boards and their pins, display and LED.") unless the finished page makes a better one-liner obvious. Change nothing else in the file: the remaining unlinked names — `Font helper` and `Development tools` — belong to #37 and #38.

## Files to Change

- `docs/agents/functionalities.md` — the `Board support` row of the "Interfaces and device" table becomes `[Board support](functionalities/board-support.md)`.
