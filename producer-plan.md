# Cljonic Producer Utilization Plan

## Status

Planning document only. This file does not itself approve implementation,
contract changes, API promotion, API migration, or repository writes.

The plan applies only when it is read explicitly and a future session is asked
to execute a named phase or operation. Each phase remains subordinate to the
repository's requirements-before-implementation order and to human approval
gates.

## Purpose

This plan establishes and verifies one repository-wide rule:

Every `cljonic::core` free function whose source is semantically a sequence
must accept the complete `CljonicSource` domain, and every admitted producer
must remain admitted when a new producer kind is registered.

`CljonicSource` denotes a collection or producer. Collection behavior and
producer behavior may differ in return type, laziness, callback timing, or
bounded observation, but the source-domain gate must not be maintained as an
unbounded producer-kind whitelist.

This plan does not authorize the implementation of every Clojure analog API.
It authorizes an inventory and contract convergence for sequence-consuming
Cljonic APIs. Each operation, migration, or planned API remains separately
approved.

## Scope Boundary

This document defines the method for producer-convergence work. It is not:

- A binding requirements upsert.
- A vocabulary change.
- An architecture change.
- An Allium specification.
- A test contract.
- An implementation authorization.
- A documentation approval.
- A claim that every listed Clojure analog API belongs in Cljonic.

Inventory findings remain evidence until propagated through the repository
order below. Deferred names remain deferred unless a separate binding contract
promotes them.

## Working Rule

For a sequence-consuming free function:

```text
admitted source == CljonicSource
                  plus operation-specific capability requirements
```

Operation-specific concepts may require element equality, ordering, callback
invocation, conversion, counting, storage, or other capabilities. They must
not enumerate every producer kind unless an approved behavioral contract
requires that narrowing.

Registering a new `CljonicProducer` kind must not require edits to unrelated
sequence consumers.

## Session Handoff Rule

A future session should read this file and then execute only the named phase,
operation, or approval slice requested by the human.

Before editing:

1. Read this document's Status and Scope Boundary.
2. Confirm the exact phase or operation in scope.
3. Read the repository state and the existing requirements, vocabulary,
   architecture, Allium, implementation, tests, and documentation surfaces.
4. Use the repository order in this document.
5. Stop at the first contract or approval gate.
6. Record work, unresolved decisions, validation, and next scope in the
   session handoff.

Do not begin the next operation because a previous operation passes. Do not
infer a new contract from an implementation or test. Do not commit or push
unless the human explicitly requests and approves the repository workflow.

## Repository Order

Perform the work operation by operation:

1. Requirements
2. Vocabulary
3. Architecture
4. Allium specifications
5. Ordinary and compile-failure tests
6. Implementation
7. Modular/single-header convergence
8. No-heap and callback verification
9. Doxygen and generated-header propagation
10. Strict traceability and repository gates

Stop at each approval gate unless the human has explicitly approved the next
phase.

## Phase 1: Producer and Source Inventory

Create an inventory with one row for every `cljonic::core` free function that
has a source parameter or consumes sequence values.

For each API, record:

- Name and namespace.
- Requirements, vocabulary, architecture, Allium, tests, and header locations.
- Collection types admitted today.
- Producer kinds admitted today.
- Admission mechanism.
- Whether admission uses `CljonicSource`, `CljonicProducer`, or an explicit
  `producer_kind_of_v` whitelist.
- Required element and callback capabilities.
- Result type and ownership.
- Lazy or eager construction and observation.
- Exact or bounded count behavior.
- Empty, singleton, short-source, nested, and composition behavior.
- Callback timing and replay rules.
- Compile-failure diagnostics.
- Documentation status.
- Lifecycle status: complete, thin, deferred, candidate, excluded, or blocked.

The primary audit is a source-admission audit. Do not silently classify an
explicit producer-kind list as the intended contract merely because the
implementation contains it.

An inventory classification means one of:

- `complete`: implementation and downstream evidence agree.
- `thin`: a requirement or implementation exists but propagation is incomplete.
- `candidate`: producer consumption is plausible but not approved.
- `deferred`: no binding contract authorizes implementation.
- `excluded`: a binding contract or evidence identifies a deliberate exclusion.
- `blocked`: unresolved behavior or another approved phase prevents the audit.

An unimplemented API must not be classified as `excluded` merely because no
implementation exists.

## Phase 2: Inventory Priority

Audit APIs in this order:

1. Source consumers with explicit `producer_kind_of_v` whitelists.
2. Sequence-like APIs restricted to collections.
3. APIs already accepting `CljonicSource` or `CljonicProducer`.
4. Mixed consumers that combine collection and producer overload families.
5. Planned Clojure analog APIs with no implementation or binding contract.

