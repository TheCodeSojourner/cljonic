# Cljonic Producer Source Inventory

## Status

Phase 1 inventory evidence. This document does not approve contract changes,
API promotion, implementation, or repository behavior changes.

## Priority Audit

| API | Binding contract / requirements | Current collection admission | Current producer admission | Admission mechanism | Lifecycle | Finding |
|---|---|---|---|---|---|---|
| `peek` | `REQ-COLL-*` / `specs/primitives/peek.allium` | Vector and Queue | None | Explicit collection concepts | **excluded** | Producer consumption is deliberately outside the binding contract; it remains a collection-only operation. |
| `conj` | `specs/primitives/conj.allium` | Vector, Set, Map, Queue, and String | None | `ConjableCollection` | **excluded** | Producer consumption is deliberately outside the binding contract; result semantics require copy-on-add collections. |
| `some` | `REQ-FN-057`, `REQ-FN-058`, `REQ-FN-068`, `specs/sequences/some.allium`, `specs/sequences/has-some.allium`, `specs/sequences/try-family.allium` | All `CljonicSource` collections and producers | Capability-based admission under `CljonicSource`; no producer-kind whitelist | Requirements, vocabulary, architecture, specifications, tests, and implementation now converge on `CljonicSource` | **complete** | `some`, `has_some`, and `try_some` admit every capability-compatible `CljonicSource`; focused ordinary and compile-failure gates pass. |
| `frequencies` | `REQ-FN-055`, `specs/sequences/frequencies.allium` | All `CljonicSource` collections and producers | Capability-based admission under `CljonicSource`; no producer-kind whitelist | Requirements, vocabulary, architecture, specifications, tests, implementation, no-heap evidence, Doxygen, and generated header now converge on `CljonicSource` | **complete** | `frequencies` admits every capability-compatible `CljonicSource`; focused ordinary and compile-failure gates pass. |
| `group_by` | `REQ-FN-056`, `specs/sequences/group-by.allium` | All `CljonicSource` collections and producers | Capability-based admission under `CljonicSource`; no producer-kind whitelist | Requirements, vocabulary, architecture, specifications, tests, implementation, no-heap evidence, Doxygen, and generated header now converge on `CljonicSource` | **complete** | `group_by` admits every capability-compatible `CljonicSource`; focused ordinary and compile-failure gates pass. |
| `distinct` | `REQ-FN-048`, `specs/sequences/distinct.allium` | All capability-compatible `CljonicSource` collections and producers except Map, Set, and MapEntry | Capability-based admission under `CljonicSource`; no producer-kind whitelist | Requirements, vocabulary, architecture, specifications, tests, implementation, no-heap evidence, Doxygen, and generated header now converge on `CljonicSource` | **complete** | `distinct` admits every capability-compatible `CljonicSource` except its binding Map, Set, and MapEntry exclusions; focused ordinary and compile-failure gates pass. |
| `flatten` | `REQ-FN-052`, `specs/sequences/flatten.allium` | Capability-compatible `CljonicSource` collections and producers except Map, Set, and MapEntry | Capability-based admission under `CljonicSource`; no producer-kind whitelist | `FlattenSource` plus nested-leaf concepts | **complete** | Requirements, vocabulary, architecture, Allium, tests, implementation, no-heap evidence, Doxygen, generated-header evidence, and strict traceability now converge on capability-compatible `CljonicSource` admission. |

## Cross-Cutting Evidence

- `CljonicSource` is a capability/nominal combination:
  `CljonicCollection || CljonicProducer`, plus `NothrowConstInputRange`
  ([cljonic-concepts.hpp](/home/hairfire/Downloads/junk/cljonic/src/cljonic-concepts.hpp)).
- `CljonicProducer` is a closed nominal domain. Producer kinds are registered
  by `producer_traits`; consumers should not maintain a broad kind whitelist
  merely to traverse every admitted producer.
