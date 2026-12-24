---
type: Insight
symbol: 💡
title: sequence source admission forbids avoidable producer whitelists
related: [requirements/requirements-module-2.md, producer-plan.md, producer-inventory.md]
---
Public sequence-consuming free functions must admit sources through `CljonicSource`, a named capability concept, or an operation-specific narrower capability combination.

Avoid fixed `producer_kind_of_v` or producer-family lists. Registering a collection or producer kind must not require edits to unrelated consumers. Operation-specific narrowing is allowed only when a binding requirement defines a real semantic exclusion, documents that domain, and specifies a targeted rejection diagnostic.

This invariant is binding in `REQ-CAP-006A` and the producer plan/inventory preserve it as a repository-wide rule.
