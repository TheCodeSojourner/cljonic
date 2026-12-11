# Try-Free-Function API Surface

## Purpose

This document defines the repository-wide presence-carrying API surface intended
for future Clojure-compatible free functions. It applies to free functions that
may not produce a value, may miss a lookup, or may need to preserve presence
through composed calls.

The result of this document is an approved design plan. It is not itself an
approved implementation, requirement change, specification, test, or
documentation update.

## Canonical Terms

- `TryResult<T>`: a bounded, repository-owned, stack-only aggregate carrying
  both a candidate value and whether a value was actually produced.
- `try_*`: a presence-carrying free-function family corresponding to an
  existing or future convenience free function.
- `present`: a query that reports whether a `TryResult<T>` contains a present
  value.
- `deref`: a convenience extraction operation for `TryResult<T>`.
- `fallback`: a caller-supplied value returned by the explicit fallback form of
  `deref`.
- `preflight predicate`: an existing-feasibility or presence operation such as
  `contains`, `has_*`, or `can_*`.

## `TryResult<T>` Shape

The public shape should be equivalent to:

```cpp
template<class T>
struct TryResult
{
    T value;
    bool present;
};
```

The repository may choose a field name different from `present` only if every
affected requirement, vocabulary term, specification, test, and example is
updated consistently. The public result type must remain aggregate where C++
structured binding is used.

The result type must:

- be stack-only and not require dynamic allocation;
- be `constexpr` and `noexcept` whenever `T` and supported operations permit;
- copy or store `T` only under the repository's existing collection-element
  and ownership rules;
- not use exceptions;
- not use `std::optional` as the repository-owned public result type;
- not use implicit conversion from `TryResult<T>` to `T`;
- not replace existing default/fallback operations or preflight predicates;
- implement `operator bool()` when the C++ target and public API permit it,
  with `operator bool()` equivalent to `present`.

## Generic Free-Function Surface

For a result type `T`, the generic operation family is:

```cpp
TryResult<T> try_operation(Args... args);

bool present(const TryResult<T>& result) noexcept;
T deref(const TryResult<T>& result) noexcept;
T deref(const TryResult<T>& result, T fallback) noexcept;
```

The exact parameters of `try_operation` correspond to the existing convenience
operation or to the approved operation contract. They are not required to begin
with or contain a source. `try_*` applies to lookup, traversal, conversion,
parsing, calculation, construction, and other operation families where absence
is meaningful.

`try_*` must not invent different accepted domains, conversion policies,
parameter lifetimes, or failure semantics. Source-based admission applies only
to operations whose first parameter or operation contract is source-based.

## Presence Contract

For `TryResult<T> result`:

- if `present == true`, `deref(result)` and `deref(result, fallback)` return
  `result.value`;
- if `present == false`, `deref(result)` returns `T{}`;
- if `present == false`, `deref(result, fallback)` returns exactly `fallback`;
- `T{}` is not presence evidence;
- a present value equal to `T{}` remains present;
- `operator bool()` is equivalent to `present`;
- `present(result)` is a convenience predicate for callers that do not use
  structured binding.

The extraction operations are convenience operations. `TryResult<T>` retains
presence for callers that need to preserve or inspect it explicitly.

## C++ Usage Forms

The wrapper form is preferred for normal C++ use:

```cpp
if (const auto result = try_get(source, key)) {
    use(deref(result));
}
```

The explicit structured-binding form is also supported:

```cpp
if (const auto [value, present] = try_get(source, key)) {
    use(value);
}
```

Structured binding is only possible through the two public aggregate fields.
It is not an instruction to use `_` as a C++ discard binding.

Direct fallback extraction is supported:

```cpp
T value = deref(try_get(source, key));
T value = deref(try_get(source, key), fallback);
```

## Example Operation Families

The following are examples, not an automatic implementation mandate:

```cpp
TryResult<T> try_get(Source source, Key key);
TryResult<T> try_first(Source source);
TryResult<T> try_last(Source source);
TryResult<T> try_nth(Source source, Index index);
TryResult<MapEntry<K, V>> try_find(Map<K, V, N> map, K key);
TryResult<T> try_get_in(Root root, Vector<PathElement, N> path);
TryResult<Destination> try_to_destination(Source source);
TryResult<ParsedValue> try_parse(Text text);
TryResult<ResultValue> try_calculate(Input input);
```

