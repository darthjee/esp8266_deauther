# Arcanum Split Issue

A checklist of concerns to consider when splitting a broad issue into sub-issues via `/arcanum-split-issue`. Not exhaustive — adjust or extend the list for this project's needs.

- **Sub-issue granularity** — is each sub-issue independently workable, or does it still depend on another sub-issue landing first?
- **Standalone clarity** — does each sub-issue stand on its own, without requiring the reader to have the parent issue open to understand it?
- **Shared contracts** — interfaces, schemas, or config keys touched by more than one sub-issue, and who owns getting them right first.
- **Sequencing** — is there a natural order sub-issues should be implemented/merged in, or can they proceed in parallel?
- **Responsible agents** — which specialist agent(s) each sub-issue is likely to fall to.
- **Specs** — does any part of this work need a design agreed in `docs/agents/specs/` first, and do existing specs listed in `docs/agents/specs.md` constrain how the sub-issues are shaped? The split always asks which spec flow to use (specs first, specs inline, or none); use this item for guidance on when each fits. To skip the question, set `arcanum-split-issue.ask_spec_flow` to `false` (with `arcanum-split-issue.spec_flow` as the flow to apply).
