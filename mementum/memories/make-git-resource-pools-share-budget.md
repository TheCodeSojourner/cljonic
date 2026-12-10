---
type: Insight
symbol: 💡
title: make-git resource pools share the bounded budget
related: [make-target-strategy.md, ai-upsert-quality-loop.md]
---

Run independent `make git` resource profiles through one bounded Python subprocess pool. Sanitizer, coverage, and no-heap must be sibling work with failure propagation rather than one chain. Run no-heap source scans and probe builds in the same bounded pool, then symbols and runtime execution after build completion. Keep `_git-preflight` targets parallel through Make, while one pool owns its child concurrency. Use `VALIDATION_JOBS` consistently; do not introduce an independent low or fixed worker limit. Preserve ordered failure output and stop queued work after a failure.
