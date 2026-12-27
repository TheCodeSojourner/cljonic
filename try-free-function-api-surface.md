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
  and ownership rules, including `OwningValue` and
  `NothrowCollectionElement` where applicable;
- use a move or copy operation only when the operation-specific contract permits
  it; do not silently move a caller-owned source while testing presence;
- require operation-specific storage constraints for `T`, and reject `T` types
  whose construction or copy cannot satisfy those constraints;
- not use exceptions;
- not use `std::optional` as the repository-owned public result type;
- not use implicit conversion from `TryResult<T>` to `T`;
- not replace existing default/fallback operations or preflight predicates;
- implement `operator bool()` when the C++ target and public API permit it,
  with `operator bool()` equivalent to `present`.

`TryResult<T>` is a presence-bearing `DefaultReturningResult` alternative. It
does not replace `CheckedFailureResult`: a checked result that needs a reason
code or richer failure state remains outside this API. It also does not replace
the existing direct fallback or preflight surface for an operation.

The repository's public result-status model must classify operations as
complete, bounded, bounded-prefix, default-returning, checked-failure, or
producer-only according to the existing architecture. A concrete `TryResult<T>`
operation adds presence; it must not silently change the operation's admitted
domain, result type, ownership, or failure semantics.

The public namespace and header location of `TryResult<T>`, `present`, `deref`,
and operation-specific `try_*` functions must be approved with the concrete
propagation. The public umbrella and any amalgamated distribution must expose
the same declarations. Do not introduce a private namespace, header-only alias,
or alternate public name that creates two canonical surfaces.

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

The fallback overload is not a generic C++ cast:

- `fallback` must have exactly the repository-approved target type `T` or satisfy
  `SafeImplicitConversion` to `T`;
- fallback conversion must use the operation's approved conversion policy;
- fallback conversion failure must be a compile-time rejection or the
  operation's documented failure behavior, never an inferred absence;
- a present result must ignore the fallback and return `result.value`;
- an absent result must return exactly the supplied fallback after conversion;
- fallback conversion must not mutate the source or the original fallback
  object;
- fallback and `T{}` must not be used as presence evidence;
- throwing equality, raw floating-point equality, or opaque user-defined
  equality must not be used to infer presence.

`T{}` is only the documented absent-result value for one-argument `deref`.
It is not a value-sensitive presence check. The `present` flag is the
authoritative state for every operation.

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

## Recommended `try_*` Operation Families

The following operation families are recommended for separate binding
requirements. This is an inventory, not implementation approval:

```cpp
TryResult<T> try_get(Source source, Key key);
TryResult<MapEntry<K, V>> try_find(Map<K, V, N> map, K key);
TryResult<T> try_get_in(Root root, Vector<PathElement, N> path);

TryResult<T> try_first(Source source);
TryResult<T> try_last(Source source);
TryResult<T> try_nth(Source source, Index index);
TryResult<T> try_ffirst(Source source);
TryResult<T> try_fnext(Source source);
TryResult<T> try_some(Predicate predicate, Source source);

TryResult<Integer> try_parse_int(Text text);
TryResult<Float> try_parse_float(Text text);
TryResult<Boolean> try_parse_bool(Text text);

TryResult<String> try_re_find(Text text, Regex pattern);
TryResult<String> try_re_matches(Text text, Regex pattern);
TryResult<Vector<String, N>> try_re_groups(Text text, Regex pattern);

TryResult<Index> try_index_of(Text text, Text needle);
TryResult<Index> try_last_index_of(Text text, Text needle);

TryResult<T> try_peek(Source source);
TryResult<Source> try_pop(Source source);
TryResult<T> try_variant_get<I>(Variant<V...> value);
```

The lookup family covers Map keys, Vector and String indexes, Set values,
Variant alternatives, and nested lookup where the existing convenience and
preflight contracts provide meaningful absence. `try_find` is the concrete
Map-entry proof operation and is already specified as `REQ-FN-061`.

