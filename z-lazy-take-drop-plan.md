# Lazy Take and Drop Producer Upsert Plan

This plan converts `take(count, source)` and `drop(count, source)` from eager
bounded `Vector` results to lazy owning producers, then identifies existing APIs
that can benefit from the new producer primitives.

This is a staged approval and implementation plan. Complete one step at a time.
Do not begin implementation in a later step until the preceding contract,
specification, and approval gates have passed.

## Current baseline

- `take(count, source)` returns a finite owning `TakeProducer`.
- `drop(count, source)` returns a finite owning `DropProducer`.
- `drop_last(count, source)` and `butlast(source)` return
  lazy `DropLastProducer` views.
- `take_nth`, `filter`, `map`, `take_while`, `drop_while`, and several other APIs
  already return or define lazy producers.
- `take_last` remains eager until a separately approved contract changes it.
- Requirements `REQ-FN-037` and `REQ-FN-038` define the active lazy
  `TakeProducer` and `DropProducer` contracts.

## Working rules

- Human approval is required before implementation and after contract changes.
- Follow repository order:
  1. Requirements
  2. Vocabulary
  3. Architecture
  4. Allium specifications
  5. Tests
  6. Implementation
- Run focused gates before full-convergence gates.
- Keep `take_last` eager unless a separate future contract approval changes it.
- Promote or upsert each existing API separately.
- For every API return-type migration, preserve the repository order:
  requirements, vocabulary, architecture, Allium specifications, tests,
  implementation.
- Separate return-type and callback policy changes from collection method/API
  surface removal. A free-function migration is not approval to remove member
  APIs until the API-surface change is separately contracted.
- A lazy result must own all source and callback state it needs; construction
  must not traverse or invoke callbacks unless the approved operation contract
  explicitly says otherwise.
- Callback traversal assumes pure functions.
- Pure functions may be called repeatedly by independent traversals or
  recomputation without changing semantic results.
- Minimize memory and producer state, even when this sacrifices execution time.
- Independent or repeated callback traversal is approved.
- Ring buffers are not approved.
- Result caching and cross-traversal caching are not approved.
- A callback that maintains mutable state or relies on side effects is outside
  the pure-callback assumption and is not part of the contract unless a future
  operation-specific decision expressly approves it.

## Clojure implementation reference rule

Clojure source and documentation may be consulted during implementation as
guidance for algorithms, composition, and edge-case discovery.

Clojure reference material must not author or replace Cljonic requirements,
vocabulary, architecture, Allium specifications, tests, or obligations.
Those artifacts must derive from approved Cljonic contracts and repository
conventions.

For an implementation step with a useful Clojure counterpart:

1. Consult the official Clojure implementation or API documentation.
2. Identify implementation mechanics that are relevant to C++ producer code.
3. Separate useful guidance from Clojure behaviors that Cljonic intentionally
   differs from.
4. Reapply the approved Cljonic contract.
5. Record a concise source reference and implementation rationale in the
   session handoff.

Do not use Clojure as evidence that a Cljonic contract is already approved.
Do not copy Clojure implementation details that conflict with no-heap behavior,
bounded observation windows, result/cache prohibitions, pure callback rules,
compile-time rejection, or existing callback-state semantics.

## Autonomous execution contract

A future session that is told to execute a step must start by reading this
document and the repository status, then perform only that step.

Before editing:

1. Read the step's prerequisites, scope, deliverables, stop gate, and validation.
2. Read all named existing requirements, vocabulary, architecture, Allium,
   headers, tests, scripts, and Make targets before changing artifacts.
3. Implement only the repository order required by that step.
4. Stop at the step's approval gate or unresolved decision.
5. Update this document's session handoff at the end of the step.
6. Leave product changes uncommitted unless the human has explicitly requested
   the repository git workflow.

Never silently:

- Rename or introduce a producer type without updating its vocabulary and
  requirements.
- Add source admission to one API without propagating the capability closure.
- Change existing eager API behavior in the implementation before its
  requirements and Allium contract are approved.
- Add result caching, ring-buffer state, or heap-backed result storage.
- Replace pure callback replay with stateful callback assumptions.
- Update generated `cljonic.hpp` by hand. Rebuild or regenerate it through
  the repository workflow.
- Commit or push changes.
- Treat a Deferred or future inventory item as binding.

## Step status

```text
Step 1:  approved; complete
Step 2:  test work complete
Step 3:  implementation complete
Step 3 coverage: 100.0% source-line coverage
Step 4:  approved; contract complete
Step 5:  test work complete
Step 6:  implementation complete; focused validation passes
Step 7:  producer-domain propagation complete
Step 8:  complete; contract, tests, implementation, specs, traceability, probes, and docs evidence converged
Step 9:  implementation approved; existing implementation verified (2026-12-18)
Step 10: contract and implementation complete
Step 11: complete for the selected DropLastProducer contract
Step 12: implementation complete; focused/full tests, no-heap, docs, lint, coverage, compile-fail, and ButLast trace checks pass; follow-up Allium, strict traceability, and upsert-gate-fast verification clears the previously recorded blockers
Step 13: complete; contract, specifications, implementation, focused/full tests, no-heap, docs, traceability, and upsert-gate-fast verification pass
Step 13A: complete; standard std::pair/std::tuple first and second overloads
Step 13B: complete; HasFirst pair/tuple presence and public HasSecond API
Step 14: complete; binding contract, requirements, vocabulary, architecture, Allium, implementation, modular/single-header tests, no-heap, documentation, strict traceability, and generated-header convergence pass under REQ-FN-076
Step 15: complete; partition-all contract, requirements, vocabulary, architecture, Allium, implementation, modular/single-header tests, no-heap, compile-fail, and generated-header convergence pass under REQ-FN-077
Step 16: contract and implementation complete
Step 17: complete; contract, implementation, tests, no-heap, Doxygen, compile-fail, traceability, and fast gate converge under REQ-FN-079
Step 18: blocked by Steps 1-6
Step 19: policy only
Step 20: blocked until approved steps are complete
Step 21: blocked until Step 20 and required human collaboration
Step 22: deferred API-surface audit
```

## Step 1: Contract the lazy `TakeProducer`

Upsert `take(count, source)`.

Specify:

- A finite owning `TakeProducer`.
- Count and source copied by value at construction.
- No source traversal or callback invocation during construction.
- No eager `Vector` result.
- Exact `count(result)` semantics for the observable bounded window.
- Normalized count behavior for zero, negative, and oversized counts.
- Source exhaustion and the configured observation cap.
- Callback timing for `Repeatedly` and `Iterate`.
- Callback-state preservation.
- Repeated pure callback traversal is permitted.
- No result cache or ring buffer is approved.
- Map and Set logical traversal ordering.
- Rejection diagnostics for unsupported sources, count types, and arity.
- `constexpr`, non-throwing, non-allocating, non-mutating, and no-RTTI behavior.

Update:

- `REQ-FN-037`.
- Take vocabulary entry.
- Architecture take contract.
- The dedicated take Allium specification.
- Traceability obligation IDs.

Deliverables:

- One explicit `TakeProducer` contract.
- One updated requirement block.
- One vocabulary term.
- One architecture lambda contract.
- One active Allium entity and invariant set.
- A traceability snapshot that will include the new obligations.

Stop conditions:

- Any unresolved callback or count rule is an approval question, not an
  implementation guess.
- Do not edit `take` implementation or tests in this step.

Approval gate:

- Do not implement until the human approves the producer contract.

## Step 2: Test the lazy `TakeProducer` contract

Before implementation, add or change tests that cover:

- Collections.
- Range, Repeat, Cycle, Iterate, and Repeatedly.
- Zero and negative counts.
- Counts larger than the source window.
- Actual source exhaustion below its count bound.
- Nested TakeProducer sources.
- Take over existing lazy producers.
- Callback timing and callback-state behavior.
- Repeated pure callback traversal is permitted.
- No result cache or ring buffer is approved.
- Map and Set ordering as semantically unordered.
- Compile-failure diagnostics.
- No-heap behavior.