- The priority implementation sweep found avoidable `producer_kind_of_v`
  whitelists in `distinct` and `flatten`; `distinct` and `group_by` are reconciled and removed.
- `peek` and `conj` have binding collection-only semantics and are not candidate
  producer migrations without separate result and traversal contracts.
- Explicit exclusions are meaningful when the repository already binds them,
  such as `distinct(Map)`, `distinct(Set)`, `flatten(Map)`, `flatten(Set)`,
  and `flatten(MapEntry)`.

## Initial Conclusions

1. No source-convergence implementation change is authorized by this inventory.
2. `peek` and `conj` are `excluded`, not merely unimplemented.
3. `some`, `has_some`, and `try_some` are **complete**: requirements, vocabulary,
   architecture, Allium, tests, implementation, no-heap evidence, Doxygen, and
   strict traceability now converge on `CljonicSource`.
4. `distinct` is **complete** across requirements, vocabulary, architecture,
   Allium, tests, implementation, no-heap evidence, Doxygen, and the generated header.
   `flatten` is complete across requirements, vocabulary, architecture, Allium,
   tests, implementation, no-heap evidence, Doxygen, the generated header, and
   strict traceability.
   `group_by` is complete across requirements, vocabulary, architecture, Allium,
   tests, implementation, no-heap evidence, Doxygen, and the generated header.
5. Planned future producers may require additional reconciliation only after
   their own contracts exist.

## Remaining Binding Audit

| API family | Source admission | Result / behavior | Lifecycle | Finding |
|---|---|---|---|---|
| `first`, `second`, `last`, `ffirst`, `fnext`, `has_*`, `try_*` presence variants | Collections, producer types, and fixed pair/tuple or MapEntry overloads where separately bound | Element projection or presence result | **complete** or operation-specific **thin** | Consumer domain is represented with nominal collection/producer concepts or explicit pair/tuple/MapEntry overload families. Partition is the one known nominal special case. |
| `next`, `rest`, `has_next`, `has_rest` | Collections or admitted producers with tail support | Tail / presence behavior | **complete** | Producer tail admission is capability/forwarding-based rather than one global kind whitelist. |
| `take`, `drop`, `take_while`, `drop_while`, `take_last`, `drop_last`, `butlast`, `take_nth`, `dedupe`, `partition`, `interleave`, `interpose`, `split_at` | `CljonicSource`, producer concepts, or operation-specific admitted-source concepts | Owning lazy/eager producer or split result | **complete** for active implementations; `partition` binding is complete while implementation approval remains separate | These APIs establish the main capability-based source patterns and should seed shared concepts after reconciliation. |
| `map`, `filter`, `filterv`, `reduce` | `CljonicSource` for source parameters; callbacks add copy, nonthrow, and invocation requirements | Owning producer or eager collection/accumulator | **complete** | Admission is capability-based and operation-specific element/callback checks remain separate. |
| `count`, `is_empty`, `not_empty`, `seq`, `not_equal`, `equal`, `fits_into`, `into` | `CljonicSource` or collection/producer capabilities | Count, emptiness, materialization, equality, or fit result | **complete** | These are cross-source consumers; they provide reusable source-domain patterns. |
| `contains`, `get`, `assoc`, `dissoc`, `disj`, `pop`, lookup/presence helpers | Collection or collection-like nominal domains, not sequence-consumer `CljonicSource` in every case | Collection lookup/modification result | **excluded** or operation-specific | Producer semantics are not binding unless the operation has a documented sequence-preserving result. |
| `flatten` nested support | Capability-compatible `CljonicSource` nested values except Map, Set, and MapEntry | Finite flattened producer | **complete** | Capability-compatible source admission replaces nested producer-kind whitelists; nested leaf and nesting capabilities are reconciled. |

## Deferred and Candidate Names

The following names are not promoted by this inventory. They remain
**deferred** or **candidate** until binding requirements and operation-specific
contracts exist:

`sequence`, `bounded_count`, `nth`, `nfirst`, `nnext`, `mapcat`,
`map_indexed`, `keep`, `keep_indexed`, `filterv`, `mapv`, `remove`,
`replace`, `reverse`, `sort`, `sort_by`, `shuffle`, `partition_all`,
`partition_by`, `partitionv`, `partitionv_all`, `split_with`,
`reductions`, `transduce`, `not_every`, `not_any`, `apply`, `rand_nth`,
`zipmap`, `cons`, `doall`, `dorun`, `doseq`, `for`.

`filterv` is already implemented as a distinct eager operation and should not
be reclassified by this unimplemented-name inventory. `nth`, `nfirst`, and
`nnext` remain deferred unless a separate contract changes that state.
Collection-only candidates such as `peek`, `conj`, `pop`, lookup, key, and
mutation APIs require separate result-shape or mapping approvals before
producer consumption can be considered.

## Phase 1 Completion Criteria

The priority and remaining binding inventories identify the implemented source
domains, explicit gates, binding exclusions, active capability patterns, and
deferred names. It does not infer implementation or contract changes.

`second` is capability-compatible across every `CljonicSource`; `next` now
admits every capability-compatible cljonic producer, and no producer-kind
consumer edit is required. `get` is a closed collection-only lookup API:
it admits Map, Set, Vector, and String and rejects every producer, including
Partition. Collection-only exclusions remain `peek` and `conj` unless future
contracts explicitly authorize producer semantics.

## Clojure Candidate Crosswalk

The first priority audit did not uniformly consider every Clojure name in the
candidate list. The following crosswalk records whether a Cljonic equivalent
is represented across requirements, vocabulary, architecture, Allium, tests,
source, and documentation. An entry may appear in only one or more surfaces;
surface presence is not an implementation approval.