The sequence-access family covers direct access operations whose existing
contract may return a default or otherwise determine absence:
`first`, `last`, `nth`, `ffirst`, `fnext`, and `some`. Existing `has_*`
surfaces remain independent preflights.

The parsing family complements `parse_int`, `parse_float`, and `parse_bool`
with their existing `can_parse_*` preflights. Each concrete parsing contract
must preserve the target type and parsing failure policy.

The matching and text families complement regex or text operations whose
missing match or position is a meaningful absence. They must preserve owning
String and bounded-collection result types.

`try_peek` is recommended only if the existing collection contract has a
meaningful empty-input absence. `try_pop` is weaker and remains a candidate
only if it also has a defined empty-input operation contract.
`try_variant_get<I>` complements active-alternative access and must share
`can_get<I>` or the approved runtime alternative-index presence contract.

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

The initial concrete proof operation should be selected before any generic
implementation:

| Candidate | Existing surface | Presence question | Status |
|---|---|---|---|
| `try_find(map, key)` | `find(map, key)` and `contains(map, key)` | Stored entry versus absent key | Recommended proof case |
| `try_get_in(root, path)` | `get_in(root, path, fallback)` | Missing or invalid intermediate/final access | Requires separate nested-presence approval |
| `try_get(source, key)` | `get(source, key, fallback)` | Collection or Variant value present versus missing | Recommended lookup family |
| `try_first(source)` | `first(source)` | First observable value versus empty or absent | Recommended sequence-access family |
| `try_last(source)` | `last(source)` | Last observable value versus empty or absent | Recommended sequence-access family |
| `try_nth(source, index)` | `nth(source, index, fallback)` | Requested value versus invalid index or exhaustion | Implemented and converged for cljonic sources, `std::tuple`, and `std::pair`; no synthetic fallback overload or `has_nth` preflight |
| `try_ffirst(source)` | `ffirst(source)` | Nested first value versus absence at either level | Recommended sequence-access family |
| `try_fnext(source)` | `fnext(source)` and `has_fnext(source)` | Tail and nested first value versus absence | Recommended sequence-access family |
| `try_some(predicate, source)` | `some(predicate, source)` and `has_some(predicate, source)` | First truthy predicate result versus no match | Recommended traversal family |
| `try_parse_int(text)` | `parse_int(text)` and `can_parse_int(text)` | Valid integer versus invalid text | Recommended parsing family |
| `try_parse_float(text)` | `parse_float(text)` and `can_parse_float(text)` | Valid floating-point value versus invalid text | Recommended parsing family |
| `try_parse_bool(text)` | `parse_bool(text)` and `can_parse_bool(text)` | Valid boolean versus invalid text | Recommended parsing family |
| `try_re_find(text, pattern)` | `re_find(text, pattern)` and `has_re_find(text, pattern)` | Match present versus no match | Recommended matching family |
| `try_re_matches(text, pattern)` | `re_matches(text, pattern)` and `has_re_matches(text, pattern)` | Complete match present versus no match | Recommended matching family |
| `try_re_groups(text, pattern)` | `re_groups(text, pattern)` | Capture set present versus no match | Recommended matching family |
| `try_index_of(text, needle)` | `index_of(text, needle)` | First position versus absent position | Recommended text family |
| `try_last_index_of(text, needle)` | `last_index_of(text, needle)` | Last position versus absent position | Recommended text family |
| `try_peek(source)` | `peek(source)` | Front or final value versus empty source | Conditional recommendation |
| `try_pop(source)` | `pop(source)` | Pop result versus an approved empty-input rule | Conditional recommendation |
| `try_variant_get<I>(value)` | `get<I>(value, fallback)` and `can_get<I>(value)` | Active alternative versus inactive alternative | Recommended Variant family |

The proof case must be governed by binding requirements and its existing
convenience and preflight requirements. The generic surface does not grant
`try_*` to any operation automatically.

