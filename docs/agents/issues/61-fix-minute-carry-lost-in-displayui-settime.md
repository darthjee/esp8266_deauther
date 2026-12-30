# Fix minute carry lost in DisplayUI::setTime

## Context

`DisplayUI::setTime` (`esp8266_deauther/DisplayUI.cpp`) drops the overflow when a minute change carries into the next or previous hour. The held UP/DOWN buttons in the clock `SET` mode change the minute by 10, so the remainder is lost:

- Minute 55, hold UP (+10): the minute becomes 65, which is reset to 0 and the hour is incremented. The expected result is minute 5 of the next hour.
- Minute 5, hold DOWN (-10): the minute becomes -5, which is reset to 59 and the hour is decremented. The expected result is minute 55 of the previous hour.

The same happens for the seconds (`s >= 60` and `s < 0`), although the buttons never change the seconds.

This was found while documenting the clock (#30). The documentation describes the current behavior.

## What needs to be done

- Firmware: carry the remainder in `DisplayUI::setTime`, so the minute wraps modulo 60 with the matching hour carry, and do the same for the seconds. Negative values must wrap correctly.
- Tests: cover the carry in both directions for minutes and seconds.
- Docs: update the documentation that describes the current behavior of the clock.

## Acceptance criteria

- [ ] Holding UP at minute 55 results in minute 5 of the next hour.
- [ ] Holding DOWN at minute 5 results in minute 55 of the previous hour.
- [ ] Seconds overflow and underflow keep their remainder, with the matching minute carry.
- [ ] The documentation no longer describes the lost carry.
