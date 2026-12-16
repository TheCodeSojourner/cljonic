# Lazy Take and Drop Producer Upsert Plan

This plan converts `take(count, source)` and `drop(count, source)` from eager
bounded `Vector` results to lazy owning producers, then identifies existing APIs
that can benefit from the new producer primitives.

This is a staged approval and implementation plan. Complete one step at a time.
Do not begin implementation in a later step until the preceding contract,
specification, and approval gates have passed.

## Current baseline

- `take(count, source)` currently returns a bounded owning `Vector`.
- `drop(count, source)` currently returns a bounded owning `Vector`.
- `take_nth`, `filter`, `map`, `take_while`, `drop_while`, and several other APIs
  already return or define lazy producers.
- `take_last` remains eager.
- `drop_last` remains eager.
- Existing requirements `REQ-FN-037` and `REQ-FN-038` must be upserted before
  implementation changes their result types.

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
Step 4:  contract drafted; awaiting human approval
Step 5:  test work complete
Step 6:  implementation complete; focused validation passes
Step 7:  producer-domain propagation complete
Step 7:  blocked by Steps 1-6
Step 8:  deferred decision
Step 9:  deferred contract
Step 10: blocked by Steps 1-7
Step 11: blocked by Step 10
Step 12: blocked by Step 11
Step 13: deferred contract
Step 14: deferred contract
Step 15: blocked by Step 14
Step 16: deferred contract
Step 17: deferred contract
Step 18: blocked by Steps 1-6
Step 19: policy only
Step 20: blocked until approved steps are complete
Step 21: blocked until Step 20 and required human collaboration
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
- `count`, `is_empty`, `seq`, `next`, `rest`, and `has_*`.
- `fits_into` and `into`.
- Compile-failure and no-heap gates.

Run the producer-domain convergence gates after the source admission is complete.

## Step 8: Upsert `rest` and its direct tail family

No implementation change is authorized merely by producer `drop`.
`rest` is already specified as an exact forwarding alias of `next`, and
changing it to use `drop(1, source)` would alter or duplicate an established
tail policy.

Before deciding on an upsert, determine whether it provides measurable
benefit beyond the existing `next` implementation:

- `rest(source)`.
- `has_rest(source)`.
- `next(source)`.
- `has_next(source)`.

The target relationship is:

- `rest(source)` is equivalent to dropping the first element.
- `has_rest(source)` is the exact forwarding presence alias for
  `has_next(source)`.

Use `drop(1, source)` as the behavioral building block only after its contract
is approved and stable.

Stop outcome:

- Default outcome: no result-type or implementation change; this step records
  that producer Take/Drop admission is transitive and `rest` remains forwarding
  `next`.
- Alternative outcome: a separate human-approved contract changes the tail API
  and defines a migration, tests, and diagnostic scope.

Propagate:

- Requirements.
- Vocabulary.
- Architecture.
- Allium specifications.
- Tests.
- Implementation.
- Nested producer and callback behavior.

## Step 9: Define and upsert `nthrest` and `nthnext`

If `nthrest` is promoted:

- Add a separate binding contract.
- Model `nthrest(n, source)` as a producer wrapper around `drop(n, source)`.
- Define invalid counts and sources.
- Specify callback behavior and exact count.

If `nthnext` is promoted:

- Define whether it is a value or a tail result separately.
- Do not assume it has the same contract as `nthrest`.

Do not implement either API merely because its name appears in the future
collection-shaping inventory.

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

- Define `butlast(source)` as the equivalent of `drop_last(1, source)`.
- Reuse count and source admission contracts.
- Add separate Allium obligations and traceability.
- Implement through the approved producer model or retain eager behavior only
  if that is explicitly approved.

## Step 13: Evaluate `split_at`

Create a separate binding contract for `split_at(n, source)`.

The contract must define:

- Whether it returns one pair of two producer views.
- Whether the two views own independent source copies.
- Callback replay and callback-state behavior.
- Independent traversals and repeated pure callback calls are permitted.
- No ring buffer or cross-view cache is approved.
- Exact counts for both views.
- Behavior for negative counts and short sources.
- Finite and unbounded source windows.

Only implement after the contract and type shape are approved.

## Step 14: Evaluate `partition`

Create a separate binding contract for `partition(n, source)`.

Specify:

- Whether output elements are bounded chunks or nested producer values.
- Chunk capacity and element type.
- No-partial-final-chunk behavior.
- Lazy chunk construction.
- Use of repeated `take(n, remaining)` and
  `drop(n, remaining)` operations.
- Exact producer count.
- Callback and nesting behavior.

Do not infer the result shape from Clojure alone.

## Step 15: Evaluate `partition_all`

Promote only after `partition` is complete.

Specify:

- Whether the final short chunk is included.
- Whether empty input produces no chunks.
- Chunk type and capacity.
- Lazy construction.
- Exact count.
- Callback and nesting behavior.

## Step 16: Evaluate `partition_by`

Create a separate binding contract.

Specify:

- Predicate admission and purity expectations.
- Lazy boundary detection.
- Chunk ownership and element type.
- Predicate evaluation timing.
- Count semantics.
- Callback/state replay.
- Map and Set traversal behavior.

Do not implement this by composing eager `take` and `drop` operations.

## Step 17: Evaluate `split_with`

Define a producer pair or another approved result shape.

The likely primitives are:

- `take_while(predicate, source)`.
- `drop_while(predicate, source)`.

`split_with` should not be assumed to decompose mechanically into `take` and
`drop`, because predicate boundaries are semantic rather than count-based.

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