Deliverables:

- Ordinary modular and single-header test coverage.
- Existing test file:
  `tests/cljonic-take-spec-tests.cpp`.
- Dedicated `take` compile-failure coverage.
- TRACE_ID references for every TakeProducer Allium obligation.
- No-heap coverage if the implementation contract requires it.

Use the repository's established focused test patterns. If no take compile-fail
target exists, add the target and script as test-infrastructure deliverables
before implementation.

Then run:

```sh
make cljonic
make take-compile-fail
make traceability-spec-to-code
make upsert-gate-fast
```

Stop if the tests require implementation details that alter the approved
contract.

## Step 3: Implement `TakeProducer`

Implement `TakeProducer` and its producer-kind/trait integration.

Implementation scope:

- Add or upsert `src/cljonic-take.hpp`.
- Add `TakeProducer` and producer traits.
- Add public concept/producer-kind admission.
- Add no-heap-safe storage and iterator behavior.
- Add Doxygen examples.
- Add `take` umbrella/amalgamation propagation.

Verify:

- Modular and single-header builds.
- `take` compile-failure gate.
- No-heap probe.
- Targeted coverage.
- Existing take Doxygen examples.
- Amalgamation and public umbrella exports.

Do not proceed until focused validation passes.

## Step 4: Contract the lazy `DropProducer`

Upsert `drop(count, source)`.

Specify:

- A finite owning `DropProducer`.
- Count and source copied by value at construction.
- No source traversal or callback invocation during construction.
- No eager `Vector` result.
- Exact `count(result)` semantics.
- Normalized count behavior.
- Counts larger than or equal to the source window.
- Actual source exhaustion.
- Skipped values consume the original observation budget.
- Callback timing for skipped and retained values.
- Callback-state preservation.
- Repeated pure callback traversal is permitted.
- No result cache or ring buffer is approved.
- Repeated traversal behavior.
- Map and Set logical traversal ordering.
- Rejection diagnostics.

Update:

- `REQ-FN-038`.
- Drop vocabulary entry.
- Architecture drop contract.
- The dedicated drop Allium specification.
- Traceability obligation IDs.

Deliverables:

- One explicit `DropProducer` contract.
- One updated requirement block.
- One vocabulary term.
- One architecture lambda contract.
- One active Allium entity and invariant set.
- A traceability snapshot that will include the new obligations.

Stop conditions:

- Define whether `count(result)` requires an independent bounded observation.
- Do not edit `drop` implementation or tests in this step.

Approval gate:

- Do not implement until the human approves the producer contract.

## Step 5: Test the lazy `DropProducer` contract

Before implementation, add or change tests that cover:

- Collections and all existing producer sources.
- Zero and negative counts.
- Counts equal to or larger than the observation window.
- Actual short-source exhaustion.
- One traversal of skipped and retained values.
- Nested DropProducer sources.
- Drop over existing lazy producers.
- Callback timing and callback-state behavior.
- Repeated pure callback traversal is permitted.
- No result cache or ring buffer is approved.
- Map and Set ordering.
- Compile-failure diagnostics.
- No-heap behavior.

Deliverables:

- Ordinary modular and single-header test coverage.
- Existing test file:
  `tests/cljonic-drop-spec-tests.cpp`.
- Dedicated `drop` compile-failure coverage.
- TRACE_ID references for every DropProducer Allium obligation.
- No-heap coverage if the implementation contract requires it.

Use repository patterns for compile-failure scripts and Make targets. A missing
`drop-compile-fail` target must be added through test infrastructure as part of
this step.

Then run:

```sh
make cljonic
make drop-compile-fail
make traceability-spec-to-code
make upsert-gate-fast
```

## Step 6: Implement `DropProducer`

Implement `DropProducer` and its producer-kind/trait integration.

Implementation scope:

- Add or upsert `src/cljonic-drop.hpp`.
- Add `DropProducer` and producer traits.
- Add public concept/producer-kind admission.
- Add no-heap-safe storage and iterator behavior.
- Add Doxygen examples.
- Add `drop` umbrella/amalgamation propagation.

Verify:

- Modular and single-header builds.
- `drop` compile-failure gate.
- No-heap probe.
- Targeted coverage.
- Existing drop Doxygen examples.
- Amalgamation and public umbrella exports.

## Step 7: Extend shared producer-domain admission

Propagate TakeProducer and DropProducer through the closed source domain.

Review and update:

- Producer concept membership.
- Producer-kind traits.
- `map`.
- `filter` and `filterv`.
- `take_nth`.
- `take_while` and `drop_while`.
- `interleave`.
- `interpose`.
- `flatten`.
- `distinct` and `dedupe`.
- `count`, `is_empty`, `seq`, and the presence predicates.
- `fits_into` and `into`.
- Compile-failure and no-heap gates.

Run the producer-domain convergence gates after the source admission is complete.
This step establishes DropProducer source admission. It does not define or
implement the Step 8 lazy `next` result migration.

## Step 8: Contract and upsert the lazy `next` tail family

Adopt the following general behavior:

- `next(source)` is the generic tail API implemented as `drop(1, source)`.
  It is not a collection-specific, eager materialization operation and is not
  another specialized producer-tail operation.
- `rest(source)` remains an exact forwarding alias for `next(source)`.
- `has_next(source)` reports whether `next(source)` has at least one observable
  tail element. It uses the generic tail admission and preflight policy; it
  does not test a collection-specific type or producer-specific tail mechanism.
- `has_rest(source)` remains an exact forwarding alias for `has_next(source)`.
- Collections are admitted as sources but do not receive a collection-specific
  eager tail result or collection-specific `next` implementation.
- All supported tail results are lazy, owning `DropProducer` values with the
  source copied by value. The C++ return type and ownership are part of the
  contract, not an implementation detail.
- No specialized `next` tail should be retained unless it provides a separately
  demonstrated memory or contract benefit. Specialized implementations are not
  added merely to preserve an existing eager or same-kind result.
- Construction copies the source and count and performs no source traversal or
  callback invocation.
- Iteration and exact `count(result)` follow the approved `DropProducer`
  contract.
- Callback-backed sources defer callback work to traversal.
- Repeated pure callback traversals may recompute callback work. Stateful
  callback assumptions remain outside the contract unless a separate operation
  explicitly approves them.
- Existing eager collection and callback-advancement tail semantics are
  replaced; they are not compatibility exceptions to this migration.
- Ring buffers and result/source/callback caches are prohibited.
- The migration may remove or stop using specialized collection `next`/`rest`
  methods only under a separate API-surface decision. The same is true for
  specialized producer tail traits and methods. Removing a member API is not
  an automatic consequence of changing its free-function return type.

Use this staged ordering:

### Step 8A: Contract migration

Update:

- Existing requirements for `next`, `rest`, `has_next`, `has_rest`, collections,
  sequence sources, callback timing, and result types.
- Next/rest/has-next/has-rest vocabulary entries.
- Architecture tail-admission and free-function composition contracts.
- Dedicated primitive Allium specifications.
- Traceability obligation IDs and snapshot.
- Exact collection-source and producer-source admission lists.
- Exact `has_next`/`has_rest` presence semantics and callback timing.
- Whether collection member APIs continue as compatibility aliases, are
  removed, or are deferred for a later API-surface contract.
- The repository-wide consequence for existing next-tail overload traits,
  specialized tail access helpers, and downstream documentation.

Stop condition:

- Do not edit tests or implementation until the contract, diagnostics,
  collection-source admission, callback timing, and exact count semantics are
  approved.

Approval gate:

- Human approval is required before test work.

### Step 8B: Test lazy tail behavior

After contract approval, change or add tests for:

