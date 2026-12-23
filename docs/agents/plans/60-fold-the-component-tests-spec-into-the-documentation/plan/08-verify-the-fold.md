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
git grep -nE "component-tests|firmware-build\.md|firmware-unit-tests|python-utilities\.md|#(what-is-tested|decisions)" -- . ':!docs/agents/issues' ':!docs/agents/plans'
```

The only remaining hits must be provenance footers. Issue and plan files are historical records and are left as they are.

Also confirm that every relative link written into the documentation resolves, and that `AGENTS.md` links `docs/agents/testing.md`.

## Component checks

Run the checks listed in the plan's `## CI Checks`, since step 06 touches checked folders.

## What is not verified

There are no automated tests for documentation, and this plan adds none.

## Files to Change

None. This step is read-only.