An operation receives `try_*` only when absence differs from its ordinary result
and when the operation's existing contract has a meaningful not-found,
empty-access, conversion-failure, or missing-value state.

Do not add `try_*` merely for uniform naming. The following operations should
not be forced into this shape:

- boolean predicates;
- checked arithmetic, which retains its existing result/preflight contract;
- collection-shaping operations that define an empty bounded collection as
  their complete result;
- operations that always produce a valid result;
- operations for which existing preflight predicates already fully represent
  feasibility;
- operations whose failure needs a reason code or richer checked-failure type.

## Relationship to Existing Surfaces

An applicable operation should preserve, not replace, the existing surfaces:

| Surface | Example | Purpose |
|---|---|---|
| Convenience value | `get(source, key, fallback)` | Return a value directly |
| Presence-carrying result | `try_get(source, key)` | Preserve value and presence |
| Result extraction | `deref(result)`, `deref(result, fallback)` | Convenience extraction |
| Presence query | `contains(source, key)`, `present(result)` | Test presence without extracting |
| Feasibility query | `can_*`, `has_*` | Test whether an operation or access is available |

A `try_*` operation is not a replacement for `contains`, `can_*`, or `has_*`.
It is an explicit presence-carrying alternative for cases where callers need the
value and presence together.

### Surface Decision Matrix

Before propagation, classify the concrete operation:

| Existing or required need | Convenience surface | `try_*` surface | Preflight surface |
|---|---|---|---|
| Always valid result | `get` or operation result | Not required | Only if feasibility is independently required |
| Feasibility or admission only | Convenience result or fallback | Not required | Required when the contract promises it |
| Missing value without presence-preserving composition | Convenience `T{}` or explicit fallback | Optional | Required when absence is preflightable |
| Missing value whose presence must propagate | Convenience surface | Required | Required when an exact public preflight is useful |
| Runtime validation or calculation with no public preflight | Convenience or fallback surface | Optional or required by the approved presence contract | Add only when requirements approve it |

Do not infer a row. The requirements decide which surfaces are binding.

### Preflight Relationship

Preflight predicates do not always define operation admission or presence:

- a lookup preflight may determine whether a key or index has a value;
- a conversion or arithmetic preflight may determine whether an operation can
  complete;
- a parsing or calculation operation may have runtime validity with no existing
  preflight;
- admission and presence are separate concerns; an operation may be admitted but
  fail to produce a present value for some runtime arguments.

When an exact public preflight already defines the relevant admission or
presence, `try_*` should share the same underlying predicate or implementation
helper whenever practical. The public preflight remains independently useful
and should not be required before every `try_*` call.

Requirements must make an operation's preflight explicit when a preflight is
needed. Preflightability alone does not require a `try_*` surface.

Add a presence-carrying `try_*` surface only when the requirements explicitly
need a value together with presence. A tri-surface API is appropriate when all
three surfaces are approved and useful:

- the convenience value or fallback surface;
- the presence-carrying `try_*` surface;
- the corresponding public preflight predicate.

Do not add `try_*` merely because an operation has a preflight. For example,
the preflight may answer feasibility, capacity, conversion, or mutation safety
without requiring callers to receive a presence-carrying candidate value.

The three surfaces are a tri-surface API:

```cpp
T get(Source source, Key key, T fallback);
TryResult<T> try_get(Source source, Key key);
bool contains(Source source, Key key);
```

The names and operation parameters vary by free function. The invariant is
that an approved preflight state and its matching convenience and presence-
carrying operations share one admitted domain and one authoritative presence
result.

When no preflight is needed or useful, do not require one merely to preserve a
uniform API shape. A standalone `try_*` surface may coexist with an existing
convenience operation without introducing an artificial preflight.

If no exact preflight exists, do not infer one or invent a separate presence
policy. `try_*` may calculate presence directly. Add or promote a public
preflight only when it represents a useful, reusable, and explicitly approved
caller's need.

The authoritative result of `try_*` must not depend on a boolean preflight
whose result could become stale or whose operation result could be different.
It may share code, but it must not call a preflight and then guess or repeat
the candidate calculation.

## Propagation Instructions for the AI