- Collections and every existing admitted producer source.
- Empty and singleton sources.
- Presence behavior for `has_next(source)` and `has_rest(source)`.
- Collection free-function-only behavior and any separately approved member
  compatibility behavior.
- Negative and zero counts are not applicable to `next`; the fixed drop count
  is exactly one.
- Nested `next`/`rest` calls and nested `DropProducer` sources.
- Callback timing and state preservation.
- Independent repeated traversal and callback replay.
- Map and Set logical traversal.
- Compile-failure diagnostics for unsupported sources and wrong arity.
- No-heap behavior.
- Modular and single-header builds.
- A traceability entry for every new or changed Allium obligation.
- Dedicated `next` and tail-family compile-failure infrastructure, created
  only as test deliverables, if no existing target covers the changed domain.

Run focused validation:

```sh
make cljonic
make next-compile-fail
make traceability-spec-to-code
make upsert-gate-fast
```

Stop condition:

- Do not implement until the lazy-tail tests are red against the old behavior
  and the approved contract is not changed by test mechanics.

Approval gate:

- Human approval is required before implementation.

### Step 8C: Implement lazy tail behavior

After test approval:

- Replace collection-specific and producer-specific eager tail mechanisms with
  the generic `drop(1, source)` composition for admitted sources.
- Do not remove collection tail member APIs in this implementation step.
  Collection member removal is a separate API-surface migration and approval
  gate, even when the free-function result contract changes here.
- Reconcile `next`, `rest`, `has_next`, and `has_rest` propagation.
- Remove specialized `next` trait/admission mechanisms that no longer serve
  behavior.
- Update public umbrella exports and the amalgamated header through repository
  regeneration tools.
- Reconcile Doxygen and examples.

Run focused validation:

```sh
make cljonic
make next-compile-fail
make no-heap
make traceability-spec-to-code
make upsert-gate-fast
make docs-examples
```

Stop condition:

- Do not proceed to later plan steps until focused validation passes.

## Step 9: Define and upsert `nthrest` and `nthnext`

This step contracts, implements, and verifies both APIs after Step 8
completion.

`nthnext(source, n)` is a tail result. It is exactly `drop(n, source)`:

- Add binding requirement `REQ-FN-071`.
- Return a lazy owning `DropProducer` of the source element type.
- Use source-first, count-second argument order.
- Inherit all source admission, count normalization, observation-window,
  callback, exact-count, and diagnostic behavior from `drop(n, source)`.
- Negative counts and counts beyond the source window return the same result as
  `drop(n, source)`.

`nthrest(source, n)` is an exact alias of `nthnext(source, n)` and therefore
of `drop(n, source)`.

Step 9 handoff (2026-12-18): The user approved Step 9 implementation. The `nthnext`/`nthrest` forwarding implementations, focused alias tests, no-heap probes, and documentation examples were already present from earlier work; no product code changes were required. Verified modular and single-header focused tests (2/2), `make no-heap`, `make diagnostic-coverage`, `make docs-examples` (147 examples), `make traceability-spec-to-code`, `make upsert-gate-fast`, and `git diff --check`. Step 9 is complete.

## Step 10: Reconsider `drop_last`

Use the Clojure-style lazy composition model:

- The implementation conceptually uses independent or repeated source views.
- It minimizes producer state.
- It does not introduce a ring buffer.
- It does not cache source values or callback results.

The Clojure-style design conceptually uses a lookahead view:

```text
map(identity_prefix, source, drop(n, source))
```

Independent source views may recompute pure callback values. This is approved
under the memory-minimization decision. Ring-buffer or cache-based
implementations are not approved for this upsert.

The exact contract must also specify:

- `DropProducer` owns source/count copies and performs no construction-time
  traversal.
- `MapProducer` owns copies of the prefix callback and both source views.
- `count(DropLastProducer)` does not require an eagerly materialized suffix.
- Independent traversals may invoke pure source/callback work repeatedly.
- The result does not cache callback values or source elements.
- Negative/zero count retains the complete observation window.
- Count at least the observation window yields no elements.
- Actual source exhaustion ends before the configured window or count bound.

Specify first:

- The producer type and ownership model.
- Exact `count()`.
- Construction-time traversal and callback behavior.
- Independent versus shared traversal.
- Finite and unbounded observation behavior.
- Nested producer behavior.
- Map and Set logical traversal.

Keep `take_last` eager in this step.

## Step 11: Test and implement `DropLastProducer`

Only after Step 10 approval:

- Add focused ordinary and compile-failure tests.
- Add no-heap probes.
- Add nested-source tests.
- Add callback, exhaustion, and count tests.
- Implement the selected producer model.
- Reconcile Doxygen, umbrella, and amalgamation.
- Run focused and full convergence gates.

Minimum validation commands:

```sh
make cljonic
make drop-last-compile-fail
make no-heap
make coverage-cli
make traceability-spec-to-code
make upsert-gate-fast
make docs-examples
```

## Step 12: Promote `butlast`

After `drop_last` is complete:

- Keep `butlast(source)` as its own API and binding requirement; replace its existing eager Vector result.
- Return a finite owning `DropLastProducer` that removes exactly one final element from the original bounded observation window.
- Reuse the approved source-admission, callback-state, traversal, count, and no-cache behavior of `DropLastProducer` while retaining the separately named `butlast` operation and targeted diagnostics.
- Update requirements, vocabulary, architecture, Allium, tests, implementation, no-heap probes, traceability, modular/single-header exposure, and Doxygen documentation.
- Stop after the focused/full convergence validation; do not change member APIs.

Step 12 handoff (2026-12-17): The old eager Vector result is retired. `butlast(source)` returns `DropLastProducer<int, Source>` with its own operation contract and targeted diagnostic. Requirements, vocabulary, architecture, dedicated/aggregate Allium specs, implementation, tests, no-heap probe, compile-fail registration, traceability snapshot, amalgamation, and generated docs were updated. `make cljonic-test`, full CTest (526/526), no-heap (both header modes), docs examples (147/147), primitive compile-fail checks, structural gates, lint, coverage (100%), dedicated ButLast trace IDs, and `git diff --check` pass. The recorded full strict-convergence blockers were aggregate Allium warnings, a traceability assertion-scan failure despite no snapshot drift/missing IDs, and an upsert-gate-fast audit self-test using a build-cache path from another host. The Step 12 Allium files individually checked clean and sequence analysis was clean. No commit was made.

Step 12 follow-up verification (2026-12-18): Re-ran `allium check specs`, `allium analyse specs`, `make traceability-spec-to-code`, and `make upsert-gate-fast` in this checkout. Both Allium commands reported no diagnostics or findings across the spec set; strict traceability passed; and the fast gate passed its self-tests, lint, complexity, traceability, and no-heap checks. The previously recorded six `unknownField` warnings, traced-block assertion-scan failure, and audit self-test build-cache path issue do not reproduce; all three reported blockers are cleared here. No spec or test changes were needed.

## Step 13: Complete `split_at`

The binding contract for `split_at(n, source)` is complete.

The contract defines:

- The result is one pair of two independently owned finite producer views.
- The first view is exactly `take(n, source)` and the second view is exactly
  `drop(n, source)`.
- Both views own independent source copies and use the same original bounded
  observation window.
- Construction performs no source traversal or callback invocation.
- Independent traversals and repeated pure callback calls are permitted.
- No ring buffer or cross-view cache is approved.
- Exact counts for both views use fresh bounded traversal.
- Negative counts normalize to zero.
- Counts beyond the source window produce a complete prefix and empty suffix.
- Short sources produce a complete prefix and empty suffix.
- Finite sources use their actual bounded traversal; unbounded sources use the
  configured observation bound.

The contract, specifications, implementation, tests, no-heap probe,
documentation example, generated header, traceability snapshot, and validation
evidence are complete.

## Step 13A: Contract `first` and `second` support for `std::pair` and `std::tuple`

