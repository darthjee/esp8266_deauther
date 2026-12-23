# Plan: font_helper.sh documents a read command that does not exist

Issue: [101-font-helper-sh-documents-a-read-command-that-does-not-exist.md](../../issues/101-font-helper-sh-documents-a-read-command-that-does-not-exist.md)

## Overview
Fix the help text and command dispatch of the font helper so that only real commands are advertised and invalid calls fail loudly, cover it with specs, and update the functionality page to match.

## Agents involved

- [font-helper](font-helper.md)
- [architect](architect.md)

## Shared contracts

The behavior the documentation describes (run from `utils/font_helper/`):

| Call | Output | Exit |
|------|--------|------|
| `./font_helper.sh`, `./font_helper.sh help` | usage on stdout | 0 |
| `./font_helper.sh dev` | shell in the container | that of `docker-compose` |
| `./font_helper.sh script <path>` | runs the font script | that of `docker-compose` |
| `./font_helper.sh script` (no path) | error and usage on stderr, no container | 1 |
| `./font_helper.sh <anything else>` | `Unknown command: <command>` and usage on stderr | 1 |

The usage text, with `$0` being the name the script was called by:

```text
Helper to generate font arrays

Usage: ./font_helper.sh <command>

Commands:
  dev            Open a shell inside the container
  script <path>  Run a font script, such as fonts/<name>/script.yml
  help           Show this help
```