| Clojure family | Cljonic equivalent or status | Surfaces represented | Candidate classification |
|---|---|---|---|
| `seq`, `sequence`, `first`, `second`, `last` | `seq`, `first`, `second`, `last` | Req/vocab/arch/spec/test/src/docs | Producer consumer candidates; active or binding contracts determine exact behavior |
| `next`, `rest`, `ffirst`, `nnext`, `nthnext`, `nthrest` | `next`, `rest`, `ffirst`, `nnext`, `nthnext`, `nthrest` | Mixed; most are complete, while planned `nnext` remains limited | Producer tail consumers require the existing tail/capability rules |
| `nfirst`, `nnext`, `nth` | No complete Cljonic equivalents for the Clojure composites | Requirements/archive mentions do not currently establish complete all-surface contracts | **Deferred** |
| `butlast`, `take-last`, `take-nth`, `drop-last`, `split-at` | Implemented or binding Cljonic names | Req/vocab/arch/spec/test/src/docs for active families | Producer-consumer or producer-result candidates |
| `peek`, `count`, `bounded-count` | `peek`, `count`; no `bounded_count` equivalent | `peek` and `count` have broad surface coverage; bounded count is absent | `peek` is collection-only; producer count is covered by `count` and separate contracts |
| `map`, `pmap`, `mapv`, `mapcat`, `map-indexed`, `keep`, `keep-indexed` | `map`, `filterv`, `mapv`, `mapcat`, `map-indexed`, `keep`, `keep-indexed` as planned or partial names | Mixed; `map`, `filterv`, and `mapv` have varying surface coverage | Binding or implementation status is name-specific; none are promoted by analogy |
| `filter`, `filterv`, `remove`, `replace` | `filter`, `filterv`; `remove` and `replace` planned | Req/spec/test/src/docs are not uniform | `filter` is an active producer consumer; others require separate contracts |
| `distinct`, `dedupe`, `flatten` | `distinct`, `dedupe`, `flatten` | Req/vocab/arch/spec/test/src/docs | `distinct`, `dedupe`, and `flatten` are capability-based and complete across their binding surfaces |
| `concat`, `interleave`, `interpose` | `interleave`, `interpose`; no active `concat` equivalent | Mixed; `concat` is only a planned-name mention | Separate producer result-source contracts are required |
| `reverse`, `sort`, `sort-by`, `shuffle` | Mostly planned names; no complete six-surface contracts | Weak or absent coverage beyond requirements/archive mentions | **Deferred**; callback and result ownership remain unresolved |
| `take`, `take-while`, `drop`, `drop-while`, `drop-last`, `cycle` | Active Cljonic producers/free functions | Req/vocab/arch/spec/test/src/docs | Complete or binding producer families |
| `partition`, `partition-all`, `partition-by`, `partitionv`, `partitionv-all`, `split-with`, `splitv-at` | `partition` and `split_at` binding/active families; remaining names planned | Mixed | `partition`, `partition-all`, and `partition-by` each require operation-specific contracts |
| `map`, `filter`, `keep`, `take`, `drop`, `drop-while`, `map-indexed`, `partition-by`, `take-nth`, `distinct`, `dedupe`, `interleave`, `interpose` | Repeated producer-cycle and composition context | Their underlying Cljonic names determine coverage | Reaudit through the underlying source-consumer contract, not Clojure repetition |
| `reduce`, `reductions`, `transduce` | `reduce`; `reductions` and `transduce` planned | `reduce` is complete across all surfaces; others are partial or absent | Only `reduce` is implementation-ready |
| `every?`, `not-every?`, `some`, `not-any?`, `frequencies`, `group-by` | `is_every`, `not_every`, `some`, `not_any`, `frequencies`, `group_by` where represented | Mixed; active names differ by surface | Binding status must govern; Clojure spelling alone does not promote an API |
| `into`, `vec`, `set` | `into`, collection factories and set/collection operations | Broad for `into`; factory-specific coverage varies | Existing materialization and source-domain rules apply only where contracted |
| `apply`, `rand-nth`, `zipmap` | `apply`, `rand_nth`, `zipmap` have no uniform complete contracts | Mostly requirements/archive mentions or absent | **Deferred** |
| `list*`, `cons`, `conj`, `concat`, `into`, `vec`, `set` | `conj` has binding collection-only behavior; others vary | Mixed | `conj` and mutation/collection names are not automatically producer consumers |
| `doall`, `dorun`, `doseq`, `for` | Mostly no Clojure-equivalent implementation contract | `for` has broader architectural mentions; `doall`/`dorun`/`doseq` are absent or docs-only | **Deferred** |
| `cycle`, `take`, `drop`, `partition`, `partition-all`, `partition-by`, `take-nth`, `distinct`, `dedupe`, `interleave`, `interpose` | Existing or planned Cljonic producer names | Mixed by underlying API | Producer consumption is name- and contract-specific |

## Crosswalk Conclusion

The complete Clojure list has not meant a complete current Cljonic API
convergence. The repository has strong all-surface coverage for active families
such as `seq`, `first`, `next`, `take`, `drop`, `map`, `filter`, `reduce`,
`interleave`, `interpose`, `frequencies`, `group_by`, `some`, `distinct`,
`dedupe`, and `flatten`. It has partial or absent coverage for planned names
such as `bounded_count`, `nfirst`, `nnext`, `mapcat`, `map_indexed`, `keep`,
`keep_indexed`, `remove`, `reverse`, `sort`, `sort_by`, `shuffle`,
`partition_all`, `partition_by`, `partitionv`, `partitionv_all`,
`split_with`, `reductions`, `transduce`, `not_every`, `not_any`, `apply`,
`rand_nth`, `zipmap`, `cons`, `doall`, `dorun`, and `doseq`.

This crosswalk adds evidence; it does not promote any planned name.

## Completed Producer Convergence Evidence

The `some`, `has_some`, and `try_some` family is complete as of 2026-12-22:

- Requirements, vocabulary, architecture, and Allium specifications admit
  `CljonicSource` without producer-kind whitelists.
- Implementation uses `SomeSource = concepts::CljonicSource<Source>`.
- Ordinary tests cover Interleave and Partition producer observations.
- `some` and `has_some` compile-failure gates pass.
- The dedicated no-heap Some probe covers collection and producer behavior,
  including Interleave, Partition, and `try_some`.
- Doxygen source examples include a producer case and compile through the
  generated public header.
- Strict traceability and `make upsert-gate-fast` pass.

## Phase 2 Priority Ranking

This ranking follows [producer-plan.md](/home/hairfire/Downloads/junk/cljonic/producer-plan.md)
Phase 2: explicit producer-kind gates first, collection-only sequence APIs
second, broad source consumers third, mixed overload families fourth, and
planned APIs last.

### 1. Explicit producer-kind gates

| Priority | API | Gate | Priority result |
|---|---|---|---|
| 1 | `get` | Closed collection lookup domain | Complete: Map, Set, Vector, and String only; all producers rejected |
| 2 | `second` | Every capability-compatible `CljonicSource` | Capability-based admission; no producer-kind consumer edit |

`some`, `has_some`, `try_some`, `frequencies`, `group_by`, `distinct`, and
`flatten` are removed from the active priority table because their
`CljonicSource` producer-convergence work is complete and verified.

The nominal producer gates in `get` and `second` should not be conflated with
the five broad consumer whitelists. They protect operation-specific
`Partition` behavior and require separate reconciliation.

### 2. Collection-only sequence-like APIs

- `peek`: Vector and Queue only; explicit exclusion remains candidate for
  producer semantics only after a separate bounded/empty result contract exists.
- `conj`: Collection-only copy-on-add behavior; explicit exclusion remains
  unless a separate producer result shape is approved.
- Collection lookup/mutation families such as `pop`, `contains`, `assoc`,
  `dissoc`, `disj`, and key helpers: audit only for actual sequence semantics;
  collection membership or mutation is not automatic producer consumption.

### 3. Existing `CljonicSource`/`CljonicProducer` consumers

Representative complete or near-complete APIs include `seq`, `first`, `second`,
`last`, `next`, `rest`, `ffirst`, `fnext`, `nthnext`, `nthrest`, `map`,
`filter`, `filterv`, `reduce`, `take`, `drop`, `take_while`, `drop_while`,
`take_last`, `drop_last`, `butlast`, `take_nth`, `dedupe`, `partition`,
`split_at`, `interleave`, `interpose`, `count`, `is_empty`, `not_empty`,
`fits_into`, and `into`.

These APIs do not currently take priority for whitelist replacement. They
serve as the evidence set for reusable source, callback, count, ownership,
nothrow, and independent-observation concepts.

### 4. Mixed and planned APIs

Mixed collection/producer overload families remain after the direct whitelist
and collection-only passes. Planned names remain deferred until their own
binding contracts exist, including `nfirst`, `nnext`, `nth`, `bounded_count`,
`mapcat`, `map_indexed`, `keep`, `keep_indexed`, `remove`, `replace`,
`partition_all`, `partition_by`, `partitionv`, `partitionv_all`, `split_with`,
`reductions`, `transduce`, `not_every`, `not_any`, `apply`, `rand_nth`,
`zipmap`, `cons`, `doall`, `dorun`, and `doseq`.

## Phase 2 Conclusion

No contract, requirement, vocabulary, architecture, Allium, test,
implementation, or documentation change is authorized yet.

The completed `some`/`has_some`/`try_some`, `frequencies`, `group_by`,
`distinct`, and `flatten` convergence is evidence for the repository-wide
capability pattern.
The next contract-reconciliation candidate is the next approved producer audit
target, not a previously completed producer.
`peek` and `conj` remain second-tier collection-only exclusions.