Initial whitelist targets include:

- `peek`
- `conj`

`get` is no longer an audit target: it is explicitly collection-only and rejects
every producer, including `Partition`.

This list is an audit priority, not evidence that each API must admit all
producers. A separate binding contract may intentionally narrow an operation.

## Phase 3: Contract Reconciliation

For every source-consuming API:

1. Define whether the source domain is all `CljonicSource` values or an
   explicitly narrower domain.
2. Define any element capability required after source admission.
3. Define callback admission and purity assumptions.
4. Define result type and ownership.
5. Define lazy/eager construction and traversal behavior.
6. Define exact or bounded count semantics.
7. Define independent observation and callback replay behavior.
8. Define empty, singleton, exhausted, and nested-producer behavior.
9. Define Map, Set, Queue, String, MapEntry, and collection traversal semantics.
10. Define compile-time rejection and targeted diagnostic behavior.
11. Define no-heap, no-Rtti, `constexpr`, and `noexcept` constraints.

Prefer a capability concept over a producer-kind list for normal sequence
consumption.

Use an explicit producer-kind gate only when the contract identifies:

- An actual semantic distinction between producer kinds.
- A required implementation limitation that is binding.
- A type-safety, ordering, callback, ownership, or no-heap constraint.
- A separate operation-specific exclusion.

Record the rationale for every narrowing. Do not use the absence of an existing
test or implementation as the rationale.

## Phase 4: Shared Admission Concepts

Where representative operation families share requirements, extract reusable
concepts instead of duplicating producer lists.

Possible shared concepts include:

- Sequence source admission.
- Sequence value storage.
- Sequence callback admission.
- Exact count traversal.
- Stable equality over source elements.
- Nothrow element construction.
- Lossless result conversion.

Concept names must describe capability, not implementation families. Avoid
concepts that encode the current producer list.

Before extraction:

- Search existing concepts and helper concepts.
- Preserve existing public terminology.
- Remove stale helpers only when all references and requirements are reconciled.
- Verify that concept diagnostics remain targeted and understandable.

## Phase 5: Requirements and Vocabulary

Upsert a binding requirement for the source-domain policy if no existing
requirement already expresses it.

For each operation with a producer admission change:

1. Upsert or add the operation requirement.
2. Add or update the traceability obligation IDs.
3. Add the producer domain to existing obligations.
4. Remove stale collection-only or kind-whitelist claims.
5. Update vocabulary terms only for durable project concepts.
6. Keep inventory names deferred until a binding contract exists.

Do not use the presence of Clojure documentation to promote an operation into
binding status.

## Phase 6: Architecture

Define the producer-source policy in the architecture where it constrains
multiple operations.

Specify:

- The relationship between `CljonicCollection`, `CljonicProducer`, and
  `CljonicSource`.
- Capability-based source admission.
- Closed nominal producer registration.
- Why kind registration must not imply consumer edits.
- Operation-specific narrowing and its authority.
- Producer ownership and bounded observation.
- Independent traversal and callback replay boundaries.
- No-cache, no-ring-buffer, no-heap, and no-Rtti constraints.

Architecture may define the policy. It may not silently add operation behavior
without a requirements and Allium contract.

## Phase 7: Allium Specifications

For every operation whose producer domain changes:

1. Update or add its Allium specification.
2. State collection and producer admission explicitly.
3. State result type and ownership.
4. State laziness or eager materialization.
5. State exact/bounded count behavior.
6. State callback timing and replay.
7. State empty and short-source behavior.
8. State nested producer behavior.
9. State compile-time rejection behavior.
10. Remove stale specifications that describe collection-only or kind-whitelist
    behavior.

Run Allium check and analyse after each coherent operation slice.

## Phase 8: Tests

Add focused ordinary and compile-failure tests.

Ordinary tests must cover:

- Every admitted collection family.
- Every existing producer kind.
- Nested producers.
- Empty and singleton sources.
- Short sources.
- Independent repeated observation.
- Callback timing and replay.
- Operation-specific count and result semantics.
- Map, Set, Queue, String, and MapEntry behavior where relevant.

Compile-failure tests must cover:

- Unsupported source types.
- Unsupported element types.
- Unsupported callback types.
- Unsafe conversions.
- Wrong arity.
- Invalid count, step, or other scalar parameters.
- Narrowing-specific diagnostics.

Use a shared producer matrix or registered-kind test mechanism where practical.
The matrix must test the capability gate, not duplicate every operation
implementation.