The next step is to extend the free-function `first` and `second` APIs to
selected standard tuple result types without introducing repository-specific
pair or tuple implementations.

The binding contract must define:

- `std::pair<T1, T2>` overloads for `first` and `second`.
- `std::tuple<Ts...>` overloads for `first`, selecting index zero, and
  `second`, selecting index one.
- Compile-time rejection of `first` on an empty tuple and `second` on tuples
  with fewer than two elements.
- Exact-type projection: return the stored element type without boxing,
  conversion, or heap-backed adaptation.
- Return by value as a C++ value-semantic result; do not return a value
  qualified as `const` and do not expose a tuple-storage reference as part of
  the public function contract.
- `constexpr` and `noexcept` overload declarations where the selected element
  construction, copy, or move operations support them.
- Explicit admission requirements for tuple/pair member types:
  non-throwing construction, copy, move, and destruction, and no heap
  allocation or deallocation by the member value itself or by repository
  traversal.
- Rejection of unsupported tuple/pair member types through targeted
  compile-time diagnostics, rather than silent default values or exceptions.
- Mutable and `const` caller behavior at the use site: callers may bind the
  pair or tuple itself as `const` or mutable, but the overload return contract
  remains independent of that caller choice.
- No widening of the existing unsupported-standard-container policy beyond
  explicit pair/tuple protocol admission.
- Corresponding `has_first` and `has_second` behavior only if separately
  approved: tuple shape should permit compile-time presence, rather than
  runtime sequence traversal.
- `std::get<N>` remains available for selecting any tuple position other than
  the defined first/second projections.

The implementation policy is:

- Use the standard `std::pair` and `std::tuple` facilities directly.
- Do not implement repository-specific pair or tuple containers.
- Enforce no-throw/no-heap guarantees through existing or added concepts and
  compile-fail coverage, not through custom tuple storage.
- Keep pair/tuple support stack-contained and fixed-arity.
- Runtime-sized capture lists, `std::array`/`std::span` values, and heap-backed
  standard containers remain outside this contract unless separately
  specified.

The step is contract-only until:

- Requirements, vocabulary, architecture, and Allium specifications define the
  admitted pair/tuple domains and diagnostics.
- Focused tests cover pair projection, tuple projection, heterogeneous and
  `const` tuple/pair inputs, empty tuple rejection, and insufficient tuple
  arity rejection.
- No-heap and exception-free probes cover pair/tuple construction and
  projection.
- Modular/single-header implementation and documentation propagation are
  complete.
- Traceability and validation gates pass.

Step 13A status (2026-12-19): complete. The binding pair/tuple projection
contract is implemented across requirements, vocabulary, architecture, Allium,
modular/single-header headers, focused tests, compile-failure coverage,
no-heap probes, and the generated header. Pair/tuple presence for `has_first`
and `has_second` was handled separately and completed in Step 13B.

## Step 13B: Contract and upsert `has_first` and `has_second`

Extend pair/tuple presence behavior only after a separate binding contract
approval. The contract must define:

- `has_first(std::pair<T1, T2>)` returns true when the pair first member is
  admitted and observable by `first`.
- `has_first(std::tuple<Ts...>)` returns true only for tuples with at least
  one admitted element and false or a compile-time rejection for an empty tuple.
- `has_second(std::pair<T1, T2>)` returns true when the pair second member is
  admitted and observable by `second`.
- `has_second(std::tuple<Ts...>)` returns true only for tuples with at least
  two admitted elements and false or a compile-time rejection for insufficient
  tuple arity.
- Pair/tuple shape presence is compile-time fixed-arity presence, not runtime
  sequence traversal or callback observation.
- Pair/tuple member admission uses the same nothrow, no-heap, exact-type,
  unsupported-member, and targeted-diagnostic policies as Step 13A.
- Mutable and `const` pair/tuple inputs return the same presence result.
- `std::array`, `std::span`, heap-backed standard containers, and runtime-sized
  capture structures remain outside the contract unless separately approved.
- Existing `has_first` behavior for collections, producers, and `MapEntry`
  values remains unchanged.
- `has_second` is a new public presence API unless the binding contract rejects
  that API name or chooses an exact forwarding/derivation policy.

The implementation policy is:

- Add pair/tuple overloads only through existing concept and diagnostic
  services.
- Use compile-time arity checks and exact member admission rather than default
  sentinel values or runtime tuple traversal.
- Preserve `constexpr`, `noexcept`, non-allocating, non-mutating, and no-RTTI
  behavior where pair/tuple member operations support it.
- Do not implement repository-specific pair/tuple containers.

This step is contract-only until:

- Requirements, vocabulary, architecture, and Allium specifications define
  pair/tuple presence, arity behavior, member admission, and diagnostics.
- Focused tests cover pair presence, tuple presence, heterogeneous and `const`
  pair/tuple inputs, empty tuple behavior, insufficient tuple arity, and
  unsupported member types.
- Compile-failure coverage proves every rejection case.
- No-heap and exception-free probes cover pair/tuple presence.
- Modular/single-header implementation and documentation propagation are
  complete.
- Traceability and validation gates pass.

Step 13B status (2026-12-19): complete. The contract and implementation are
converged across requirements, vocabulary, architecture, Allium, tests,
compile-failure diagnostics, no-heap probes, public header, documentation,
and strict traceability. `has_first` admits fixed-arity `std::pair` and
`std::tuple` presence; `has_second` is a new public API with collection,
producer, MapEntry, pair, and tuple domains. The `has_second` Doxygen example
now includes runtime collection, singleton, pair, and MapEntry demonstrations
with input-preservation checks. The public header is regenerated and all 150
documentation examples compile and execute successfully.

## Step 14: Evaluate `partition`

Create a separate binding contract for `partition(n, source)`,
`partition(n, step, source)`, and `partition(n, step, pad, source)`.

The binding requirements contract is recorded under `REQ-FN-076`.

The implementation and closeout work are complete.

Step 14 status (2026-12-21): requirements, vocabulary, architecture, specification, focused tests, and implementation are complete. The contract
defines `PartitionProducer` logical elements as bounded owning
`Vector<SourceElement, ChunkCapacity>` chunks, no-pad short-chunk omission,
padded final-chunk filling, optional overlap or gaps through `step`, lazy
chunk construction, exact independent count, and targeted rejection
behavior. The dedicated Allium contract is in `specs/sequences/partition.allium`;
the stale eager nested-result placeholder was removed from
`specs/sequences/collection-shaping.allium`. Added the focused ordinary and
compile-failure tests and the modular/single-header implementation. Remaining
closeout work passed: no-heap, documentation, strict traceability snapshot,
and generated-header convergence.

## Step 15: Evaluate `partition_all`

Promote only after `partition` is complete.

Specify:

- Whether the final short chunk is included.
- Whether empty input produces no chunks.
- Chunk type and capacity.
- Lazy construction.
- Exact count.
- Callback and nesting behavior.

Step 15 status (2026-12-24): contract and implementation complete under `REQ-FN-077`.
The two overloads are `partition_all(n, source)` and `partition_all(n, step, source)`.
The result is a finite owning `PartitionAllProducer` of bounded owning chunks.
The final nonempty short chunk is included. Positive step values leave gaps or permit overlap.
Construction is lazy and owning; counts and chunks use independent source traversal.

## Step 16: Evaluate `partition_by`

Create a separate binding contract.

The binding contract is complete under `REQ-FN-078`:

- `partition_by(callback, source)` accepts exactly two arguments.
- The callback is pure, non-allocating, non-throwing, and returns one stable
  non-throwing callback key type for source elements.
- The source is admitted through the capability-compatible CljonicSource domain.
- The result is a finite owning `PartitionByProducer` of bounded owning
  `Vector<SourceElement, SourceObservationCapacity>` chunks.
- Construction copies callback and source and performs no traversal or callback
  invocation.
- Consecutive source observations remain in one chunk while their callback
  keys compare equal; a key change starts a new chunk.
