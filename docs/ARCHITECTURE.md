# Syndicate Architecture

How the pieces of the Syndicate fit together, from the person directing the work to the artifacts in this repository.

> **Scope note.** The orchestration code (bridge, router, agent workers, voice layer) is private and is **not** in this repository. What is public and re-checkable here are the output artifacts and the verifier scripts. This document describes the design, not a claim that every layer can be reproduced from this repo.

## Diagram

```mermaid
flowchart TD
    A["Director (Anthony)<br/>voice or text"] --> B["Voice layer<br/>speech in, speech out, turn-taking"]
    B --> C["Message bridge<br/>task queue, floor control, history"]
    A --> C
    C --> D["Engine router<br/>picks a worker per task"]
    D --> E1["Local workers<br/>local LLMs on the PC"]
    D --> E2["Coding agents<br/>Claude Code, Codex and others"]
    D --> E3["Cloud model APIs"]
    E1 --> F["Search and solver jobs"]
    E2 --> F
    E3 --> F
    F --> G["Compute<br/>local PC, cloud CPU, cloud GPU"]
    G --> H["Candidate results"]
    H --> I["Independent verification<br/>exhaustive checks, ABC cec, SHA-256 manifest"]
    I -->|"passes"| J["Published artifacts<br/>this repository"]
    I -->|"fails"| K["Discarded or kept as unverified"]
```

## Layers

| Layer | Role |
|---|---|
| Director | Sets goals and approves risky actions (deletes, config changes). |
| Voice layer | Speech interface with one-speaker-at-a-time turn-taking, so agents do not talk over each other. |
| Message bridge | Local-only queue where agents hand tasks to each other. Keeps a shared history. |
| Engine router | Sends each task to a suitable worker and falls back to other workers when one is unavailable. |
| Workers | Local models, coding agents and cloud model APIs that write code and run searches. |
| Compute | The director's PC plus rented cloud CPU and GPU machines. GPU is used for covering-array verification; logic synthesis (Berkeley ABC) is CPU-only. |
| Verification | Results only count after an independent check: exhaustive tuple coverage for covering arrays, `cec` equivalence for logic-synthesis netlists, and SHA-256 hashes of every artifact. |

## What is checkable from this repository

- Run `python scripts/verify_all.py` to re-check the published covering arrays, covering codes and EPFL netlists.
- Run `sha256sum -c docs/SHA256SUMS.txt` to confirm the artifacts match the published manifest.
- Verification is by the scripts in this repo; the [verification report](SYNDICATE_VERIFICATION_REPORT_WR140.pdf) is self-published and is not an outside audit.

## Design rules

- Models propose, scripts verify. An AI agent's claim is never evidence by itself.
- Unverified or timed-out results are kept out of result tables.
- Orchestration services listen on the local machine only and secrets are kept out of published files.