When the user asks you to upsert this API surface, work in the repository's
durability order:

```text
requirements -> vocabulary -> architecture -> specifications ->
tests -> implementation -> documentation
```

Do not implement a `try_*` operation before its requirements, terminology,
architecture, behavioral specification, and test intent are ready.

### 1. Select a Small Scope

- Start with one concrete free function or one tightly related family.
- Record the existing convenience operation and governing requirement
  designators.
- Determine whether the operation has a real absence/missing-value state.
- Do not assume every operation requires all four surfaces.

### 2. Upsert Requirements

- Add or amend the binding requirements for the concrete operation.
- State accepted domains and rejected domains.
- When an operation's contract requires or permits a preflight, state that
  preflight's accepted domain, presence or feasibility meaning, and
  correspondence to both the convenience operation and `try_*`.
- When a convenience operation is preflightable, first determine whether
  requirements need a presence-carrying `try_*` surface.
- If presence-carrying behavior is approved, require the applicable tri-surface
  propagation: convenience, `try_*`, and preflight.
- If only feasibility or admission is needed, require the convenience and
  preflight surfaces without inventing `try_*`.
- State the exact candidate type and result shape.
- State present and absent behavior.
- State `T{}` behavior for one-argument `deref`.
- State explicit fallback behavior for two-argument `deref`.
- State structured binding, `present`, and `operator bool()` behavior if those
  are in scope.
- State that a present value equal to `T{}` remains present.
- State `constexpr`, `noexcept`, non-allocation, no-mutation, ownership,
  lifetime, conversion, and diagnostic constraints as applicable.
- Update requirements footers and traceability indexes where the repository
  conventions require them.
- Run the requirements structure or owning requirements check.

Do not promote an operation to requirements without a human-approved behavioral
decision.

### 3. Upsert Vocabulary

- Add canonical terms only for concepts reused across layers.
- Canonically name `TryResult`, `try_*`, `present`, `deref`, `fallback`, and
  operation-specific terms only when the project vocabulary convention requires
  it.
- Use the project's canonical vocabulary style and sort names in ASCII order.
- Preserve existing terminology for default, fallback, `Lookup`, `Indexed`,
  `Seqable`, `OwningValue`, `NothrowCollectionElement`, and relevant
  preflight terms.
- Run the vocabulary structure, check, and weed gates that apply.

### 4. Upsert Architecture

- Document the durable mechanism: bounded aggregate result, absence flag,
  convenience extraction, explicit fallback, and optional C++ structured
  binding.
- Document why no heap allocation or exception state is introduced.
- Explain how `TryResult<T>` complements existing default-returning and
  preflight surfaces.
- Locate the mechanism in the appropriate architectural layer.
- Do not restate requirement behavior as if architecture were the spec.
- Surface any higher-layer or lower-layer authority conflict and stop if
  unresolved.
- Run the architecture check and migration or propagation gates that apply.

### 5. Upsert Behavioral Specifications

- Add or amend a dedicated Allium behavioral spec for the concrete operation
  family.
- Distinguish:
  - present value;
  - present default-valued value;
  - absent value;
  - supplied fallback;
  - empty collection or invalid index where applicable;
  - wrong operation arity or unsupported domain.
- Define `TryResult<T>::present`, `operator bool`, `present(result)`, and
  `deref` behavior.
- Define correspondence to the convenience operation.
- Define correspondence to existing preflight behavior.
- State whether an exact preflight already defines operation admission,
  presence, or both.
- If no exact preflight exists, state how `try_*` defines presence directly and
  whether a public preflight is intentionally absent or pending approval.
- Require shared implementation logic where an existing preflight and `try_*`
  are intended to agree; prohibit stale or repeated candidate calculation.
- Add exact Allium obligation identifiers.
- Run Allium check and analysis for the modified specs.

### 6. Upsert Tests

Add focused tests covering at least:

- present value;
- present `T{}` value;
- absent value;
- one-argument `deref`;
- two-argument `deref`;
- `present(result)`;
- `operator bool`;
- structured binding;
- existing convenience-operation correspondence;
- existing preflight-operation correspondence;
- source preservation and non-mutation;
- compile-time rejection of unsupported domains;
- compile-time rejection or targeted diagnostics for wrong arity;
- safe implicit conversions and fallback conversion failures;
- constexpr and noexcept behavior where admitted;
- no allocation/no heap behavior;
- no-throwing storage and comparison constraints where applicable;
- modular and single-header public surfaces;
- Doxygen example extraction and execution.