- Each chunk and exact count recompute boundaries through independent bounded
  traversals. No partition matrix, key table, source window, result cache, or
  ring buffer is retained.
- Pure callback replay is permitted across independent traversals.
- Map and Set traversal order is semantically unordered; Queue is FIFO, Vector
  preserves observation order, and String yields characters.
- Unsupported sources, callback/key/element domains, throwing callbacks,
  floating or callable callback keys, wrong arity, and opaque/unevaluable
  keys reject with a targeted compile-time diagnostic.
- The contract is binding; implementation, tests, no-heap evidence,
  publication, and generated-header convergence require separate approval.

Do not implement this by composing eager `take` and `drop` operations.

## Step 17: Evaluate `split_with`

Define a producer pair or another approved result shape.

The binding contract is complete under `REQ-FN-079`:

- `split_with(predicate, source)` accepts exactly two arguments.
- The result is one `std::pair` of independently owned finite lazy producer views.
- The first view is exactly `take_while(predicate, source)`.
- The second view is exactly `drop_while(predicate, source)`.
- Both views independently copy predicate/source state and share the same original bounded source window.
- Construction performs no source traversal or predicate invocation.
- The first false element is excluded by the prefix and retained by the suffix.
- Independent exact counts use fresh bounded traversals and no caches or ring buffers.

`split_with` should not be assumed to decompose mechanically into `take` and
`drop`, because predicate boundaries are semantic rather than count-based.

Step 17 implementation and verification are complete:

- Added `src/cljonic-split-with.hpp` using independent `take_while` and `drop_while` producer views.
- Added ordinary modular/single-header tests and a dedicated no-heap probe.
- Added compile-failure coverage, Doxygen evidence, public-header amalgamation, and diagnostic registry classification.
- Validation passes: focused SplitWith tests in both builds, SplitWith compile-failure gate, no-heap,
  154 Doxygen examples, strict traceability, and `make upsert-gate-fast`.

## Step 18: Re-evaluate existing lazy producers

Check transitive compatibility for:

- `map`.
- `filter`.
- `take_nth`.
- `take_while`.
- `drop_while`.
- `interleave`.
- `interpose`.
- `flatten`.
- `distinct`.
- `dedupe`.
- `cycle`.
- `iterate`.
- `repeat`.
- `repeatedly`.

Verify that each:

- Admits TakeProducer and DropProducer as sources.
- Preserves nested producer behavior.
- Applies exact count rules.
- Preserves callback timing.
- Retains no-heap behavior.
- Produces no unintended eager materialization.

## Step 19: Keep aggregate APIs eager unless separately upserted

Do not change these APIs merely because lazy take/drop exist:

- `reduce`.
- `frequencies`.
- `group_by`.
- `sort`.
- `sort_by`.
- `take_last`.
- `last`.
- `count`.

Each requires its own contract, evidence, and approval before any producer
result migration.

## Step 20: Final convergence

After all approved steps are complete:

- Run the repository validation in this order:

```sh
make requirements-structure
make vocabulary-structure
make traceability-spec-to-code
make upsert-gate-fast
make no-heap
make coverage-cli
make docs-examples
make test
git diff --check
```

- Confirm `cljonic.hpp` changed only through the repository generation process.
- Review every modified file for unrelated changes.
- Record all PASS/FAIL results in the handoff.
- Do not claim task completion while any gate remains red.

Do not commit or push product changes unless the human explicitly requests and
approves the repository git workflow.

## Step 21: Converge deferred free-function requirements

This step follows the technical upserts and does not assume that every named
future API is implementation-ready.

Audit deferred and thinly elaborated free-function APIs named by the
requirements, especially the collection-shaping and traversal inventory.

For each deferred API:

1. Determine whether it is binding, candidate, deferred, or excluded.
2. Find every requirement, vocabulary entry, architecture mention, Allium
   sketch, test name, header, and implementation reference that names it.
3. Remove or reconcile contradictions instead of silently promoting it.
4. Either:
   - Leave it deferred with explicit evidence and lifecycle status.
   - Elaborate a binding result and behavioral contract.
   - Mark it excluded with rationale.
5. For each elaborate binding contract, specify whether it returns:
   - A lazy owning producer.
   - A bounded owning `Vector`.
   - Another owning collection or named aggregate.
   - A scalar or presence-carrying result.

The result-type contract must cover:

- Exact result type and ownership.
- Lazy or eager construction and traversal.
- Source and callback admission.
- Exact or bounded `count()` behavior.
- Empty, singleton, and short-source behavior.
- Finite and unbounded source behavior.
- Map, Set, Queue, String, and MapEntry traversal semantics.
- Callback timing and callback-state semantics.
- No-heap and no-Rtti requirements.
- Compile-time rejection diagnostics.
- Nested composition and transitive source admission.

The final requirement update must include these deferred APIs only where a
binding contract is actually intended. Do not convert inventory names into
implementation-ready APIs through vocabulary or architecture prose alone.

Collaborate with the human for decisions such as:

- Producer versus owning collection return type.
- Clojure-compatible versus Cljonic-specific semantics.
- Chunk, pair, or aggregate result shapes.
- Exact versus bounded count semantics.
- Lazy construction versus eager materialization.
- Whether an API is still valuable enough to promote.

Stop and ask instead of deciding an ambiguous API contract.

Deliverables:

- A reconciled deferred/free-function inventory.
- Binding requirement blocks for approved APIs.
- Explicit deferred or excluded status for unapproved APIs.
- Vocabulary and architecture statements consistent with requirement lifecycle.
- Allium obligations or a direct "not implementation-ready" marker.
- A roadmap that tells a future session exactly whether to implement, defer,
  or seek collaboration.

Minimum validation:

```sh
make requirements-structure
make vocabulary-structure
make traceability-spec-to-code
make upsert-gate-fast
```

## Step 22: Audit collection and producer member APIs

This is a reminder and discovery step, not a standing authorization to remove
methods or change public APIs.

Audit the member methods of collection and producer classes for candidacy for
replacement or complement by a free-function API layer.

For each candidate method:

1. Record the owner type, method signature, callers, and observable behavior.
2. Find or design the equivalent free function.
3. Compare result type, ownership, laziness, callback timing, diagnostics,
   complexity, no-heap behavior, and static/constexpr guarantees.
4. Determine whether replacing the member would duplicate an existing free
   function or preserve a materially better intrinsic operation.
5. Classify the method as:
   - Preserve: intrinsic, faster, or type-safe behavior cannot be replaced
     without losing an invariant.
   - Complement: retain the member while adding or completing the free
     function.
   - Candidate for migration: behavior is fully representable by an approved
     free function.
   - Blocked: requirements or contract evidence is insufficient.
   - Exclude: replacement would violate no-heap, no-Rtti, bounded-memory,
     callback, or type-safety rules.

Special attention should be given to:

- Tail, rest, next, has-next, has-rest, and nth-tail operations.
- Collection-specific wrappers that duplicate generic sequence operations.
- Methods that eagerly materialize data when a lazy producer is available.
- Producer methods that are merely specialized forms of free-function
  composition.
- Query, presence, first/last, count, empty, sequence, and materialization
  operations.
- Mutation and construction methods that are naturally intrinsic to storage.
- Direct indexing, iterators, begin/end access, and range primitives.

Do not remove a method merely because Clojure implements an operation as a
free function. The replacement must preserve or improve Cljonic behavior,
memory use, result type, callback timing, diagnostic quality, and no-heap
constraints.

For each approved migration, create a separate implementation step with:

- Requirements → vocabulary → architecture → Allium specifications → tests →
  implementation.
- A separate compatibility and API-surface decision.
- Explicit deprecation or removal scope.
- Ordinary and single-header tests.
- Compile-failure coverage.
- No-heap and callback-state verification.
- Traceability obligations and a Doxygen/umbrella/amalgamation review.

