# Test the command line

Assert on serial output, list, settings and file state, recorded frames and radio calls.

- Input: `load` (creates and runs the autostart file), `update` (serial before queue; the queue waits for a delay, a scan or an attack), `exec`, `execFile`, `runLine`, `runCommand`, `stop`, `enable`, `disable`, `enableDelay`.
- Parsing: `;;` and its escape, quotes (including empty and unbalanced), escaped spaces, comments, echo on and off, the 512 character limit.
- Every command branch of `runCommand`, with its error messages, and missing or extra arguments. A missing argument reads past the end of a `SimpleList` (#67): skip what is not reliable.
- `delay` busy-waits on real time: use millisecond values.

## Files to Change
- `tests/firmware/cli_*_test.cpp` — the tests, split by command group (parsing and queue; scan, attack and send; lists; settings; files and system).