Add a compile-failure case rather than relying on runtime behavior for a
domain that requirements exclude at compile time.

Update test traceability snapshots and strict traceability only after the
Allium obligations are represented. Run the smallest focused tests first,
then the relevant broader gates.

### 7. Upsert Implementation

- Add `TryResult<T>` or the repository-owned equivalent at the approved public
  location.
- Implement `present`, `deref`, and `operator bool()` once and reuse them.
- Add operation-specific `try_*` functions only under the approved domains.
- When an exact preflight exists, share an internal predicate or implementation
  helper so the preflight and `try_*` cannot disagree.
- If no exact preflight exists, derive presence directly from the authoritative
  operation result. Do not add a public preflight unless the requirements
  approve one.
- Do not call a preflight and then guess or repeat the candidate calculation;
  use one coherent result calculation or shared helper.
- Preserve source values and traversal state.
- Do not materialize, allocate, mutate, or traverse a producer unless the
  existing operation's contract requires it.
- Do not silently infer failure from `T{}`.
- Do not introduce exceptions, RTTI, heap allocation, or hidden state.
- Keep free functions in the existing public-header organization.
- Add umbrella-header or amalgamation entries where required.
- Do not add speculative overloads or a general implicit unwrapping mechanism.

If implementation diverges from the requirement or specification, stop and
report the divergence. Do not patch tests to conceal it.

### 8. Upsert Documentation

- Add concise API documentation for `TryResult<T>`, `try_*`, `present`, and
  `deref`.
- Distinguish:
  - convenience fallback;
  - explicit presence;
  - presence query;
  - feasibility query.
- Add at least one present case and one absent case.
- Add a present `T{}` example to demonstrate that value equality is not absence.
- Add one C++ wrapper-form example and one structured-binding example.
- Add one explicit-fallback example.
- Ensure all documentation examples are runnable under the repository's
  Doxygen example gate.
- Do not describe a present value as absent merely because it equals `T{}`.

## AI Stop and Approval Rules

Before writing, the AI must:

1. identify whether requirements or human decisions already approve the change;
2. report unresolved semantics instead of inventing an absence convention;
3. ask for human approval for a binding requirements change;
4. stop on upstream or authority conflicts;
5. preserve higher-layer authority in the order requirements, vocabulary,
   architecture, specifications, tests, implementation, and documentation;
6. keep commits and git automation human-owned unless the user separately
   requests an approved commit workflow.

The AI may add implementation and tests only after approved requirements,
vocabulary, architecture, and behavioral specifications govern the change.

## Family-Level Verification

For a complete `TryFree` propagation, verify all applicable operation families,
not only `get`.

A ready family check reports:

- requirements: represented or pending stage;
- vocabulary: represented or no_change_needed;
- architecture: represented or no_change_needed;
- specifications: represented or pending stage;
- tests: covered or uncovered;
- implementation: present or pending;
- documentation: present or pending;
- strict traceability: passing or blocked;
- no-heap evidence: passing or blocked;
- Doxygen examples: passing or blocked.

Do not call a family complete until the owning checks pass for every artifact
changed and every applicable downstream surface is represented.

### Final AI Completion Checklist

Before reporting the propagation complete, confirm:

- a human-approved requirement or explicit user instruction authorized the
  binding behavior;
- the operation-specific surface decision matches the surface matrix;
- `TryResult<T>`, `try_*`, `deref`, `present`, and any preflight have consistent
  names and domains;
- present `T{}` is tested as present;
- convenience fallback and explicit fallback behavior are distinct;
- preflight behavior agrees with `try_*` through shared logic or an approved
  direct result calculation;
- no unnecessary preflight or `try_*` was invented;
- requirements, vocabulary, architecture, specs, tests, code, and documentation
  are represented or explicitly pending;
- no implementation, test, or documentation artifact contradicts requirements;
- strict traceability, no-heap, and Doxygen gates pass for changed surfaces;
- no commit was created unless the user separately requested and approved the
  repository's commit workflow.
