---
type: Insight
symbol: 💡
title: explicit template predicate instantiation prevents callable ambiguity
related: [header-addition-and-verification-lifecycle.md, no-heap-probe-derivation.md]
---
When a public API accepts a callable and an example uses a function template such as `is_even`, pass an explicit instantiation such as `is_even<int>` rather than the bare template name. Avoid retaining an unconstrained fallback overload beside the supported overload: it can leave `is_even<int>` unresolved or ambiguous. Bound the diagnostic fallback with `!SupportedIntegralScalar<T>` so supported `T` types resolve only through the admissible overload. Keep lambda examples generic or explicit by source element type, and remove volatile runtime inputs from ordinary API evidence.
