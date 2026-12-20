# Verify the fold

Run on the finished working tree, once every edit and both removals are in place.

## The post-fold check

```bash
arcanum/_lib/spec_fold_check.sh "$REPO_PATH" --verify docs/agents/specs/component-tests/specs.md 60
```

It reads the working tree, makes no network or git call, and writes nothing. It must print `STATUS=pass`. Its three checks are:

- `spec-files`: the topic directory no longer exists;
- `index-row`: no table row of `docs/agents/specs.md` mentions the hub path or the topic directory;
- `footer`: at least one provenance footer under `docs/agents/` carries the exact `(docs/agents/specs/component-tests/specs.md, #60)` pair.

Note that `footer` is satisfied by a single footer. The issue's acceptance criteria require one per destination section — seven in total: the four component sections and `## Pending tests` in `testing.md`, `### CI Checks` in `contributing.md`, and `## tests` in `folder-structure.md`. Count them by hand; the tool will not.

## Dead links

```bash
grep -rn "component-tests" --include='*.md' .
```

Every remaining hit must be either a file under `docs/agents/issues/` (historical, left as it is) or a provenance footer. A hit anywhere else is a link to a file that no longer exists and must be fixed.

Also confirm that every relative link written into the three destinations resolves, and that `AGENTS.md` links `docs/agents/testing.md`.

## What is not verified

There are no automated tests for documentation, and this plan adds none. No CircleCI job covers `docs/agents/`, so the pull request's pipeline says nothing about this change.

## Files to Change

None. This step is read-only.
