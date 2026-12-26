# Plan: The led command's documented brightness argument is not accepted

Issue: [98-the-led-command-s-documented-brightness-argument-is-not-accepted.md](../../issues/98-the-led-command-s-documented-brightness-argument-is-not-accepted.md)

## Overview
Remove every mention of the `[<brightness>]` argument, which `CLI.cpp` never accepted. Only documentation and comments change; there is no behavior change.

## Agents involved

- [firmware](firmware.md)
- [architect](architect.md)

## Shared contracts

The only two valid forms, used by both agents, are `led <r> <g> <b>` and `led <#rrggbb>`.

After both parts are done, this returns nothing:

```bash
git grep -nF '<brightness>' -- . ':!docs/agents/plans' ':!docs/agents/issues'
```
