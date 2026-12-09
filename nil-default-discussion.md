# Nil and Default Value Disambiguation Discussion

## Context

The existing cljonic contracts use a typed default value, normally `T{}`, as the
result of an access that cannot return a valid element. This includes collection
lookups, empty sequence access, failed nested access, and some conversion or
Variant access paths.

The FNIL free function has a related problem. Clojure `fnil` replaces a `nil`
argument with a supplied replacement. cljonic has no public `nil` value, so the
proposed contract instead uses `T{}` as the absent/default argument marker.

## Generic Presence Wrapper

A coworker proposed a generic wrapper that identifies a value as intentionally
present even when its underlying value equals `T{}`.

A candidate concept is:

```cpp
Present<T>{T{}}
```

The three relevant states are:

- Ordinary `T{}`: absent, default, or nil-like in an operation that defines
  `T{}` as such.
- Ordinary non-default `T`: present and unchanged.
- `Present<T>{T{}}`: the underlying value is `T{}`, but the wrapper marks it as
  intentionally present.

The wrapper should remain a nominal, explicitly recognized value type. It should
not introduce implicit conversion back to `T`, so callers must opt into
unwrapping or operation-specific handling.

## FNIL Application

For FNIL, the wrapper would distinguish:

```cpp
fnil(f, replacement)(T{})              // Replace T{} with replacement.
fnil(f, replacement)(Present(T{}))      // Preserve T{} without replacement.
```

The wrapper should wrap the caller's argument, not the FNIL replacement.
Wrapping the replacement would not preserve the intentional-presence distinction
after the wrapped value is passed to `f`.

For a concrete callable, compile-time checking can inspect the parameter type,
replacement type, `T{}` equality domain, invocability, and safe-conversion
rules. Generic callables can be checked at concrete invocation.

## General Applicability

A generic presence wrapper could apply beyond FNIL to APIs that interpret or
compose values.

Strong candidates include:

- `fnil`: distinguish an absent argument from an intentional default argument.
- Future `keep` or `keep-indexed`: distinguish "keep `T{}`" from "omit this
  value."
- Future `some`: distinguish a matching default-valued result from no match.
- Future `replace`: distinguish an intentional default replacement from a
  sentinel-based omission policy.
- Future nested lookup APIs: distinguish absence at an intermediate or final
  level from a default-valued but present value.

Existing cljonic APIs that could benefit include:

- `get(vector, index)` and `get(map, key)`: presence could travel through
  composition, while `contains` remains the authoritative standalone preflight.
- `find(map, key)`: a wrapped or explicit result could distinguish absence from
  an intentionally default-valued entry.
- `first`, `ffirst`, `fnext`, `last`, and `peek`: a wrapper could mark a real
  default element when passing its result onward.
- `Variant` access: a wrapper could distinguish an inactive alternative's
  default value from an active alternative whose value equals `T{}`.
- Conversion APIs: a wrapper could supplement `can_to*` or conversion mode
  contracts in a result-plus-presence form.

The wrapper is most useful for higher-order or composed APIs that already need
to interpret a value. It is less necessary for direct lookup APIs that already
provide `contains`, `is_empty`, `has_*`, or `can_*`.

## Relationship to Preflights

A presence wrapper can reduce or replace some **value-presence disambiguation**
preflights. It could complement APIs such as:

- `contains(map, key)`
- `has_first`
- `has_next`
- `has_fnext`
- `can_get`

It does not eliminate preflight predicates generally. Preflights also determine:

- Operation feasibility.
- Capacity and collection bounds.
- Key and index validity.
- Numeric conversion range.
- Whether a complete result fits.
- Whether a call has a compatible type and arity.

A presence wrapper answers "is this value intentionally present?" It does not
answer "can this operation succeed?"

## Design Considerations

1. Use a nominal wrapper with exact wrapped type `T`.
2. Do not infer presence from equality alone for wrapped values.
3. Preserve `constexpr`, `noexcept`, copy-safety, and non-allocation behavior.
4. Explicitly define unwrapping and forwarding rules for each participating API.
5. Require stable, non-throwing equality for the underlying default
   disambiguation.
6. Reject opaque or unsupported wrapped types instead of silently inspecting
   them.
7. Do not replace every default-returning API result automatically. Wrapper
   participation should be opt-in and explicitly contracted.
8. Keep direct preflights for operations whose feasibility cannot be represented
   as a presence wrapper.

## Open Questions

- What canonical name should the wrapper use, for example `Present`, `Some`,
  `Marked`, or `ExplicitlyPresent`?
- Should the wrapper be named `Present<T>` or factory-created by
  `present(value)`?
- Should collections, Maps, Sets, Variants, and producers admit wrapped values
  explicitly?
- Should an operation unwrap a `Present<T>` implicitly, or return it unchanged
  until a caller requests extraction?
- Should generic presence support replace only one or two preflights, or remain
  a separate composition mechanism?
- Which APIs should participate in the first approved slice?
- Does the wrapper need an absence side, or should ordinary `T{}` remain the
  absence representation?
- How should throwing equality, raw floating-point equality, and opaque
  user-defined types interact with presence detection?

## Recommended Position

Treat the presence wrapper as a future general value-domain concept, not as an
automatic replacement for cljonic result contracts.

Define it in requirements before vocabulary, architecture, Allium specifications,
tests, implementation, or documentation.

Use FNIL as a likely first API proof case because it already has the clearest
need to distinguish:

- Default/nil-like argument.
- Non-default argument.
- Intentional default argument.