`try_nth(source, index)` is implemented and converged. It returns the exact
source element type in `TryResult<T>` for a present cljonic source lookup and
`TryResult<Variant<...>>` for a present fixed-arity `std::tuple` or `std::pair`
lookup. Tuple and pair candidates use the normalized, first-occurrence-
deduplicated alternatives already established by `nth`. An absent lookup carries
the corresponding default candidate with `present == false`. `try_nth` has no
third fallback argument and introduces no synthetic `has_nth` preflight.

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

### Composition Rules

Presence must remain explicit when a `try_*` result is consumed by a composed
operation:

- composition must inspect `TryResult<T>::present` or call `present(result)`;
- composition must not infer absence from `T{}`;
- absent values must stop or omit the operation only where the concrete
  approved contract says so;
- present values, including present `T{}` values, must remain present and
  continue through the approved composition;
- nested lookup must stop at the first approved absence or define an explicit
  nested-presence rule before propagation;
- materialization is forbidden unless the concrete operation already requires
  it;
- a producer must not be traversed, advanced, or repeated unless the approved
  operation contract requires that traversal;
- composition must not unwrap `TryResult<T>` implicitly and must not introduce
  hidden conversion operators;
- source and parameter ownership, lifetime, and mutation rules remain the
  concrete operation's responsibility.

No generic implicit unwrapping or blanket propagation through higher-order
collection APIs is approved by this document. Those behaviors require separate
binding decisions.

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
- State the exact accepted storage and ownership domain of `T`.
- State safe fallback conversion and fallback conversion rejection behavior.
- State the operation's relation to existing `DefaultReturningResult`,
  `CheckedFailureResult`, and `PreflightPredicate` classifications.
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
- Define `TryResult` as the repository-owned presence-bearing aggregate, not as
  a synonym for `CheckedFailureResult`.
- Distinguish `present(result)` from any field or wrapper name and preserve
  `DefaultElement`, `Lookup`, `Indexed`, `OwningValue`, and
  `NothrowCollectionElement` terminology.
- Add namespace and public-header terms only when the concrete operation is
  ready for representation.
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
- State that `TryResult<T>` is stack-only and does not introduce allocation,
  exceptions, RTTI, hidden state, or implicit `T` conversion.
- State any operation-specific storage or copy constraint for `T`.
- State that checked-failure operations requiring richer failure information
  remain separate.
- State composition behavior only for the concrete approved operation; do not
  introduce a generic implicit-unwrapping mechanism.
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
- State fallback conversion and present `T{}` behavior.
- State composition and nested-absence behavior for any applicable composed
  operation.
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
- present `T{}` values through lookup or composition;
- incompatible fallback types and fallback conversion loss;
- no implicit `TryResult<T>` to `T` conversion;
- exact fallback return when absent;
- nested absence and nested present `T{}` behavior where approved;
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
- Require `T` storage and fallback conversion to satisfy the concrete
  requirements, including operation-specific no-throw constraints.
- Implement `present(result)`, `deref(result)`, `deref(result, fallback)`, and
  `operator bool()` without comparing `T` to `T{}` as a presence test.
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
- State the exact storage or copy constraints for `T` and fallback conversion
  policy.
- State how `TryResult<T>` differs from checked-failure and direct fallback
  surfaces.
- Do not present a composed result as unwrapped unless the concrete operation
  explicitly defines unwrapping.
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
- `T{}` is tested as present and is never used to infer absence;
- fallback conversion is explicit, safe, and documented;
- `TryResult<T>` storage and copy constraints are documented and tested;
- implicit conversion from `TryResult<T>` to `T` is absent;
- checked-failure and richer-failure operations remain outside `try_*`;
- concrete composition rules do not introduce generic implicit unwrapping;
- preflight behavior agrees with `try_*` through shared logic or an approved
  direct result calculation;
- no unnecessary preflight or `try_*` was invented;
- requirements, vocabulary, architecture, specs, tests, code, and documentation
  are represented or explicitly pending;
- no implementation, test, or documentation artifact contradicts requirements;
- strict traceability, no-heap, and Doxygen gates pass for changed surfaces;
- no commit was created unless the user separately requested and approved the
  repository's commit workflow.