Do not add kind whitelists to tests as a substitute for a contract audit.

## Phase 9: Implementation

Implement one approved operation at a time.

For each operation:

1. Replace an explicit whitelist or collection-only overload with the approved
   source concept.
2. Preserve collection behavior.
3. Preserve operation-specific result ownership and laziness.
4. Preserve callback timing and replay rules.
5. Use existing helpers and concepts rather than copy a separate gate.
6. Add no cache or ring buffer unless separately approved.
7. Preserve no-heap and no-Rtti behavior.
8. Update modular headers.
9. Rebuild `cljonic.hpp` through the repository workflow.
10. Run focused modular/single-header tests and compile-failure gates.

Do not combine unrelated API migrations in one implementation slice.

## Phase 10: Documentation

For every converged operation:

1. State collection and producer source admission.
2. State return type and ownership.
3. State lazy/eager observation.
4. State count and bounded-window behavior.
5. State callback timing and replay behavior.
6. Add producer examples where collection examples do not demonstrate the
   behavior.
7. Update Doxygen API descriptions and cheatsheet entries.
8. Remove documentation that describes stale kind whitelists.
9. Regenerate generated headers and documentation through repository tooling.

## Phase 11: Deferred and Planned APIs

The following names are not automatically implementation-ready:

- `sequence`
- `bounded_count`
- `nth`
- `nfirst`
- `nnext`
- `mapcat`
- `map_indexed`
- `keep`
- `keep_indexed`
- `filterv`
- `mapv`
- `remove`
- `replace`
- `reverse`
- `sort`
- `sort_by`
- `shuffle`
- `partition_all`
- `partition_by`
- `partitionv`
- `partitionv_all`
- `split_with`
- `reductions`
- `transduce`
- `not_every`
- `not_any`
- `apply`
- `rand_nth`
- `zipmap`
- `cons`
- `doall`
- `dorun`
- `doseq`
- `for`

For each name:

- Determine binding, candidate, deferred, or excluded status.
- Find every requirement, vocabulary, architecture, Allium, test, and
  implementation reference.
- Reconcile contradictions.
- Obtain a separate contract for behavior and return shape.
- Do not promote inventory names by adding documentation or concepts alone.

## Phase 12: Candidate API Audit

Review existing collection-only APIs that consume a sequence:

- `peek`
- `conj`
- Other sequence-like free functions identified by source-admission inventory.

Determine whether producer consumption is valid.

For example:

- `peek` may not have a natural producer semantics unless the first observable
  element has the required bounded and empty behavior.
- `conj` may require a separate producer result shape rather than mutating or
  materializing a collection.

Stop for human approval for ambiguous result ownership or semantics.

## Phase 13: Convergence Gates

Run relevant gates after each operation slice:

```sh
make requirements-structure
make vocabulary-structure
allium check specs
allium analyse specs
make traceability-spec-to-code-update-snapshot
make traceability-spec-to-code
make no-heap
make docs-examples
git diff --check
```

Run focused ordinary and compile-failure targets before repository-wide gates.
Run full convergence only after the approved operation slices are complete.

The final repository-wide gate should cover:

- Requirements structure.
- Vocabulary structure.
- Allium check and analyse.
- Strict traceability and snapshot sync.
- Modular and single-header tests.
- Compile-failure registry.
- No-heap source/build/symbol/runtime checks.
- Documentation examples.
- Generated-header regeneration.
- Doxygen or docs regeneration when explicitly in scope.
- `git diff --check`.

## Completion Criteria

The producer-source convergence is complete only when:

- No sequence-consuming API silently maintains an avoidable producer-kind
  whitelist.
- Every approved sequence operation admits `CljonicSource` or has an explicit,
  evidenced narrowing contract.
- Every registered producer works under operation capabilities unless the
  operation deliberately excludes that capability.
- Nested producer behavior is tested where the operation admits nesting.
- Requirements, vocabulary, architecture, Allium, tests, implementation,
  diagnostics, and docs agree.
- New producer kinds do not require unrelated source-consumer edits.
- Deferred APIs remain explicitly deferred until separate contracts exist.
- Strict traceability, no-heap, docs, and generated-header gates pass.

## Approval Boundary

The plan is an audit and staged implementation roadmap. It does not itself
approve:

- A producer result shape.
- A Clojure-compatible semantic substitution.
- Collection API removal.
- Producer-kind narrowing.
- A planned Clojure analog API.
- Materialization or caching behavior.
- Callback state beyond existing pure-callback rules.

These decisions require binding requirements and human approval according to
the repository lifecycle.