Stop condition:

- Leave member APIs unchanged during this audit.
- Do not infer removal approval, infer a free-function contract, or implement
  a replacement without a separate binding step.

Deliverable:

- A prioritized member-method inventory with evidence and one classification
  per method.
- A list of approved future migration steps and deferred or excluded methods.
- A recommendation for the next contract-only audit, not an immediate API
  removal.

## Session handoff template

At the end of each work session, update this section:

```text
Current step:
Step status:
Prerequisites confirmed:
Files changed:
Contract decisions made:
Artifacts complete:
Unresolved questions:
Approval required before implementation:
Next step:
Validation commands run:
Validation results:
Working-tree status:
```

## Step 1 session handoff

```text
Current step:
Step 1
Step status:
Contract drafted; implementation blocked by human approval
Prerequisites confirmed:
The existing eager Take contract and implementation, Step 1 scope, and repository
requirements/vocabulary/architecture/Allium conventions were read.
Files changed:
requirements/requirements-module-5.md
vocabulary.md
architecture.md
specs/sequences/take.allium
Contract decisions made:
Take returns a finite owning TakeProducer.
Construction copies count and source without traversal or callback invocation.
Exact count is the normalized request bounded by actual traversal length and
CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE; independent traversals are fresh
and may repeat callbacks.
Repeatedly invokes once per returned element; Iterate advances between returned
elements. Pure callbacks are assumed. Result caching and ring buffers are excluded.
Artifacts complete:
REQ-FN-037, Take vocabulary, architecture lambda, and Take Allium entity/invariants
are drafted.
Unresolved questions:
None for the Step 1 contract as written.
Approval required before implementation:
Human approval of the TakeProducer contract and downstream traceability snapshot.
Next step:
On approval, Step 2 adds tests before TakeProducer implementation.
Validation commands run:
git diff --check
make requirements-structure
allium check specs
allium analyse specs
make traceability-spec-to-code-update-snapshot
Validation results:
requirements-structure: PASS (426/426 unique clauses)
vocabulary-structure: PASS after adding the canonical TakeProducer term
allium check specs: PASS
allium analyse specs: PASS
traceability snapshot: updated
Working-tree status:
Contract artifacts remain uncommitted.
```

## Step 2 session handoff

```text
Current step:
Step 2
Step status:
Test-only work started after human approval of the Step 1 TakeProducer contract.
Prerequisites confirmed:
Step 1 contract, existing Take tests, no-heap probe, compile-failure patterns,
and the plan stop gate were read.
Files changed:
tests/cljonic-take-spec-tests.cpp
tests/no_heap/cljonic-take-probes.cpp
scripts/check-take-compile-failures.py
Makefile
Contract decisions made:
No implementation or approved contract meaning changed in Step 2.
Test additions require Take to return a finite owning producer and cover exact
count, callback timing/state, nested/lazy sources, and compile-time rejection.
Artifacts complete:
In progress: ordinary modular/single-header tests, dedicated compile-failure
target, TRACE_ID coverage, and no-heap coverage.
Unresolved questions:
None unless the test changes require implementation details beyond the approved
TakeProducer contract.
Approval required before implementation:
No implementation approval for Step 3. Step 2 remains test-only.
Next step:
Run focused validation; stop if contract ambiguity or test drift appears.
Validation commands run:
make cljonic
make take-compile-fail
make compile-fail-registry
make traceability-spec-to-code
make no-heap
make upsert-gate-fast
cmake --build build --target cljonic_tests cljonic_single_header_tests
Validation results:
make cljonic: PASS
make take-compile-fail: PASS
make compile-fail-registry: PASS
make traceability-spec-to-code: PASS
No-heap source/build/symbol gates: PASS
No-heap runtime: FAIL as expected until TakeProducer implementation replaces eager Vector behavior
Rebuilt modular Take tests: FAIL on four producer-type static assertions
Rebuilt single-header Take tests: not run after modular build failure
make upsert-gate-fast: FAIL at no-heap-runtime
Working-tree status:
Test and test-infrastructure changes remain uncommitted.
```

## Step 3 session handoff

```text
Current step:
Step 3
Step status:
Implementation complete; product changes remain uncommitted.
Prerequisites confirmed:
The approved Step 1 TakeProducer contract and completed Step 2 tests were read.
Files changed:
src/cljonic-concepts.hpp
src/cljonic-take.hpp
cljonic.hpp
tests/cljonic-take-spec-tests.cpp
tests/no_heap/cljonic-take-probes.cpp
Makefile
scripts/check-take-compile-failures.py
Contract decisions made:
Take returns a finite owning TakeProducer.
Construction copies the normalized count and source without traversal or callbacks.
Count performs independent exact bounded traversal without caching.
Iteration checks source exhaustion and stops at the requested prefix.
Implementation details remain no-heap, no-exception, no-RTTI, and constexpr.
Artifacts complete:
TakeProducer type, producer trait/kind integration, no-heap iterator behavior,
Doxygen contract, amalgamated header, tests, compile-failure gate, and handoff.
Unresolved questions:
None for the approved TakeProducer contract.
Approval required before implementation:
No further implementation approval remains for Step 3.
Next step:
Human reviews the implementation, then separately choose Step 4 or another plan step.
Validation commands run:
make cljonic
make upsert-gate-fast
make no-heap
make take-compile-fail
make traceability-spec-to-code
ctest --test-dir build --output-on-failure -j <CPU count>
Validation results:
make cljonic: PASS
make upsert-gate-fast: PASS
make no-heap: PASS
make take-compile-fail: PASS
make traceability-spec-to-code: PASS
Focused modular Take tests: PASS 88 assertions
Focused single-header Take tests: PASS 88 assertions
Full CTest suite: PASS 516/516
Working-tree status:
Implementation, tests, generated header, and session handoff remain uncommitted.
```

## Step 8 plan upsert handoff

```text
Current step:
Step 8
Step status:
The lazy tail-family migration is specified as a staged contract/test/implementation
sequence. No implementation, tests, or generated headers were changed.
Prerequisites confirmed:
Steps 1-7, the DropProducer contract, the existing next/rest/has-next/has-rest
contracts, and this session's lazy-tail decisions were read.
Files changed:
z-lazy-take-drop-plan.md
Contract decisions made:
next(source) is the generic tail API implemented as drop(1, source).
rest(source) forwards exactly to next(source).
has_rest(source) forwards exactly to has_next(source).
Collections are source domains only and do not retain eager same-kind next results.
All supported tail results are lazy owning DropProducer values.
Specialized next tails require separate demonstrated memory or contract benefit.
Construction remains traversal-free and callback-free.
Callback work is deferred to traversal and may repeat for independent pure traversals.
Result, source, and callback caching and ring buffers remain prohibited.
Artifacts complete:
The plan now has separate Step 8A contract, Step 8B test, and Step 8C
implementation and validation gates.
Unresolved questions:
None for the plan upsert. Human approval remains required before contract
artifacts, tests, or implementation are changed.
Approval required:
Step 8A contract approval, then Step 8B test approval, then Step 8C implementation.
Next step:
Start Step 8A only after human authorizes contract work.
Validation commands run:
git diff --check
Validation results:
Plan diff passes git diff --check.
Working-tree status:
Only z-lazy-take-drop-plan.md was changed.
```

## Step 8A contract handoff

```text
Current step:
Step 8A
Step status:
Lazy tail contract drafted; test work and implementation are blocked by human approval.
Prerequisites confirmed:
Steps 1-7, the DropProducer contract, existing next/rest/has-next/has-rest requirements,
vocabulary, architecture, Allium specifications, and traceability conventions were read.
Files changed:
requirements/requirements-module-3.md
vocabulary.md
architecture.md
specs/primitives/next.allium
specs/primitives/rest.allium
specs/primitives/has-next.allium
specs/primitives/has-rest.allium
spec-to-code-traceability/spec-to-code-obligation-ids.snapshot.txt
z-lazy-take-drop-plan.md
Contract decisions made:
next(collection) and next(producer) use drop(1, source).
All collection and producer tail results are lazy owning DropProducer values.
rest forwards exactly to next.
has_next derives collection and producer presence from the lazy tail contract.
has_rest forwards exactly to has_next.
Collection member APIs remain unchanged in this step.
Specialized producer next-tail mechanisms are not the target contract.
Artifacts complete:
Requirements, vocabulary, architecture, primitive Allium, and obligation snapshot are updated.
Unresolved questions:
None in the contract draft.
Approval required before test work:
Human approval of the Step 8A lazy-tail contract.
Next step:
On approval, execute Step 8B test-only work.
Validation commands run:
make requirements-structure
make vocabulary-structure
allium check specs
allium analyse specs
make traceability-spec-to-code-update-snapshot
git diff --check
Validation results:
Requirements structure PASS 426/426.
Vocabulary structure PASS 262 terms.
Allium check and analyse PASS.
Traceability snapshot refresh PASS.
git diff --check PASS.
Working-tree status:
Contract-only files remain uncommitted.
```

## Step 8B test handoff

```text
Current step:
Step 8B
Step status:
Test-only lazy-tail contract assertions and compile-failure infrastructure added; tests are red against eager tail behavior.
Prerequisites confirmed:
Approved Step 8A contract and existing next/rest/has-next/has-rest test suites were read.
Files changed:
tests/cljonic-next-spec-tests.cpp
tests/cljonic-rest-spec-tests.cpp
tests/cljonic-has-next-spec-tests.cpp
tests/cljonic-has-rest-spec-tests.cpp
scripts/check-next-compile-failures.py
Makefile
z-lazy-take-drop-plan.md
Contract decisions made:
No implementation or existing tail behavior was changed.
Next and Rest collection/producer results must equal Drop(1, source) result types.
Trace IDs cover the new lazy-tail Allium invariants and forwarding/presence fields.
Unresolved questions:
None for the test-only contract as written.
Approval required before implementation:
Human approval of red lazy-tail tests and explicit Step 8C implementation authorization.
Next step:
Do not implement. After implementation approval, replace eager tail mechanisms with drop(1, source).
Validation commands run:
make cljonic
make next-compile-fail
cmake --build build --target cljonic_tests cljonic_single_header_tests
git diff --check
Validation results:
make cljonic PASS.
next-compile-fail PASS.
Red test build FAILS at collection and range next-tail static assertions:
next(Vector) is Vector, not DropProducer.
next(Range) is Range, not DropProducer.
Rest and has-next test trace additions are present.
Working-tree status:
Contract and test-only files remain uncommitted.
```

## Step 8C implementation handoff

```text
Current step:
Step 8C
Step status:
Lazy next/rest tail implementation complete; focused modular/single-header tail suites pass.
Prerequisites confirmed:
Approved Step 8A contract and red Step 8B tests were read.
Files changed:
src/cljonic-next.hpp
src/cljonic-rest.hpp
src/cljonic-has-next.hpp
src/cljonic-drop.hpp
cljonic.hpp
Tail family tests and no-heap probes under tests/
Makefile and scripts/check-next-compile-failures.py
z-lazy-take-drop-plan.md
mementum/state.md
Contract decisions made:
next(collection) and next(producer) return drop(1, source).
DropProducer participates in nested next/rest tails.
Collection member APIs remain unchanged.
Public Doxygen and generated cljonic.hpp are reconciled.
Unresolved questions:
None for the completed lazy next/rest step.
Approval required before later plan steps:
Human selects the next plan step; implementation and verification are complete for Step 8.
Next step:
Proceed to Step 9 only under a separate explicit contract/approval decision.
Validation commands run:
make cljonic
make next-compile-fail
cmake --build build --target cljonic_tests cljonic_single_header_tests
focused Catch2 next/rest/has-next/has-rest suites in modular and single-header builds
make traceability-spec-to-code
make no-heap
make coverage-cli
make docs-examples
make compile-fail
make upsert-gate-fast
git diff --check
Validation results:
cljonic PASS.
next-compile-fail PASS.
Modular focused tail suite PASS.
Single-header focused tail suite PASS.
Traceability strict gate PASS.
Coverage CLI PASS 100.0%.
No-heap source/build/symbol/runtime PASS.
Docs examples PASS 145/145.
Aggregate compile-fail PASS.
make upsert-gate-fast PASS.
Working-tree status:
Implementation, tests, generated header, and session handoff remain uncommitted.
```

## Step 9 contract handoff

```text
Current step:
Step 9
Step status:
Contract, specifications, implementation, and focused tests complete.
Files changed:
requirements/requirements-module-5.md
vocabulary.md
architecture.md
specs/sequences/collection-shaping.allium
specs/sequences/nthnext-nthrest.allium
src/cljonic-nth-next.hpp
src/cljonic-nth-rest.hpp
src/cljonic-core.hpp
tests/cljonic-nth-next-rest-spec-tests.cpp
tests/cljonic-collection-shaping-spec-tests.cpp
spec-to-code-traceability/
z-lazy-take-drop-plan.md
mementum/state.md
Contract decisions made:
nthnext(source, n) is exactly drop(n, source).
nthrest(source, n) is an exact alias of nthnext(source, n).
Argument order is source, count.
Negative counts and counts beyond the source window inherit drop(n, source) behavior.
Unresolved questions:
None for the Step 9 contract.
Approval state:
Human approved proceeding with both handoffs.
Validation commands run:
make requirements-structure
make vocabulary-structure
allium check specs
allium analyse specs
make traceability-spec-to-code-update-snapshot
make traceability-spec-to-code
git diff --check
Validation results:
Requirements structure PASS 427/427.
Vocabulary structure PASS 264 terms.
Allium check/analysis PASS.
Traceability snapshot refresh and strict gate PASS.
Working-tree status:
Contract and traceability changes remain uncommitted.
```

## Step 13 completion handoff

```text
Current step:
Step 13
Step status:
Contract, specifications, implementation, focused/full tests, no-heap, docs,
traceability, and upsert-gate-fast verification complete.
Files changed:
requirements/requirements-module-5.md
requirements/requirements-index.md
vocabulary.md
architecture.md
specs/sequences/collection-shaping.allium
specs/sequences/split-at.allium
src/cljonic-split-at.hpp
src/cljonic-core.hpp
tests/cljonic-split-at-spec-tests.cpp
tests/cljonic-collection-shaping-spec-tests.cpp
scripts/check-split-at-compile-failures.py
scripts/check-free-function-diagnostics.py
tests/no_heap/cljonic-split-at-probes.cpp
tests/no_heap/probes.hpp
tests/no_heap/harness_main.cpp
Makefile
cljonic.hpp
spec-to-code-traceability/spec-to-code-obligation-ids.snapshot.txt
z-lazy-take-drop-plan.md
Contract decisions made:
split_at(n, source) returns std::pair<TakeProducer, DropProducer>.
The prefix view is exactly take(n, source).
The suffix view is exactly drop(n, source).
Each view owns an independent source copy.
Both views use the same original bounded observation window.
Construction performs no traversal or callback invocation.
No cross-view cache or ring buffer is used.
Negative counts normalize to zero.
Counts beyond the source window produce a complete prefix and empty suffix.
Unresolved questions:
None for the Step 13 contract or implementation.
Approval state:
The contract and implementation are complete; no separate implementation approval
remains for this step.
Validation commands run:
make requirements-structure
make vocabulary-structure
allium check specs
allium analyse specs
make split-at-compile-fail
cmake --build build --target cljonic_tests cljonic_single_header_tests
ctest --test-dir build -R SplitAt
make no-heap
make docs-examples
make cljonic
make traceability-spec-to-code-update-snapshot
make traceability-spec-to-code
make upsert-gate-fast
git diff --check
Validation results:
Requirements structure PASS 428/428.
Vocabulary structure PASS 267 terms.
Allium check/analyse PASS.
Focused modular/single-header SplitAt tests PASS 6/6.
Full test suite PASS 532/532.
Compile-failure gate PASS.
No-heap validation PASS.
Documentation examples PASS 148/148.
Traceability PASS 24/24 obligations.
Upsert fast gate PASS.
Diff formatting PASS.
Working-tree status:
Step 13 changes remain uncommitted.
```

## Step 8 consistency review

The plan is internally consistent with the following boundaries:

- Step 7 admits `DropProducer` through shared source domains; it does not
  assign the `next` result contract.
- Step 8A alone may change requirements, vocabulary, architecture, Allium,
  and traceability.
- Step 8B is test-only after contract approval.
- Step 8C is implementation-only after test approval.
- Collection member API removal is deliberately outside Step 8C and requires
  its own contract and approval. Step 8 may change collection free-function
  behavior without changing collection methods.
- The Step 9 `nthrest` and `nthnext` contract is complete. Both are lazy
  `DropProducer` aliases of `drop(n, source)`; implementation and tests remain separate.
- Specialized `next` tail mechanisms are excluded as defaults, not because
  they are already known to be incorrect, but because the plan requires
  separate demonstrated memory or contract benefit before retention.
- Step 22 is the deferred API-surface audit. It is discovery-only until each
  approved member migration receives its own contract and implementation gates.

## Latest repository upsert

The plan was reconciled against the repository state on 2026-12-26.

- Take, Drop, DropLast, and ButLast implementation and verification are complete.
- Lazy `next`, `rest`, `has_next`, `has_rest`, `nthnext`, and `nthrest`
  behavior is complete in the recorded repository state.
- SplitAt implementation and convergence are complete.
- Pair/tuple projections and HasFirst/HasSecond pair/tuple presence are complete.
- Step 14 Partition implementation is complete under `REQ-FN-076`.
- Step 14 closeout is complete: no-heap, documentation, strict traceability,
  focused modular/single-header tests, and generated-header convergence pass.
- Step 15 PartitionAll implementation and closeout are complete under
  REQ-FN-077. It has dedicated ordinary, compile-failure, no-heap, Doxygen,
  modular/single-header, strict traceability, coverage, and generated-header
  evidence. PartitionAll is complete across the repository surfaces.
- Step 16 PartitionBy contract is complete under REQ-FN-078.
- Step 16 PartitionBy implementation and verification are complete. It has a
  dedicated implementation header, ordinary and compile-failure tests, no-heap
  probe, Doxygen example, modular/single-header coverage, generated-header
  convergence, strict traceability, and a passing fast upsert gate.
- The contract term `SourceObservationCapacity` is propagated to vocabulary and architecture.
- Step 17 SplitWith implementation and closeout are complete under REQ-FN-079.
  SplitWith returns one pair of independent finite lazy TakeWhile and DropWhile
  producer views. Its Doxygen example includes both collection and Range producer
  sources and uses only free-function pair projections. Working code and evidence
  converge under the existing public pair/result model.
- Pair projection for std::pair and std::tuple members remains complete. Producer
  members are admitted by the pair projection free functions where the existing
  NothrowProjectionMember or CljonicProducer constraints apply.
- Take-last remains eager until a separate binding migration is approved.

## Step 17 implementation handoff

```text
Current step:
Step 17
Step status:
Contract, implementation, tests, no-heap evidence, Doxygen, compile-failure coverage,
strict traceability, public-header generation, and the fast upsert gate are complete
under REQ-FN-079.
Prerequisites confirmed:
The Clojure split-with result shape and the existing TakeWhile/DropWhile contracts
were reconciled with the cljonic pair-of-producers model.
Files changed:
src/cljonic-split-with.hpp
src/cljonic-core.hpp
src/cljonic-first.hpp
src/cljonic-second.hpp
cljonic.hpp
tests/cljonic-split-with-spec-tests.cpp
tests/no_heap/cljonic-split-with-probes.cpp
tests/no_heap/probes.hpp
tests/no_heap/harness_main.cpp
scripts/check-split-with-compile-failures.py
scripts/check-free-function-diagnostics.py
Makefile
specs/sequences/split-with.allium
spec-to-code-traceability/spec-to-code-obligation-ids.snapshot.txt
z-lazy-take-drop-plan.md
Contract decisions made:
split_with(predicate, source) returns std::pair<TakeWhileProducer, DropWhileProducer>.
Pair projection uses first(pair) and second(pair), never direct .first/.second access.
The prefix excludes the first false element and the suffix retains it.
The Doxygen example demonstrates Vector/Queue and Range source cases.
Unresolved questions:
None in the binding contract or implementation.
Next step:
Proceed to Step 18 only under a separate explicit plan decision.
Validation commands run:
make split-with-compile-fail
make cljonic-test
make no-heap
make docs-examples
make traceability-spec-to-code
make upsert-gate-fast
git diff --check
Validation results:
SplitWith modular/single-header focused tests PASS.
SplitWith compile-failure gate PASS.
No-heap modular/single-header probes PASS.
Docs examples PASS: 154/154.
The SplitWith extracted example links and executes successfully.
Strict traceability PASS.
Fast upsert gate PASS.
git diff --check PASS.
Working-tree status:
SplitWith implementation, tests, documentation, generated header, traceability,
and plan handoff remain uncommitted.
HTML documentation remains deferred unless separately requested.
```

## Step 16 contract handoff

```text
Current step:
Step 16
Step status:
Contract and implementation complete under REQ-FN-078; modular/single-header tests,
no-heap probes, compile-failure coverage, docs, traceability, and generated-header
convergence pass.
Prerequisites confirmed:
The deferred Step 16 scope and Clojure partition-by semantics were read.
Files changed:
requirements/requirements-module-5.md
requirements/requirements-index.md
vocabulary.md
architecture.md
specs/sequences/partition-by.allium
specs/sequences/collection-shaping.allium
tests/cljonic-collection-shaping-spec-tests.cpp
tests/cljonic-partition-by-spec-tests.cpp
tests/no_heap/cljonic-partition-by-probes.cpp
tests/no_heap/probes.hpp
tests/no_heap/harness_main.cpp
scripts/check-partition-by-compile-failures.py
scripts/check-free-function-diagnostics.py
src/cljonic-partition-by.hpp
src/cljonic-concepts.hpp
src/cljonic-core.hpp
Makefile
cljonic.hpp
spec-to-code-traceability/spec-to-code-obligation-ids.snapshot.txt
z-lazy-take-drop-plan.md
Contract decisions made:
partition_by(callback, source) returns a finite owning lazy PartitionByProducer.
Consecutive callback-key runs become independent bounded owning Vector chunks.
Construction performs no traversal or callback invocation.
Map and Set traversal order is semantically unordered.
Callback and source are owned copies.
Unresolved questions:
None in the binding contract.
Approval required before later plan steps:
No separate implementation approval remains for Step 16.
Next step:
Proceed to Step 17 or Step 18 only under a separate explicit plan decision.
Validation commands run:
make requirements-structure
make vocabulary-structure
allium check specs
allium analyse specs
make traceability-spec-to-code-update-snapshot
make traceability-spec-to-code
make cljonic-test
make no-heap
make docs-examples
make partition-by-compile-fail
make upsert-gate-fast
git diff --check
Validation results:
Requirements structure PASS.
Vocabulary structure PASS.
Allium check and analyse PASS.
Traceability snapshot refresh and strict gate PASS.
Full modular/single-header tests PASS.
No-heap modular/single-header probes PASS.
Documentation examples PASS: 153/153.
PartitionBy compile-failure gate PASS.
Fast upsert gate PASS.
git diff --check PASS.
Working-tree status:
PartitionBy contract, implementation, tests, documentation, generated header,
and plan handoff remain uncommitted.
```
