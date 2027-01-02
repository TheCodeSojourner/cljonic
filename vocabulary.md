---
created: 2026-08-05
last_updated: 2027-01-01
status: draft
---

## Core Vocabulary

## Current Scope

The current implementation and tests cover the collection and value types
(`Vector`, `MapEntry`, `Map`, `Set`, `Queue`, `String`, and `Variant`), the
producers `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`,
`DropWhile`, `DropLastProducer`, `KeepProducer`, `KeepIndexedProducer`, `KeysProducer`, and `ValsProducer`,
with their direct construction, member observation, callable collection forms,
and factories. The active free-function surface includes
primitive operations such as `first`, `has_first`, `next`, `has_next`,
`has_rest`, and `rest`; higher-order operations `map`, `reduce`, `filter`,
`filterv`, `take`, `drop`, `take_while`, `drop_while`, `take_last`, `drop_last`,
`butlast`, `last`, `juxt`, `keep`, `keep_indexed`, `keys`, `vals`, and `merge_with`; producer materialization
through `into`, preflighted by `fits_into`; and presence-carrying lookup and sequence operations
`try_get`, `try_find`, `try_get_in`, `try_first`, `try_last`, `try_nth`, `try_ffirst`,
`try_fnext`, `try_nfirst`, and `try_some`. Sequence conversion (`seq`) converts
collections and supported producers to bounded `Vector` values under
`REQ-SEQ-010`. The `interleave` free function is a binding producer operation
under `REQ-FN-069`; it round-robins one or more cljonic source values and stops
at the shortest source.
Const range traversal and read-only C++ interoperability are active
infrastructure. Module 3 establishes the concrete, array-backed,
bounded collection types, their contiguous storage strategies, linear scan
lookup algorithms, swap-and-remove policies, and primitive free functions.
Module 4 establishes the base producers and explicit producer materialization.
These terms govern stored collection and producer building blocks used across
the active higher-order algorithms.

### SafeImplicitConversion
- **Definition:** Argument admission that preserves type identity or admits a standard arithmetic conversion preserving every source value, precision, range, and semantic domain. Integer/floating domain crossings are rejected even when value-preserving; cross-type Boolean, character, enum, pointer, and user-defined conversions are not admitted by default. Admission is decided from types, not from a particular literal. This approved policy has not yet been propagated to implementation.
- **Deprecated Synonyms:** safe coercion
- **Related:** ValuePreservingConversion, CheckedNormalization, NothrowCollectionElement, NothrowElementConstruction
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `short` to `long long` and value-preserving `float` to `double` are permitted; integer/floating crossings in either direction, `int` to `unsigned int`, and `bool` to `int` are not.

### ValuePreservingConversion
- **Definition:** A conversion whose destination represents the complete source value domain without loss of range, precision, or floating-point special-value support. Value preservation is necessary but not sufficient for SafeImplicitConversion: integer/floating crossings are excluded, and the argument's Boolean, character, enum, and nominal domain must also retain its meaning.
- **Deprecated Synonyms:** lossless coercion
- **Related:** SafeImplicitConversion, CheckedNormalization
- **Usage:** Requirements, architecture, specifications, tests, and implementation
- **Examples:** `float` to `double` is normally value-preserving; `int` to `float` is not when the source has more precision bits.

### CheckedNormalization
- **Definition:** An explicitly specified API path that validates an admitted argument's value before conversion and uses the operation's documented failure outcome for unrepresentable values. It is not an unchecked implicit conversion.
- **Deprecated Synonyms:** checked coercion
- **Related:** SafeImplicitConversion, ValuePreservingConversion, Indexed, DefaultReturningResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** Vector/String indexes check representability before conversion to `std::size_t`; `character_is_valid` checks representability before conversion to `char`.

### NothrowElementConstruction
- **Definition:** The argument-construction admission contract requiring both SafeImplicitConversion to the destination type and non-throwing construction from the actual argument expression, including its cv-qualification and reference category. Safe conversion alone does not prove non-throwing construction. This operation-specific gate is distinct from the NothrowCollectionElement storage contract.
- **Deprecated Synonyms:** non-throwing element construction
- **Related:** SafeImplicitConversion, NothrowCollectionElement
- **Usage:** Requirements, architecture, specifications, tests, and implementation
- **Examples:** Construction of `long long` from a `short` argument satisfies this gate; a potentially throwing same-type copy does not, even though type identity satisfies SafeImplicitConversion.

### Collection
- **Definition:** A bounded cljonic value or data structure admitted to the closed nominal collection domain and governed by collection-specific capacity, access, failure, and value-semantic rules.
- **Deprecated Synonyms:** collection value, cljonic collection
- **Related:** ClosedNominalCollectionDomain, CollectionKind, BoundedStorage, OwningValue
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector`, `Map`, `Set`, `Queue`, and `String` are supported collection kinds in the closed domain.

### Sequence
- **Definition:** A collection or producer domain with a defined logical traversal sequence whose elements may support underflow, indexed access, or sequence observation according to its capabilities. A Sequence may also be semantically ordered, as with `Vector`, `String`, or `Queue`, but logical traversal order does not itself imply semantic ordering; `Map` and `Set` are sequenceable while remaining semantically unordered.
- **Deprecated Synonyms:** ordered sequence, sequential value
- **Related:** Collection, Sequenceable, Traversal, LogicalTraversalOrder, Producer
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `first`, `next`, `rest`, and `seq` are part of the current traversal API. Current collections expose const range traversal in addition to these free functions.

### Sequenceable
- **Definition:** The descriptive form of the `Seqable` capability: participation in the cljonic sequence-operation family under the applicable lifecycle, emptiness, counting, traversal, and sequence-conversion contracts. Being sequenceable does not by itself imply indexed access, lookup, association, contiguous storage, a particular iterator category, or a standard C++ range representation.
- **Deprecated Synonyms:** sequence capability
- **Related:** Sequence, Seqable, Traversal, ConstRangeTraversal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `next(collection)` and `rest(collection)` return lazy `DropProducer` tails of the collection's element type; `rest(producer)` forwards to the lazy `DropProducer` tail returned by `next(producer)`; `has_next(collection)` checks whether that tail is nonempty without constructing it; `seq` converts the value to a bounded `Vector` of its traversal elements. Current collections also provide `count()` and `is_empty(collection)`.

### Indexed
- **Definition:** A semantic capability for *efficient* (constant-time, non-traversing) integer-indexed access to a collection's logical elements. An `Indexed` collection defines a bounded logical index domain, provides non-mutating default-returning access for that domain, and provides `contains` as the non-throwing, non-allocating index-in-range predicate over that same integer domain. Negative indexes are outside the domain when representable by the accepted index type. `Indexed` refines `Lookup` for the integer lookup domain. `Indexed` is distinct from merely supporting positional access by traversal: a collection that requires traversal to reach a position is not `Indexed`. `Indexed` does not imply invocability (`IFn`, callable syntax).
- **Deprecated Synonyms:** indexed access, indexed collection access, index access capability
- **Related:** Lookup, Contains, DefaultReturningResult, CapabilityConcept, Range
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector` and `String` are `Indexed`; `contains(xs, i)` distinguishes an invalid index from a valid position whose value equals its default element. Producers such as `Range` are not `Indexed`, even when they can test whether a position is available for bounded observation.

### Lookup
- **Definition:** A semantic capability for non-mutating access through a collection-defined lookup domain. A `Lookup` collection defines its lookup key type and returns its lookup result for a present key or the documented default or fallback result when absent; for `Map<K, V, N>`, that result is the mapped value `V`, not a `MapEntry<K, V>`. It provides `contains` to distinguish presence without inspecting the returned value. `Lookup` does not imply map-style association or mutation.
- **Deprecated Synonyms:** lookup access, general lookup capability, associative access
- **Related:** Indexed, Associative, Contains, DefaultReturningResult, CapabilityConcept
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `get(map, key)` returns the mapped value; `get(set, value)` returns the stored matching value; `get(vector, index)` and `get(string, index)` return the element at that index.

### Seqable
- **Definition:** The canonical semantic capability for producing a collection's documented logical traversal representation. A `Seqable` collection provides sequence conversion without mutating the source, dynamic allocation, or exceptions; the result is an independently valid bounded value whose elements and order follow the collection's traversal semantics. `Seqable` remains independent of `Indexed`, `Lookup`, and `Associative`; the sequence requirements are implementation-backed through `seq` (`REQ-SEQ-010`). `Seqable` is a closed capability: its membership is cljonic-owned and limited to the supported collections, and no third-party or new type can declare itself `Seqable` through a concept specialization, trait hook, or any other opt-in mechanism (`REQ-CAP-014`).
- **Deprecated Synonyms:** sequenceable capability, sequence capability
- **Related:** Sequenceable, Sequence, Seq, Traversal, ConstRangeTraversal, CapabilityConcept, ClosedCapability
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector`, `Map`, `Set`, `Queue`, and `String` are `Seqable`; its presence does not follow merely from `is_empty` or `count`, and a structurally identical external type is never `Seqable`.

### Associative
- **Definition:** A semantic capability for non-mutating association of a key and value into a collection, producing a new collection value. An `Associative` collection defines its key and value types, valid-key and capacity policy, preserves its source, and provides `can_assoc` as a non-throwing, non-allocating preflight predicate over the complete key/value argument set that agrees with `assoc` for immutable inputs. `Associative` does not by itself imply `Indexed` or `Lookup`; each concrete collection's lookup relationship is explicit.
- **Deprecated Synonyms:** associative capability, associative collection access
- **Related:** Lookup, Assoc, CanAssoc, CopyOnModifyCollection, CapabilityConcept
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Map`, `Vector`, and `String` are `Associative`; `Set` is not associative because its supported update is `conj`, and `Queue` has no access or association capability by default.

### Conjable
- **Definition:** A semantic capability for non-mutating insertion of one element into a collection, producing a new collection value. A `Conjable` collection defines its value type and capacity policy, preserves its source, and provides `conj` together with its `can_conj` preflight predicate. Insertion is collection-specific: `Vector` and `Queue` append at the logical end and rear respectively, `String` appends a character at its logical count under the String character policy, `Set` inserts the element unless already present, and `Map` associates a `MapEntry` entry, replacing an existing key's value. `Conjable` does not by itself imply `Associative`, `Indexed`, or `Lookup`.
- **Deprecated Synonyms:** conjable capability, conj capability
- **Related:** Conj, CanConj, CopyOnModifyCollection, CapabilityConcept, Vector, Set, Map, Queue, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector`, `Set`, `Map`, `Queue`, and `String` are `Conjable`; `String` appends a character with the same invalid-character policy as `assoc`.

### Traversal
- **Definition:** Observation of a collection or producer's active elements through its documented traversal mechanism and bounds, without implying materialization, mutation, indexed access, or a semantic ordering guarantee. The repeatable sequence used during observation is named `LogicalTraversalOrder`.
- **Deprecated Synonyms:** sequence traversal, iteration
- **Related:** Sequence, ProducerIteration, BoundedInspection, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `first`, `next`, `rest`, and `seq` are active traversal operations.

### ConstRangeTraversal
- **Definition:** Read-only logical traversal of a supported collection or other explicitly approved sequenceable value, such as `MapEntry`, through a const range-compatible mechanism that is usable from a const expression, exposes a read-only dereference result, advances without allocation or exceptions, and terminates after exactly the value's active element count in its documented `LogicalTraversalOrder`. ConstRangeTraversal is `constexpr`-capable where the value and element types permit it; it exposes only active elements and does not mutate the source value.
- **Deprecated Synonyms:** const range, read-only range traversal
- **Related:** Traversal, CapabilityConcept, Sequenceable, SequenceableCollection, MapEntry, ReadOnlyInteropAccessor, LogicalTraversalOrder, NoMutationConstraint
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Queue traversal provides FIFO const range observation even when physical storage is circular; vector, map, set, and string expose their active contiguous ranges.

### LogicalTraversalOrder
- **Definition:** The collection-specific repeatable sequence in which active elements are observed by traversal operations, independent of physical storage layout and distinct from semantic ordering guarantees. A logical traversal order may be exposed for deterministic implementation behavior without making the collection semantically ordered.
- **Deprecated Synonyms:** logical iteration order, traversal order
- **Related:** Traversal, ConstRangeTraversal, Vector, Map, Set, Queue, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Queue traversal is front-to-back FIFO; map and set traversal is repeatable but remains semantically unordered.

### ReadOnlyInteropAccessor
- **Definition:** The mandatory collection-owned C++ interoperability boundary for every supported collection. It is const-qualified and exposes a bounded, non-owning, read-only observation without extending source lifetime or exposing mutable storage access. It is distinct from ordinary internal `ConstRangeTraversal`, but may directly expose that traversal or be realized as a named const-qualified accessor or another explicitly identified const logical-range interoperability mechanism. Its concrete representation may be a `ContiguousConstView` or another const range-compatible form, depending on the collection's physical logical representation.
- **Deprecated Synonyms:** interoperability view accessor, const interop view
- **Related:** PlatformInteroperability, NonOwningView, StandardViewType, ContiguousConstView, ConstRangeTraversal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector::view()`, `Map::view()`, `Set::view()`, and `String::view()` provide contiguous standard views where applicable; Queue uses `begin()`/`end()` logical traversal and does not provide a contiguous view.

### ContiguousConstView
- **Definition:** A read-only non-owning interoperability observation whose complete active logical range is represented by one contiguous sequence of const elements or characters.
- **Deprecated Synonyms:** const span view, contiguous read-only view
- **Related:** ReadOnlyInteropAccessor, StandardViewType, ContiguousStorage, NonOwningView
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A `String` content accessor may expose a `std::string_view`-like contiguous const view excluding its null terminator.

### Capacity
- **Definition:** The finite number of elements or logical units a bounded value can hold under its declared type and configuration. Capacity MAY be zero; a zero-capacity collection is a valid empty owning value rather than an invalid or uninitialized collection.
- **Deprecated Synonyms:** collection capacity, declared capacity
- **Related:** BoundedStorage, CollectionMaximumElementCount, CapacityConstruction, FullState, DefaultElement, ConstRangeTraversal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector<int, 4>` has capacity four, `String<32>` has a logical character capacity of thirty-two, and `Vector<int, 0>` is a valid empty collection that reports zero count, supports empty const traversal, and cannot store elements.

### SourceObservationCapacity
- **Definition:** The canonical bounded-capacity value derived from a source's observable-count bound. For a collection, it is the collection `Capacity`; for a producer, it is the producer's configured observation bound. It is saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`.
- **Deprecated Synonyms:** source observation bound, source observable-count bound
- **Related:** Capacity, BoundedResult, BoundedStorage, CollectionMaximumElementCount, FiniteObservation, CljonicSource
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** PartitionBy chunk vectors use `SourceObservationCapacity`, while a collection source contributes its `Capacity` and an unbounded producer contributes its configured observation bound.

### FreeFunction
- **Definition:** A public operation expressed as a namespace-level function rather than a member of the value it observes or transforms.
- **Deprecated Synonyms:** free function API, namespace-level operation
- **Related:** SemanticPredicateName, Traversal, PreflightPredicate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `contains(xs, i)` and `fits_into(destination, producer)` are free-function forms of orthogonal operations.

### Identity
- **Definition:** The Clojure-compatible public `cljonic::core::identity(x)` free function that accepts exactly one argument and returns its exact C++ type and value unchanged. It is `constexpr`, `noexcept`, non-mutating, non-allocating, and referentially transparent; the argument must be nothrow copy constructible. Zero or multiple arguments and arguments without nothrow copy construction are rejected at compile time.
- **Deprecated Synonyms:** identity function
- **Related:** FreeFunction, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `identity(42)` equals `42` with type `int`; `identity(vector(1, 2, 3))` returns the same `Vector<int, 3>` value.

### Constantly
- **Definition:** The Clojure-compatible public `cljonic::core::constantly(value)` higher-order function that captures exactly one nothrow-copy-constructible value and returns a function. Every invocation of the returned function ignores zero or more arguments and returns a copy of the captured value with the same C++ type and value. It is `constexpr` when copy and storage support constant evaluation, `noexcept` where copy construction is nothrow, non-mutating, non-allocating, and ordinary function behavior. Zero or multiple constructor arguments and throwing-copy values are rejected at compile time.
- **Deprecated Synonyms:** constant function, always-returning function
- **Related:** FreeFunction, Identity, Complement
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `constantly(42)(0, 100)` equals `42`; `constantly(vector(1, 2))(3)` returns a `Vector<int, 2>` copy.

### Complement
- **Definition:** The Clojure-compatible public `cljonic::core::complement(predicate)` higher-order function. It captures exactly one nothrow-copy-constructible predicate and returns a function that forwards invocation arguments to the predicate and logically negates its bool-convertible result. It is `constexpr` where predicate copy and invocation support constant evaluation, non-mutating, non-allocating, and referentially transparent for ordinary predicates. Zero or multiple predicates, throwing-copy predicates, incompatible invocation arguments, and non-bool-convertible predicate results are rejected at compile time.
- **Deprecated Synonyms:** predicate complement, complement function
- **Related:** FreeFunction, Identity, Comp
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `complement(is_positive)(0)` is `true`; `complement(is_positive)(3)` is `false`.

### EveryPred
- **Definition:** The Clojure-compatible public `cljonic::core::every_pred(...)` higher-order function. It accepts at least one predicate and returns a function that forwards one common supplied invocation argument list to each predicate. It returns `true` exactly when every predicate returns exactly `bool(true)`; predicates are invoked from left to right and later predicates are not invoked after the first predicate returns false. Predicates require non-throwing copy construction and invocation for the common argument list and must return exactly `bool`.
- **Deprecated Synonyms:** every predicate, all-predicate function
- **Related:** FreeFunction, Identity, Complement, Comp
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `every_pred(is_positive, is_even)(4)` is `true`; `every_pred(is_positive, is_even)(3)` is `false` after evaluating `is_positive` and before invoking `is_even`.

### Juxt
- **Definition:** The Clojure-compatible public `cljonic::core::juxt(...)` higher-order function. It accepts at least one nothrow-copy-constructible function and returns a function that forwards the complete common invocation argument list to each captured function from left to right. The returned result is a `std::tuple` whose positions preserve each function's exact invocation result type and left-to-right invocation order. Functions require nothrow invocation for admitted arguments and safe implicit-conversion parameter admission.
- **Deprecated Synonyms:** juxtaposition function, function tuple
- **Related:** FreeFunction, Identity, Complement, EveryPred, Fnil, Comp
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `juxt([](int x) noexcept { return x + 1; }, [](int x) noexcept { return x * 2; })(3)` returns a tuple containing `4` and `6`.

### Fnil
- **Definition:** The Clojure-compatible public `cljonic::core::fnil(f, replacements...)` higher-order function. It requires at least one replacement and returns a function that copies the callable and replacements. It patches the first corresponding arguments by value when an argument exactly equals its typed `T{}` default under cljonic stable, non-throwing equality. Non-default arguments and unpatched variadic arguments are forwarded unchanged. Fixed callables require exact invocation arity; generic callables are checked for concrete invocations. Replacements require exact parameter types or cljonic safe implicit conversions. Throwing-copy callables or replacements, incompatible invocations, and replacement counts beyond a fixed callable's parameter count are rejected at compile time.
- **Deprecated Synonyms:** fnil function, default-patching function
- **Related:** FreeFunction, Identity, Constantly, Complement, EveryPred, DefaultElement, StableEquality
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `fnil(safe_sum, 10, 20)(0, 0)` equals `30`; `fnil(safe_sum, 10)(3, 4)` equals `7`.

### Comp
- **Definition:** The Clojure-compatible public `cljonic::core::comp(...)` higher-order function. Zero functions return an identity function; one function returns an equivalent function; two or more functions return a function that invokes the supplied functions from right to left. The returned function is `constexpr`, non-throwing, non-allocating, non-mutating, and referentially transparent where its copied functions and result types satisfy those properties. Incompatible parameter and return types are rejected at compile time.
- **Deprecated Synonyms:** function composition
- **Related:** FreeFunction, Identity
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `comp()` returns a function that preserves `42`; `comp(inc, inc)(5)` returns `7`; `comp(f, g, h)(x)` invokes `f(g(h(x)))`.

### Compare
- **Definition:** The canonical sign-only comparison free function `cljonic::core::compare(x, y)`. It accepts exactly two operands and returns a negative integer for less, zero for equivalent, and a positive integer for greater; callers depend only on the sign, not the magnitude. It is `constexpr`, `noexcept`, non-mutating, non-allocating, and never materializes producers. Sequential comparison includes String and permits cross-family comparison with Vector, Queue, or supported producers when String and the partner sequence use plain `char` elements; partner values outside String's character range are compared by their unsigned plain-character byte codes.
- **Deprecated Synonyms:** comparator, Clojure compare
- **Related:** FreeFunction, TotalOrder, TotallyOrdered, SafeImplicitConversion, SequentialEquality, Variant
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `compare(false, true)` is negative and `compare(true, false)` is positive; direct and sequential `char` values compare by unsigned plain-character byte codes; `compare(vector(1, 2), range(1, 4))` compares the first differing logical element; `compare(prefix, longer_vector)` is negative after equal corresponding elements.

### BooleanOrdering
- **Definition:** The family of boolean ordering predicates `cljonic::core::greater`, `cljonic::core::greater_equal`, `cljonic::core::less`, and `cljonic::core::less_equal`. Each accepts Clojure-style unary, binary, and variadic arities and returns `bool`: unary always returns true, binary evaluates the direct relation, and variadic evaluates adjacent operands left to right and short-circuits at the first false relation. Each predicate uses the admitted scalar, sequential, producer, String, and Variant ordering domain of `Compare` and never materializes producers.
- **Deprecated Synonyms:** relational predicates, Clojure ordering predicates
- **Related:** FreeFunction, Compare, TotalOrder, TotallyOrdered, SafeImplicitConversion, SequentialEquality, Variant
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `greater(3, 2, 1)` is true, `greater_equal(2, 2, 1)` is true, `less(1, 2, 3)` is true, and `less_equal(1, 1, 2)` is true.

### BoundedStorage
- **Definition:** Storage with a finite, statically knowable bound that does not require dynamic allocation for supported operations.
- **Deprecated Synonyms:** bounded storage, fixed storage
- **Related:** StaticInspectableStorage, Capacity, NoHeapConstraint, EmbeddedConstraint
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A collection's inline buffer is bounded storage whose capacity is visible from its type or configuration.

### SourceConstruction
- **Definition:** Construction of an owning cljonic collection directly from an external non-cljonic range or view source, copying source elements into the collection's bounded storage without retaining the source or borrowing its lifetime. A cljonic collection or producer argument is not a SourceConstruction source; it is admissible only as a single element of exactly that element type (`SameTypeArgumentIsOneElement`) or enclosed by `EnclosureConstruction`.
- **Deprecated Synonyms:** direct source import, bounded source import
- **Related:** Collection, Capacity, BoundedStorage, OwningValue, PlatformInteroperability, RangeViewMaterialization, EnclosureConstruction, SameTypeArgumentIsOneElement
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Vector<int, 4>{source_range}`, `Map<Key, Value, 4>{source_view}`, and analogous constructors for `Set`, `Queue`, and `String` perform SourceConstruction. This direct constructor is for external C++ ranges and views; ordinary Vector creation uses the lowercase `vector` factory, and ordinary Map creation uses the lowercase `hash_map` factory.

### SameTypeArgumentIsOneElement
- **Definition:** The constructor-selection rule that a single constructor argument whose type is exactly the collection's element type is pack construction of one element, and is never treated as a range or view source to materialize. A cljonic collection or producer argument that is not exactly the element type is rejected as a source argument; complete materialization remains the role of `into`, preflighted by `fits_into`.
- **Deprecated Synonyms:** pack preference, single-argument disambiguation
- **Related:** SourceConstruction, RangeViewMaterialization, ProducerMaterialization, CapacityConstruction, Conj, EnclosureConstruction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `vector<Range<int>, 4>(r)` constructs a vector containing the single producer value `r`; `into(vector<int, 4>(), Range<int>{0, 3, 1})` materializes the producer's elements.

### EnclosureConstruction
- **Definition:** Construction in which a sole cljonic collection or producer argument becomes the single element of a destination whose element type is that argument's type and whose capacity is one. The lowercase `vector(value)` factory is idiomatic; the corresponding class-template-argument-deduction form remains available. EnclosureConstruction mirrors a Clojure collection literal (`[v]`, `#{v}`) and performs neither a copy nor element materialization. For a same-type copy, use ordinary copy initialization (`auto copy = value`).
- **Deprecated Synonyms:** nesting construction, wrapping construction
- **Related:** SameTypeArgumentIsOneElement, SourceConstruction, Collection, Producer, CapacityConstruction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `vector(vector<int, 2>(1, 2))` produces a `Vector<Vector<int, 2>, 1>` containing one element; `auto copy = v` copies `v`.

### SourceConstructionDiagnostic
- **Definition:** The targeted compile-time diagnostic that explains why a cljonic collection or producer argument is rejected by a collection's direct source constructor (REQ-DIAG-010). It is a constructor overload constrained on the negation of the source-admission rule that emits a single `static_assert` naming the collection and the violated source-construction rule. Where a supported single-element form applies, the message may identify it; it does not recommend materialization or refer to `into` or `fits_into`. It never produces a value and is never a supported call target.
- **Deprecated Synonyms:** constructor rejection message, source-construction fallback
- **Related:** SourceConstruction, EnclosureConstruction, RejectionDiagnostic, SameTypeArgumentIsOneElement
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Passing `Range<int>` to a `Vector<int, N>` source constructor reports a `SourceConstructionDiagnostic` explaining that the cljonic producer is not a source-constructor argument, instead of a generic element-conversion error.

### RangeViewMaterialization
- **Definition:** The bounded-prefix realization of a range or view source into an owning collection during SourceConstruction. A source with a statically known extent that exceeds the destination capacity is rejected at compile time; a dynamic or otherwise unknown extent is copied until the destination is full and then follows the collection's bounded-prefix policy.
- **Deprecated Synonyms:** range materialization, view materialization, source range realization
- **Related:** SourceConstruction, ConstRangeTraversal, NonOwningView, StandardViewType, Capacity, BoundedPrefixResult, ProducerMaterialization
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A `std::span<const int, 3>` can be checked against `Vector<int, 2>` at compile time, while a dynamic `std::span<const int>` is copied only through the destination's available capacity.

### PlatformInteroperability
- **Definition:** The capability boundary describing which standard C++ and embedded-platform facilities cljonic may use while preserving its documented resource, diagnostic, and value semantics. PlatformInteroperability includes mandatory `ConstRangeTraversal` support for cljonic implementations and mandatory collection-owned `ReadOnlyInteropAccessor` support for every supported collection; a `ContiguousConstView` is conditional on the collection's physical logical representation. Public semantic cljonic free functions MUST NOT return standard ranges, standard views, borrowed iterators, or other lazy or non-owning traversal results. PlatformInteroperability does not require every collection to expose one contiguous standard view or define how applications use standard C++ ranges and views.
- **Deprecated Synonyms:** platform compatibility, standard-library interoperability
- **Related:** EmbeddedConstraint, NoHeapConstraint, NoExceptionConstraint, ConstRangeTraversal, ReadOnlyInteropAccessor, StandardViewType, ContiguousConstView
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A capability may be implemented with standard C++ facilities only when their behavior satisfies the active cljonic profile.

### AggregateLikeStruct
- **Definition:** A user-defined aggregate-shaped type that may participate in an operation only when every capability required by that operation is explicitly satisfied.
- **Deprecated Synonyms:** aggregate-like type, aggregate struct
- **Related:** SimpleAggregateBoundary, StableEquality, TotalOrder
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Storage of an aggregate-like struct does not by itself imply equality, ordering, parsing, or other capabilities.

### StableEquality
- **Definition:** An equality-admission capability that rejects floating-point comparisons the library can detect. At an opaque user-defined class boundary, a non-throwing `operator==` is trusted as the author's assertion of suitable equality; cljonic cannot inspect or verify its members or semantics. This applies to aggregate and non-aggregate classes alike, including those with floating-point members; their internal equality semantics are the author's responsibility (`REQ-NUM-018`). Library-analyzable components and explicitly excluded wrapper types do not acquire this exemption. Detectability is the criterion: every floating-point equality comparison the library can detect — raw floating-point operands, `Set` element types, `Map` key types, and detectable floating-point-bearing components — is rejected at compile time, and no detectable comparison is ever silently admitted (`REQ-NUM-019`).
- **Deprecated Synonyms:** stable equality comparable, equality capability
- **Related:** GeneralEquality, NumericEquality, AggregateLikeStruct, SimpleAggregateBoundary, AggregateEqualityBoundary
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `StableEqualityComparable<T>` requires a non-throwing `a == b`; `Vector<double, 2>` is rejected because the library can analyze the element type, while `Vector<MyStruct, 2>` is admitted when `MyStruct::operator==` is non-throwing even if `MyStruct` contains a `double` member. A class with potentially throwing equality is rejected for equality, but may still meet an independent storage contract.

### TotalOrder
- **Definition:** A stable, complete ordering capability layered on stable equality and expressed by a supported ordering relation.
- **Deprecated Synonyms:** totally ordered, total ordering capability
- **Related:** StableEquality, NumericPolicy
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `TotallyOrdered<T>` is required only by operations whose contract needs a total order.

### DiscreteNumericType
- **Definition:** A numeric type with discrete values suitable for bounded index, count, capacity, or conversion policies without floating-point equality semantics.
- **Deprecated Synonyms:** discrete numeric, integral numeric type
- **Related:** NumericPolicy, ExactConversion
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** An index policy may accept a discrete numeric type and reject a negative or non-representable value before access.

### NumericPolicy
- **Definition:** The explicit rule governing numeric comparison, representability, conversion, overflow, and failure for an operation. For the approved but unimplemented explicit conversion API, exact is the default; distinct compile-time `cljonic::core::conversion::truncate` and `cljonic::core::conversion::nearest` tags select the documented lossy policies for admitted source/destination pairs. Unsupported policy combinations are rejected at compile time.
- **Deprecated Synonyms:** numeric semantics, numeric contract
- **Related:** DiscreteNumericType, DeterministicOverflowPolicy, ExactConversion, LossyConversion, ExplicitConversion
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `to_int(floating_value, conversion::truncate)` requests truncation toward zero; `to_float(integer_value, conversion::nearest)` requests nearest rounding subject to the approved range and underflow rules.

### FullState
- **Definition:** The bounded-capacity condition in which a collection cannot accept another element under the applicable insertion or update operation.
- **Deprecated Synonyms:** full collection state, capacity-full state
- **Related:** Capacity, PreflightPredicate, DeterministicBehavior
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `full` or an equivalent capacity inspection reports whether a bounded insertion can complete.

### Contains
- **Definition:** The canonical boolean free function modeled on Clojure's `contains?`; it tests whether its argument belongs to the applicable lookup or indexed domain without performing a default-returning access. For maps it tests key presence; for sets it tests element presence. Map and Set arguments must satisfy SafeImplicitConversion to the declared lookup type together with the operation-specific domain constraints. For indexed collections (`Vector`/`String`), it tests whether a non-boolean, non-character integral index is in range, using CheckedNormalization rather than unchecked conversion. `Range::contains` is a separate member predicate for bounded-observation availability and is not provided by the free function.
- **Deprecated Synonyms:** `contains?`, contains predicate, key-presence check
- **Related:** FreeFunction, Indexed, Lookup, PreflightPredicate, VerbPredicate, IndexedProducer, Range
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `contains(m, key)` tests a map key, `contains(s, value)` tests set membership, and `contains(xs, index)` tests whether a Vector or String position is valid. A Range exposes `r.contains(index)` for bounded-observation availability.

### FitsInto
- **Definition:** The canonical materialization-completeness preflight predicate; its C++ free-function spelling is `fits_into`. It returns a non-throwing, non-allocating boolean indicating whether every value from a compatible `CljonicSource` can be inserted into a Vector, Set, Map, Queue, or String destination under the same insertion and capacity rules as `into`. Vector, Queue, and String compare finite source count to remaining capacity; Set and Map account for existing and earlier source values or keys, since duplicates and matching-key replacements consume no capacity. String preflight does not evaluate character validity because runtime `into` normalizes invalid characters. Finite Set/Map preflight may traverse the source and evaluate producer callbacks; it shares no realization cache with `into`, so its prediction requires the subsequent traversal to yield the same values. Every unbounded producer returns false. Complete materialization means the entire finite result, not its capped observable prefix: a finite source whose complete consumption exceeds its approved traversal bound also returns false, including when Set duplicates or Map key replacements avoid capacity growth. Preflight does not inspect an unobservable suffix. External C++ range or view sources are excluded.
- **Deprecated Synonyms:** materialization-fit check, capacity-fit predicate
- **Related:** FreeFunction, ProducerMaterialization, CompleteResult, BoundedPrefixResult, PreflightPredicate, CapabilityPredicate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `fits_into(destination, producer)` or `fits_into(destination, source)` is checked before `into(destination, producer)` or `into(destination, source)` when complete materialization matters.

### Into
- **Definition:** The canonical owning-materialization free function modeled on Clojure's `into`; its C++ spelling is `into`. It folds a compatible `CljonicSource` in traversal order into a copy of the destination, returning the destination type and leaving both input values unchanged. Vector and Queue append; Set inserts distinct values; Map associates compatible nominal MapEntry values, with later matching keys replacing earlier values; String appends characters. Actual source references must satisfy the destination's existing safe implicit conversion and non-throwing insertion rules. At full capacity, Set accepts an already-present value as a no-op, and Map accepts a MapEntry with an already-present key as a value replacement; Vector, Queue, and String cannot accept further values. Invalid String characters are rejected during constant evaluation; at runtime they are replaced with `'.'` and traversal continues. Processing stops before the first value requiring unavailable capacity, without skipping it. Source traversal respects its approved observation bound, including CollectionMaximumElementCount for unbounded sources, even when Set or Map insertion consumes no capacity. A capped prefix of a larger finite result is not complete materialization. Use `fits_into` beforehand when complete materialization matters. External C++ ranges and views are imported only through direct source construction.
- **Destination Domain:** `CljonicVector`, `CljonicSet`, `CljonicMap`, `CljonicQueue`, and `CljonicString` destinations are admitted. Producer destinations are excluded.
- **Deprecated Synonyms:** `into`, materialization function, owning materialization
- **Related:** FreeFunction, ProducerMaterialization, FitsInto, CljonicSource, BoundedPrefixResult, CompleteResult
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `into(vector_destination, source)` appends values; `into(set_destination, source)` deduplicates them; `into(map_destination, entry_source)` replaces matching keys; `into(queue_destination, source)` appends at the rear in FIFO order; `into(string_destination, character_source)` appends characters.

### BoundedResult
- **Definition:** An owning result whose capacity and maximum represented cardinality are finite under the operation's documented constraints.
- **Deprecated Synonyms:** bounded output, finite result
- **Related:** CompleteResult, BoundedPrefixResult, BoundedStorage
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A materialized producer result is a bounded result even when the producer itself is unbounded.

### PartialResult
- **Definition:** A result that does not contain the operation's complete result because a documented capacity or result policy limits what can be represented; the canonical cljonic term is `BoundedPrefixResult`. Direct source construction may intentionally produce this bounded result, while complete source materialization uses `into`, with `fits_into` deciding whether the complete result fits.
- **Deprecated Synonyms:** partial output, truncated result
- **Related:** BoundedPrefixResult, CompleteResult, FitsInto
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** An `into` operation may return a partial result when `fits_into` is false.

### ExactConversion
- **Definition:** A conversion that preserves the supplied source value exactly in the destination representation and satisfies the applicable representability and domain policy. It is the default for the explicit conversion API. Its value-specific check differs from SafeImplicitConversion's whole-source-type admission rule; signed floating zero to integer zero follows the explicit approved exception.
- **Deprecated Synonyms:** exact numeric conversion, lossless conversion
- **Related:** CheckedConversion, LossyConversion, NumericPolicy, ExplicitConversion, SafeImplicitConversion
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `to_int(42.0)` is exact; `to_int(42.5)` fails under the default policy.

### CheckedConversion
- **Definition:** A conversion that verifies representability or validity under its documented policy without throwing or allocating. For the explicit conversion API, the matching preflight predicts conversion success for the same value and policy; normal failure returns the documented fallback, while diagnostic-mode failure records an error and invokes the handler.
- **Deprecated Synonyms:** checked numeric conversion, validated conversion
- **Related:** ExactConversion, LossyConversion, CheckedFailureResult, PreflightPredicate, ExplicitConversion, ConversionDiagnosticMode
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_to_int(value)` reports whether the corresponding exact `to_int(value)` succeeds.

### LossyConversion
- **Definition:** A conversion that may discard source information only under an explicitly documented policy. The explicit conversion API permits floating-to-integer truncation toward zero, checking the mathematical truncated integer against destination range before casting, and nearest rounding for integer-to-floating or different-type floating-to-floating conversion. Nearest chooses the even least-significant significand digit at halfway ties, independently of ambient rounding mode. These policies reject overflow, non-finite input, and nonzero-to-zero nearest rounding; they never wrap or saturate. Same-type conversion permits only exact default and retains validity checks.
- **Deprecated Synonyms:** lossy numeric conversion, narrowing conversion
- **Related:** ExactConversion, CheckedConversion, NumericPolicy, ExplicitConversion
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A lossy conversion is permitted only when the governing operation explicitly documents that policy.

### ExplicitConversion
- **Definition:** A `cljonic::core` named `to_*` or generic `to<T>` operation that retains its original source type and value until validating it against an explicitly selected destination contract. Numeric destinations admit supported non-character integers and floating types; integer destinations additionally admit plain `char`, preserving its native platform signedness and numeric value. The separate `char` and `std::byte` destinations admit non-character integers, `char`, and `std::byte`. Character destinations check the platform's `char` range; byte destinations check `0..UCHAR_MAX` without reinterpreting negative `char` values. These low-level conversions admit NUL and representable non-ASCII values independently of String character validity. Other character types remain unsupported, as do character-to-floating and byte-to-numeric conversions. Aliases follow their actual underlying types. Unsupported types and policy combinations are compile-time rejections, distinct from admitted-value failures. Conversion defaults to exact; selected loss policies apply only to admitted numeric combinations, not character or byte pairs. Matching `can_to_*` or `can_to<T>` preflights predict success for the same value and policy. It is distinct from Parsing and does not invoke arbitrary user-defined conversions or provide an arbitrary C++ cast facility.
- **Deprecated Synonyms:** none
- **Related:** ExactConversion, LossyConversion, CheckedConversion, NumericPolicy, PreflightPredicate, ConversionDiagnosticMode, Parsing
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `to_int('\0')` returns zero and `to_char(0)` returns NUL even though NUL is invalid String content; `to_int('A')` returns the platform's numeric character code, not a parsed digit.

### ConversionDiagnosticMode
- **Definition:** The compile-time-selectable mode for explicit conversions that records a `cljonic::core::ConversionError` in shared static state and invokes the application's non-returning handler on runtime failure. Preflights do not modify diagnostic state. Normal mode uses documented fallbacks and has no diagnostic-state storage; it is the default.
- **Deprecated Synonyms:** none
- **Related:** ExplicitConversion, CheckedConversion, PreflightPredicate, DefaultReturningResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** A diagnostic build selects `CLJONIC_CONVERSION_DIAGNOSTICS=1`; its failure handler reads the error through `cljonic::core::conversion_error()`.

### Parsing
- **Definition:** The bounded interpretation of an input representation into a cljonic value with explicit validity, representability, and failure semantics.
- **Deprecated Synonyms:** value parsing, text parsing
- **Related:** CheckedConversion, CheckedFailureResult, DeterministicBehavior
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Parsing invalid or unrepresentable input returns the documented non-throwing failure outcome.

### FiniteObservation
- **Definition:** Observation of a producer or value over a finite, explicitly bounded domain, without implying that an unbounded source has a finite complete result.
- **Deprecated Synonyms:** bounded observation, finite producer observation
- **Related:** BoundedInspection, FiniteStatus, ProducerIteration, UnboundedProducer
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Inspecting the first bounded prefix of an unbounded producer is finite observation.

### FiniteStatus
- **Definition:** The non-throwing `is_finite()` predicate result that distinguishes a producer with a finite complete result from an UnboundedProducer. FiniteStatus governs complete-result preflight; it is distinct from the bounded observable traversal returned by `count()`.
- **Deprecated Synonyms:** boundedness flag, completion status
- **Related:** UnboundedProducer, PreflightPredicate, ProducerIteration, ProducerMaterialization
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `range(0, 5).is_finite()` is true, while a zero-step Range and `repeat(value)` report false even though both have capped traversal.

### FiniteDeepEquality
- **Definition:** Equality comparison that observes and compares only the documented finite domain of two values or producers, rather than requiring an unbounded source to terminate.
- **Deprecated Synonyms:** bounded deep equality, finite sequence equality
- **Related:** FiniteObservation, GeneralEquality, StableEquality, ProducerParameterEquality
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A finite deep-equality operation must document the observed bound when either input is an unbounded producer; producer parameter equality never traverses and therefore needs no observed bound.

### BoundedInspection
- **Definition:** Read-only examination limited by a finite explicit or configured bound, preserving no-heap, no-exception, and deterministic behavior constraints.
- **Deprecated Synonyms:** bounded inspection, limited inspection
- **Related:** FiniteObservation, Traversal, NoHeapConstraint
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A bounded inspection may examine producer elements up to a destination capacity or configured maximum.

### Producer
- **Definition:** An explicit, self-contained value representing a sequence or materialization source without owning the storage of its eventual materialized result. A Producer owns its parameters and MUST NOT borrow source storage, retain hidden mutable state, or depend on a source lifetime. Every Module 4 Producer exposes non-throwing `count()`, `is_finite()`, and const `begin()`/`end()` traversal. Finite count follows each producer's contract: finite Range returns the smaller of its complete cardinality and the configured observation cap, while other finite forms report their specified counts. Finite status does not guarantee complete observability. Unbounded forms return the configured observable traversal cap and report false from `is_finite()`. Producers are not `Indexed` collections: their elements are observed through traversal, and a bounded-observation predicate such as `Range::contains` does not provide positional value access. Cycle has only the public form `cycle(source)` and is always unbounded. No currently supported producer provides positional value retrieval.
- **Deprecated Synonyms:** sequence producer, source producer
- **Related:** Sequence, ProducerOnlyResult, UnboundedProducer, ProducerIteration, ProducerMaterialization, OwningValue, Indexed, Iterate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `range`, `repeat`, `cycle`, `iterate`, and `repeatedly` are producer families when their requirements are active.

### ProducerOnlyResult
- **Definition:** A public operation result whose value is a self-contained producer rather than an owning materialized collection. A ProducerOnlyResult is a result-status category, not a synonym for the Producer value/domain concept. A ProducerOnlyResult owns producer parameters, does not own materialized result storage, and does not borrow source storage or hidden mutable state.
- **Deprecated Synonyms:** producer-only result, unmaterialized result
- **Related:** Producer, UnboundedProducer, OwningValue, ProducerMaterialization
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** An unbounded `range` operation may return a ProducerOnlyResult that must be materialized into an explicit bounded destination.

### Range
- **Definition:** A producer describing an arithmetic sequence from an inclusive start to an exclusive end by a fixed step, defaulting to start `0` and step `1`. Use the lowercase RangeFactory as the idiomatic creation surface at runtime or compile time; the public `Range<T>` type and existing constructors remain supported. A zero step produces an infinite repetition of `start`, taking precedence over otherwise-empty-range cases including equal start and end; a nonzero step that moves away from the end produces an empty finite range. Finite Range forms return the smaller of their complete cardinality and the configured traversal cap from `count()`, and `true` from `is_finite()` even when only a prefix is observable; zero-step forms return the configured traversal cap and `false`. `Range` exposes no canonical `start`/`end`/`step` observation and is not `Indexed`: `r.contains(i)` tests in O(1) whether position `i` is available for bounded observation, but does not retrieve its value. `Range` is not invocable (`IFn`), exposes no callable operator, and positional value retrieval remains deferred future work. `Range` is never `Associative`/`Lookup`; `get`/key-based lookup are excluded.
- **Deprecated Synonyms:** range producer, arithmetic range
- **Related:** Producer, UnboundedProducer, CollectionMaximumElementCount, Contains, CljonicRange, RangeFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `range(0, 5)` produces `0, 1, 2, 3, 4`; `range(0, 0, 0)` produces an infinite repetition of `0` rather than an empty range; when a range is larger than the system maximum, only the available bounded prefix is exposed.

### RangeFactory
- **Definition:** The lowercase `range` free-function family that creates an owning `Range<T>` at runtime or compile time without materializing its results. Deduced `range(end)`, `range(start, end)`, and `range(start, end, step)` require every argument to have the same unqualified signed integral type, matching successful Range constructor deduction without common-type promotion. Explicit `range<T>(...)` forms accept zero through three arguments under the existing Range safe-conversion rules; `range<T>()` is the default empty range with start `0`, end `0`, and step `1`. Untyped `range()` is rejected because no type can be deduced. Every admitted call behaves identically to its equivalent constructor, is non-throwing and non-allocating, preserves its inputs, and retains Range's finite or unbounded observation policy.
- **Deprecated Synonyms:** range factory, arithmetic range factory
- **Related:** Range, SafeImplicitConversion, OwningValue, CollectionMaximumElementCount, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `range(5)` produces `0, 1, 2, 3, 4`; `range(5, 0, -2)` produces `5, 3, 1`; `range<long>(0, 5)` safely widens its parameters; `range<int>()` is empty.

### Repeat
- **Definition:** A Producer that owns one value and yields copies of that value. `repeat(value)` is unbounded; `repeat(count, value)` is finite and yields exactly the normalized count of copies, with an empty result for zero or negative counts. Counted construction likewise uses `Repeat<T>{count, value}` or deduced `Repeat{count, value}`, with deduction based on the repeated value. Both counted surfaces use count-first ordering only, without alternate value-first overloads or argument-order inference (`REQ-FN-013B`). A finite count may have a signed or unsigned integral type other than Boolean or character types, provided its nonnegative type range fits `std::size_t`. Nonpositive counts normalize to zero before unsigned conversion; positive counts are preserved exactly. Boolean, character, floating-point, user-defined, and integral count types whose nonnegative range does not fit are rejected without wrapping or truncation (`REQ-CONV-002E`). Finite Repeat returns its exact normalized count and `true` from `is_finite()`; unbounded Repeat returns the configured traversal cap and `false`. `Repeat` is not `Indexed`, is not invocable (`IFn`), and exposes no `contains`, positional retrieval, key-based lookup, or `get`. Its finite result count governs complete append preflight; its unbounded form has no complete-result fit.
- **Deprecated Synonyms:** repeat producer, repeated-value producer
- **Related:** Producer, UnboundedProducer, ProducerMaterialization, PreflightPredicate, OwningValue
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `repeat(3, 7)` and `Repeat{3, 7}` produce `7, 7, 7`; `repeat(0, 7)` and `repeat(-2, 7)` produce no values; `repeat(7)` supports capped const traversal, while `into(destination, repeat(7))` materializes copies up to the destination's remaining capacity.

The existing lowercase `repeat(value)` and `repeat(count, value)` factories are the idiomatic creation surface at runtime and compile time. The public `Repeat<T>` type and its existing constructors remain supported; preferring the factories does not change their admission, count normalization, or ownership semantics.

### Cycle
- **Definition:** An unbounded Producer created only by `cycle(source)` that owns the source value or an independent copy of its source parameters. For a finite source, Cycle repeats the source sequence in logical traversal order from its beginning after each complete pass. For an unbounded source, Cycle preserves the source's observable traversal without requiring the source to reach an end, so bounded observation of `cycle(source)` produces the same prefix as bounded observation of `source`. Cycle returns the configured observable traversal cap and `false` from `is_finite()`; its complete result never fits a destination, while `into` may materialize a bounded prefix. An empty finite source is valid and produces empty observation.
- **Deprecated Synonyms:** cycle producer, repeating sequence producer
- **Related:** Producer, UnboundedProducer, ProducerMaterialization, PreflightPredicate, OwningValue, SequenceableProducer, CljonicCycle
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `cycle(vector<int, 3>(1, 2, 3))` produces the repeating sequence `1, 2, 3, 1, 2, 3, ...`; `cycle(range(0, 0, 0))` has the same bounded observable prefix as `range(0, 0, 0)`; materializing the finite-source case into `Vector<int, 5>` yields `1, 2, 3, 1, 2`.

### MapEntry
- **Definition:** The bounded owning key-value pair representation used when a map association is explicitly constructed or exposed as an entry value, such as during map traversal. Its key and value are named fields; `first` returns the key, and typed `key` and `val` free functions remain planned user-facing accessors. The ordinary `get` Map lookup returns its mapped value `V`, not a `MapEntry<K, V>`; the dedicated `find` free function returns an entry. Sequenceable behavior is the fixed two-element sequence contract of `REQ-SEQ-013` (`first` is the key, the value accessor is the value, count is two); `seq` rejects `MapEntry` input at compile time.
- **Deprecated Synonyms:** map entry, key-value entry
- **Related:** Map, Lookup, Seqable, ConstRangeTraversal, LogicalTraversalOrder, Traversal, OwningValue, First, Second, MapEntryFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A map-entry result owns its key and value rather than borrowing hidden map storage. Use the lowercase `map_entry(key, value)` factory as the idiomatic creation surface; `MapEntry{key, value}` remains supported.

### GeneralEquality
- **Definition:** Equality over supported values using the applicable semantic equality capability, distinct from numeric equality and from storage identity.
- **Deprecated Synonyms:** structural equality, semantic equality
- **Related:** StableEquality, NumericEquality, FiniteDeepEquality, ProducerParameterEquality, SequentialEquality, Equal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** The named free function `equal` compares supported collection content according to its documented family semantics. For admitted sequential operands, it compares bounded logical observations: the same observed count and elements in the same order, without claiming equality beyond the observation bound. It compares admitted scalar operands with `==` and rejects floating-point operands at compile time at any depth. Native producer `==` instead uses ProducerParameterEquality over stored parameters without traversing produced elements. This distinction does not broaden operand admission or imply automatic traversal of every nested producer.

### SequentialEquality
- **Definition:** The equality family rule under which Vector, Queue, Cycle, Iterate, Range, Repeat, Repeatedly, TakeWhile, and DropWhile are mutually comparable by bounded logical observation (distinct from native producer-parameter equality): two sequential values are equal exactly when their observed counts are equal and their observed elements compare equal in the same order, with element types that are identical or related by a value-preserving implicit conversion (compared in the wider type), regardless of their concrete types. Comparison is order-sensitive, element-wise, lazy (no eager producer materialization), and terminates at the first differing element pair or exhaustion of the shorter logical observation. Each unbounded producer operand uses its configured observable traversal cap, whether the other operand is finite or unbounded; equality makes no claim beyond the observed bounds.
- **Deprecated Synonyms:** sequence equality family, cross-type sequential comparison
- **Related:** Equal, GeneralEquality, FiniteDeepEquality, ProducerParameterEquality, FiniteObservation, StableEqualityComparable
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `equal(vector<int, 4>(1, 2, 3), Range<int>{1, 4, 1})` is true because both produce `1, 2, 3`; `equal(vector<int, 3>(1, 1, 1), repeat(3U, 1))` is true; `equal(cycle(vector<int, 2>(1, 2)), vector<int, 4>(1, 2, 3))` is false after the third element without materializing the Cycle; `equal(repeat(1), repeat(1))` is true by bounded-prefix comparison. Map, Set, and String are never members of the sequential family.

### Equal
- **Definition:** The canonical named general-equality free function mapped conceptually to Clojure's `=`. It implements GeneralEquality over the supported stable-equality domain in the three arities of Clojure's `=`: a unary form that returns true for a single domain-admitted operand, a binary form that compares a pair, and a variadic form that holds exactly when every adjacent operand pair compares equal by the same family rules, evaluated left to right and short-circuited at the first unequal pair, with every adjacent pair and the unary operand individually compile-time gated. Non-collection, non-producer values compare via `==` over the closed value domain of arithmetic scalars, scoped enumerations, aggregate-like structs with a non-throwing `operator==`, and `cljonic::Variant` composites; unscoped enumerations and pointer types are rejected; floating-point values are rejected at compile time at any depth the library can analyze, including nested inside any operand in any arity, while a user-defined class type — an aggregate struct or a non-aggregate class — with a non-throwing `operator==` is admitted as a boundary whose internal equality semantics are the author's responsibility (`REQ-NUM-018`), a non-aggregate class being admitted on the Map-key and Set-element stable-equality capability together with a non-throwing comparison, which keeps parameterized standard-library wrappers (`std::pair`, `std::optional`, `std::tuple`, `std::variant`) out however they are instantiated; the comparison is non-throwing at any depth so the `noexcept` guarantee cannot be violated; standard-library range and container types are rejected at any depth because `equal` is not the C++ interoperability surface, and `std::variant` is rejected because it is not a supported cljonic value type; a pair of ordinary values, and each sequential element position, may use identical types or types related by a value-preserving implicit conversion in at least one direction, compared in the wider type, so a narrowing value relation is harmless while sign-crossing, Boolean, character, enumeration, pointer pairs, and pairs of two distinct user-defined class types remain compile-time rejections; cljonic collections and producers compare by their equality family, with the SequentialEquality family mutually comparable by bounded logical observation and Map, Set, and String comparable only to their own kind; incompatible-family and mixed cljonic-to-non-cljonic pairs fail at compile time. Comparison is recursive over nested values and lazy and element-wise for sequential operands. Sequential equality requires equal observed counts and ordered observed elements, and terminates at the first differing element pair or exhaustion of the shorter logical observation. Each unbounded producer operand uses its configured observable traversal cap, whether the other operand is finite or unbounded; equality makes no claim beyond the observed bounds. This does not introduce automatic traversal of nested producers or replace their specified parameter equality.
- **Deprecated Synonyms:** `=`, general equality function, Clojure equals
- **Related:** GeneralEquality, SequentialEquality, NumericEquality, StableEqualityComparable, NothrowEqualityComparable, ProducerParameterEquality, FiniteDeepEquality, AlternativeStrictEquality, CompileTimeFailure
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `equal(1, 1)` is true by scalar comparison; `equal(1, 1L)` is true because `int` safely widens to `long`; `equal(vector<int, 2>(1, 2), vector<long, 3>(1L, 2L))` is true by sequential equality under safe widening; `equal(1)` is true as the unary arity; `equal(1, 1, 1)` is true as the variadic arity over adjacent pairs; `equal(1, 2, 1)` is false at the first adjacent pair; `equal(vector<int, 3>(1, 2, 3), Range<int>{1, 4, 1})` is true by sequential equality; `equal(map, map)` compares key/value mappings without entry order; `equal(1.0, 1.0)` and `equal(vector<float, 2>(), vector<float, 2>())` fail at compile time under the floating-point rule; `equal(vector<int, 2>(1), 1)` fails at compile time because a collection is never equal to a scalar; `equal(1, vector<int, 2>(1), 2)` fails at compile time because every adjacent pair in the variadic form is gated. Producer `==` remains producer parameter equality and is distinct from `equal`, which may compare produced sequences at the top level.

### IsDistinct
- **Definition:** The canonical named distinctness free function mapped conceptually to Clojure's `distinct?`. It accepts at least one stable-equality-domain operand and returns true for unary calls. In binary calls it compares the two admitted operands and returns false when they are equal under the existing equality family and safe-conversion rules. In variadic calls it returns true exactly when no pair of arguments compares equal, including non-adjacent pairs, and evaluates pair comparisons left to right with short-circuiting at the first equal pair. Arguments are individually admitted by the cljonic equality value domain, including collections and producers; heterogeneous admitted types are allowed, and an incompatible pair or pair from different equality families is distinct rather than rejected. Compatible pairs reuse GeneralEquality family and safe-conversion behavior. Floating-point operands, standard-library ranges and containers, arrays, pointers, callables, wrappers outside the domain, unavailable or throwing user-defined equality, and zero arguments are compile-time rejections. Admitted calls are `constexpr`, `noexcept`, non-mutating, and non-allocating.
- **Deprecated Synonyms:** distinct predicate, Clojure distinct-question
- **Related:** GeneralEquality, Equal, StableEquality, SequentialEquality, AggregateEqualityBoundary, CompileTimeFailure
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_distinct(1)` is true; `is_distinct(1, 1)` is false; `is_distinct(1, 2, 1)` is false at the repeated `1`; `is_distinct(1, 1L)` is false under safe widening; `is_distinct(1, vector<int, 2>(1))` is true because a scalar and collection are distinct incompatible families.

### NotEqual
- **Definition:** The canonical named general-inequality free function; the negation counterpart of `Equal`, mapped conceptually to Clojure's `not=`. Its C++ free-function spelling is `not_equal`. It implements the negation of GeneralEquality over the same supported stable-equality domain and in the same three arities as `Equal`: a unary form that returns false for a single domain-admitted operand, a binary form that holds exactly when the two operands do not compare equal, and a variadic form that holds exactly when at least one adjacent operand pair does not compare equal, evaluated left to right and short-circuited at the first unequal pair, with every adjacent pair and the unary operand individually compile-time gated. It is a named free-function operation distinct from the native `!=` operators, `constexpr`, `noexcept`, non-mutating, and non-allocating.
- **Deprecated Synonyms:** `not=`, inequality function, Clojure not-equals
- **Related:** Equal, GeneralEquality, SequentialEquality, NumericEquality, StableEqualityComparable, NothrowEqualityComparable, CompileTimeFailure
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `not_equal(1, 2)` is true; `not_equal(1, 1)` is false; `not_equal(1)` is false as the unary arity; `not_equal(1, 2, 1)` is true at the first unequal adjacent pair; `not_equal(vector<int, 4>(1, 2, 3), Range<int>{0, 3, 1})` is true because the first element pair differs; `not_equal(1.0, 1.0)` fails at compile time under the floating-point rule.

### NumericEquality
- **Definition:** Equality governed by the operation's numeric policy for supported numeric values, including representability. No cross-type unification beyond the value-preserving implicit conversion admitted by Equal is permitted: a pair whose numeric types are related by a safe widening compares in the wider type, while any other cross-type numeric comparison requires an explicit caller-performed conversion under NumericPolicy and any sign-crossing pair is rejected.
- **Deprecated Synonyms:** numeric value equality, numeric comparison
- **Related:** GeneralEquality, StableEquality, NumericPolicy
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `equal(1, 1L)` compares through the safe `int` to `long` widening; `equal(1, 1U)` is rejected because the signed/unsigned crossing is not value-preserving; other cross-type numeric comparisons require an explicit caller-performed conversion under CheckedConversion or ExactConversion.

### SemanticPredicateName
- **Definition:** A predicate name chosen to communicate the semantic question it answers, rather than exposing an access operation or an ambiguous truthy convention.
- **Deprecated Synonyms:** predicate naming policy, semantic predicate naming
- **Related:** CapabilityPredicate, StatePredicate, VerbPredicate, IsPredicatePrefix, CanPredicatePrefix, HasPredicatePrefix, ValidPredicatePrefix
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_empty`, `contains`, `fits_into`, `has_first`, and `has_next` use names that identify their semantic questions.

### CapabilityPredicate
- **Definition:** A non-throwing, non-allocating predicate that reports whether an operation's required capability or completion condition holds for its inputs.
- **Deprecated Synonyms:** capability check, operation precondition predicate
- **Related:** PreflightPredicate, SemanticPredicateName, FullState
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_add`, `can_assoc`, `fits_into`, `has_first`, and `has_next` are capability predicates when their contracts govern corresponding operations.

### IsPredicatePrefix
- **Definition:** The canonical `is_` prefix for a state or adjectival predicate derived from a Clojure question-mark function.
- **Deprecated Synonyms:** `is_` predicate, state predicate prefix
- **Related:** StatePredicate, SemanticPredicateName
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `empty?` maps to `is_empty`, and `zero?` maps to `is_zero`.

### CanPredicatePrefix
- **Definition:** The canonical `can_` prefix for a capability or feasibility predicate that asks whether an operation can complete under its documented conditions.
- **Deprecated Synonyms:** `can_` predicate, capability predicate prefix
- **Related:** CapabilityPredicate, PreflightPredicate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_add` and `can_assoc` express operation-specific completion capability.

### HasFirst
- **Definition:** The preflight predicate for whether an input admitted by `first` has a first result. For a supported `Vector`, `Map`, `Set`, `Queue`, or `String`, it returns true exactly when the collection has at least one logical element. For a producer admitted by `first`, it observes only what is needed to determine whether a first element exists, without exact counting or materialization; producer callbacks may run under the same first-element observation rules as `first`, while a zero observation cap invokes no callbacks. For `MapEntry`, it returns true because `first(MapEntry)` returns the entry's key. It also admits `std::pair` when both members satisfy `NothrowProjectionMember`, and `std::tuple` when it has at least one element and all members satisfy `NothrowProjectionMember`. Unsupported values are rejected at compile time. The operation preserves input value-owned state, is `constexpr`, non-allocating, non-throwing, and part of the current public API.
- **Deprecated Synonyms:** None
- **Related:** First, IsEmpty, MapEntry, SequenceableCollection, Producer, LogicalTraversalOrder, PreflightPredicate, HasPredicatePrefix, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_first(vector<int, 0>())` and `has_first(repeat(0, 7))` are false; `has_first(repeat(1, 7))` is true even when its first element is the default value; `has_first(map_entry(1, 100))` is true.

### HasSecond
- **Definition:** The preflight predicate for whether `second(argument)` has a fixed-arity or sequenceable second result. For a collection, it returns true when `count(argument) >= 2`. For a producer, it derives the existing second/next-tail result and reports whether that tail has a first observable result. For `MapEntry`, it returns true because `second(MapEntry)` returns the stored value. It admits `std::pair` when both members satisfy `NothrowProjectionMember`, and `std::tuple` when it has at least two elements and all members satisfy `NothrowProjectionMember`. Empty tuples, tuples smaller than two elements, unsupported member types, and unsupported cljonic domains are rejected at compile time with targeted diagnostics. The operation is `constexpr` where underlying operations support constant evaluation and is non-allocating, non-throwing, non-mutating, and without RTTI.
- **Deprecated Synonyms:** None
- **Related:** Second, First, Next, HasFirst, MapEntry, SequenceableCollection, Producer, LogicalTraversalOrder, NothrowProjectionMember, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_second(vector<int, 4>{10, 20})` is true; `has_second(vector<int, 4>{10})` is false; `has_second(map_entry(1, 100))` is true; `has_second(pair(10, 20))` is true; `has_second(tuple(10, 20, 30))` is true.

### HasFfirst
- **Definition:** The preflight predicate for whether both successive calls to the `First` free-function API in `ffirst(argument)` have an observable result. It is defined only when the argument and its first result are admitted by `First`. It returns false when the argument has no first observable value or when that value has no first observable value; a typed default returned by `First` for absence does not count as an observed value. For collections, it checks presence and obtains the first value within one first-access observation. For producers, it observes the outer producer once, then checks the observed value under `HasFirst`; it does not separately traverse the outer producer to retrieve that value. A `MapEntry` always has an outer first result (its key), whose own presence is checked when it is admitted by `First`. Producer callbacks and zero-observation-limit behavior follow `First` and `HasFirst`; the operation performs no exact-count traversal or materialization. `Map` and `Set` retain their unordered `LogicalTraversalOrder` semantics. Unsupported arguments or intermediate values are rejected at compile time. The operation preserves input value-owned state, is `constexpr` when underlying observations support constant evaluation, non-allocating, non-throwing, non-mutating, and part of the current public API.
- **Deprecated Synonyms:** None
- **Related:** Ffirst, First, HasFirst, MapEntry, SequenceableCollection, Producer, LogicalTraversalOrder, PreflightPredicate, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_ffirst(vector(vector(1)))` is true; `has_ffirst(vector(Vector<int, 0>{}))` is false; a `MapEntry` whose key is a nonempty collection has `has_ffirst` true.

### HasNext
- **Definition:** The preflight predicate for the lazy logical tail produced by `next`. For a supported collection, it reports whether `drop(1, collection)` has an observable element and MAY use count greater than one without constructing the tail. For an admitted producer, it constructs `next(producer)` and checks only for its first observable element under the bounded observation policy, without counting the whole result. Callback-backed sources follow next and first-element observation timing. `has_rest` is an exact forwarding alias. Unsupported values are rejected at compile time. The operation preserves input value-owned state and is `constexpr`, non-allocating, and non-throwing.
- **Deprecated Synonyms:** None
- **Related:** Next, Rest, Count, SequenceableCollection, LogicalTraversalOrder, PreflightPredicate, HasPredicatePrefix, StatePredicate, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_next(vector(1, 2))` and `has_next(repeat(2, 7))` are true; `has_next(queue(1))`, `has_next(repeat(1, 7))`, and `has_next(vector<int, 0>())` are false; a nonempty `Cycle` remains observable after `next`.

### HasRest
- **Definition:** An exact free-function alias for `HasNext`. For every collection or producer admitted by the capability-based `has_next` domain, `has_rest(value)` returns the same boolean and forwards to the same preflight, preserving callback timing/effects, input state, and compile-time rejection behavior.
- **Deprecated Synonyms:** None
- **Related:** HasNext, Next, Rest, PreflightPredicate, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_rest(vector(1, 2)) == has_next(vector(1, 2))`; `has_rest(repeat(1, 7)) == has_next(repeat(1, 7))`.

### HasPredicatePrefix
- **Definition:** The canonical `has_` prefix for a presence or possession predicate, including key or member presence where that domain applies.
- **Deprecated Synonyms:** `has_` predicate, presence predicate prefix
- **Related:** CapabilityPredicate, Associative
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `has_first` checks first-element presence, while `has_next` and its exact alias `has_rest` check for an element after the first; a `has_` lookup predicate may report key presence without performing a default-returning lookup.

### ValidPredicatePrefix
- **Definition:** The canonical `valid_` prefix for a predicate that determines whether an input belongs to an operation's valid domain before access or conversion.
- **Deprecated Synonyms:** `valid_` predicate, validity predicate prefix
- **Related:** CapabilityPredicate, PreflightPredicate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `contains(xs, i)` determines whether an index can produce a valid indexed access.

### KeywordEnumNameEntry
- **Definition:** A bounded debug-formatting entry associating an application-defined scoped enumeration value with a bounded ASCII display name.
- **Deprecated Synonyms:** keyword enum entry, enum-name entry
- **Related:** KeywordEnumNameMap, MapEntry, OwningValue
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** An entry can associate `Status::pending` with the display name `pending`, emitted as `:pending` during debug formatting.

### KeywordEnumNameMap
- **Definition:** A bounded debug-formatting mapping for one application-defined scoped enumeration type, containing a bounded collection of KeywordEnumNameEntry values and a bounded ASCII display name for the enum type.
- **Deprecated Synonyms:** keyword-to-enum map, enum name map
- **Related:** KeywordEnumNameEntry, KeywordEnumNameContext, Map, Lookup
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `KeywordEnumNameMap<Status, 3, 16>` supplies bounded display names for selected Status values and the enum type; `make_keyword_enum_name_map` provides a convenience construction path.

### KeywordEnumNameContext
- **Definition:** An explicit debug-formatting context that bundles zero or more KeywordEnumNameMap values for reuse with `fits_print` and `print_to`, without dynamic storage, type erasure, or hidden global state.
- **Deprecated Synonyms:** enum-name mapping context, keyword mapping context
- **Related:** KeywordEnumNameEntry, KeywordEnumNameMap, KeywordEnumNameMapping, NoHiddenGlobalInitialization
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A caller supplies a context containing enum display-name maps to `fits_print` and `print_to` rather than relying on a library-managed global registry.

### KeywordEnumNameMapping
- **Definition:** Bounded enum-to-display-name selection for debug formatting using explicitly supplied KeywordEnumNameMap values or a KeywordEnumNameContext. A mapped value is emitted with a leading `:`; an unmapped value uses `EnumTypeName(value)` or its underlying numeric value. Without a supplied mapping, enum values use their underlying numeric representation. This is not keyword parsing.
- **Deprecated Synonyms:** keyword enum mapping, enum-name mapping
- **Related:** KeywordEnumNameEntry, KeywordEnumNameMap, KeywordEnumNameContext, Parsing
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A mapped `Status::pending` formats as `:pending`; an unmapped value formats as `Status(7)` or `7` under the documented fallback policy.

### Atom
- **Definition:** A bounded single-threaded `Atom<T>` providing an explicit mutable reference to one cljonic value in automatic or static storage. The `atom(value)` factory constructs it with one admissible initial value. Its binding contract defines `deref` to read the current value, `reset` to replace it with a value assignable to `T`, and `swap` to invoke an update function synchronously exactly once and store its result assignable to `T`, without retry or compare-and-set semantics. Atom mutation is an explicitly authorized effect under `REQ-VAL-009`, not ordinary collection mutation or hidden library state; the stored value retains its ordinary value semantics. Atom provides no thread-safety or concurrent-mutation guarantee.
- **Deprecated Synonyms:** explicit state reference
- **Related:** SingleThreadedExecutionModel, NoHiddenGlobalInitialization
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** Under the required contract, `reset(atom, replacement)` explicitly changes the referenced value, while `swap(atom, update)` evaluates the update exactly once rather than retrying it.

### CopyableElement
- **Definition:** A user-defined type admissible to a cljonic storage boundary when it is default-initializable and copyable, without requiring the copy operations to be non-throwing. This is the broader storage-admission gate that underpins the stricter non-throwing form used by bounded collections.
- **Deprecated Synonyms:** copyable collection element, default-initializable copyable type
- **Related:** NothrowCollectionElement, CopyOnModifyCollection, NoExceptionConstraint
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `CopyableElement<int>` is satisfied, and a user-defined type with a throwing copy constructor does not satisfy the stricter `NothrowCollectionElement` rule even if it remains copyable.

### NothrowCollectionElement
- **Definition:** A user-defined type admissible for storage in a cljonic collection because its default construction, copy construction, copy assignment, and destruction are all non-throwing. This storage-admission capability is independent of equality, ordering, hashing, parsing, traversal, and other operation-specific capabilities.
- **Deprecated Synonyms:** nothrow collection element, non-throwing collection element
- **Related:** CopyOnModifyCollection, NoExceptionConstraint, StaticInspectableStorage, AggregateLikeStruct, CopyableElement, NothrowStableEqualityComparable, NothrowElementConstruction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A `Vector<T, N>`, `Set<T, N>`, or `Queue<T, N>` element, and a `Map<K, V, N>` key or value, must satisfy `NothrowCollectionElement` before storage admission.

### NothrowProjectionMember
- **Definition:** A pair or tuple member admissible for fixed-arity `first` and `second` projection because copy construction, move construction, copy assignment, move assignment, and destruction are non-throwing. This is projection-lifetime admission rather than collection-storage admission, so explicitly constructible values such as TakeProducer and DropProducer can be projected without requiring default construction.
- **Deprecated Synonyms:** nothrow pair member, nothrow tuple member
- **Related:** First, Second, TakeProducer, DropProducer, NothrowCollectionElement
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `NothrowProjectionMember<int>` is satisfied; `TakeProducer<int, Vector<int, 4>>` is satisfied when its copy and move lifetime operations are non-throwing; a pair or tuple member with throwing copy or move lifetime operations is rejected.

### CopyOnModifyCollection
- **Definition:** A fixed-capacity value type backed by statically inspectable storage that returns a modified copy instead of mutating in place. Its observable contract is PersistentValueSemantics for a PersistentValue; Module 1 realizes updates through DeepCopyUpdate without structural sharing. In this repo, Vector, Map, Set, Queue, and String follow this model.
- **Deprecated Synonyms:** Copy-on-Modify Collection, bounded immutable collection, fixed-capacity collection, array-backed collection, deep copy on write, deep copying on write
- **Related:** PersistentValueSemantics, DeepCopyUpdate, StaticInspectableStorage, Vector, Map, Set, Queue, String, SentinelBasedAccess
- **Usage:** Specification and implementation
- **Examples:** `auto xs = vector<int, 4>(1, 2, 3); auto ys = conj(xs, 4);`

### SentinelBasedAccess
- **Definition:** The access model where missing or invalid lookup returns a default sentinel value such as `T{}` or `char{}` instead of raising an error or returning an explicit status object.
- **Deprecated Synonyms:** Sentinel-Based Access, sentinel access, sentinel return, default-value access
- **Related:** CopyOnModifyCollection, DefaultElement, ProbeFirstAccess
- **Usage:** Specification and implementation
- **Examples:** `auto value = get(m, key);` and callers use `contains(m, key)` or `contains(xs, i)` before relying on the result.

### DefaultElement
- **Definition:** The default-initialized element value returned when a collection access cannot produce a valid logical element. `DefaultElement` names the returned value itself, while `SentinelBasedAccess` names the broader access model.
- **Deprecated Synonyms:** default element, collection default element
- **Related:** SentinelBasedAccess, ProbeFirstAccess, CopyOnModifyCollection
- **Usage:** Architecture, specification, implementation, tests, documentation, and user guidance
- **Examples:** `get(xs, 99)` returns the collection's `DefaultElement` when index `99` is invalid; `first(xs)` returns the `DefaultElement` when `xs` is empty.

### ProbeFirstAccess
- **Definition:** The calling discipline used when a caller needs to distinguish absence or invalidity from a valid default-valued element: first ask a presence or index-validity question, then use the successful probe to establish that access returns a valid element. Callers may use documented default-returning access directly when that distinction is unnecessary.
- **Deprecated Synonyms:** Probe-First Access, guard-before-get, presence check
- **Related:** SentinelBasedAccess, DefaultElement, CopyOnModifyCollection
- **Usage:** Specification and implementation
- **Examples:** `if (contains(m, key)) { auto value = get(m, key); }`

### Vector
- **Definition:** The cljonic fixed-capacity sequential collection type for ordered element storage with immutable copy-on-modify updates. Use the lowercase `vector(...)`, `vector<T>(...)`, or `vector<T, Capacity>(...)` factory as the idiomatic way to create vectors at runtime or compile time. The public `Vector<T, Capacity>` type and its existing constructors remain supported, including direct construction from external C++ ranges and views. The idiomatic `peek` and `pop` free functions provide stack-style access to the last logical element.
- **Deprecated Synonyms:** vector collection, bounded vector, fixed-capacity vector
- **Related:** CopyOnModifyCollection, String, CapacityConstruction, Indexed, LogicalTraversalOrder, ConstRangeTraversal, ReadOnlyInteropAccessor, VectorFactory
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `auto v = vector<int, 4>(1, 2);` creates a vector with spare capacity; `peek(v)` returns `2`, and `pop(v)` returns a copy containing `1`.

### VectorFactory
- **Definition:** The lowercase `vector` free-function family that is the idiomatic way to create a `Vector` at runtime or compile time from individual element arguments. `vector(first, rest...)` deduces the element type from the unqualified first argument and the capacity from the argument count; `vector<T>(...)` names the element type; `vector<T>()` creates an empty `Vector<T, 0>`; `vector<T, Capacity>(...)` names the capacity, which bounds the argument count and permits an empty or spare-capacity result. Every argument constructs the element safely without throwing, and the factory never allocates. It constructs individual elements and is not a range materializer.
- **Deprecated Synonyms:** vector maker, make_vector
- **Related:** Vector, EnclosureConstruction, SameTypeArgumentIsOneElement, SourceConstruction, CapacityConstruction, NothrowElementConstruction, CollectionMaximumElementCount
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `vector(1, 2, 3)` creates a `Vector<int, 3>`; `vector<int, 4>()` creates an empty `Vector<int, 4>`.

### Map
- **Definition:** The cljonic fixed-capacity associative collection type mapping unique, stably comparable keys to mapped values using flat bounded array-backed storage and bounded linear scans with immutable copy-on-modify updates. Key lookup through `operator()` or `get` returns the mapped value `V`; `MapEntry<K, V>` is a separate key-value pair representation used for entry construction and traversal. Both keys and values satisfy the `NothrowCollectionElement` storage contract at template admission. Use the lowercase `hash_map(k1, v1, ...)`, `hash_map<K, V>(...)`, or `hash_map<K, V, Capacity>(...)` factory, which takes alternating keys and values, as the idiomatic way to create maps at runtime or compile time. The public `Map<K, V, Capacity>` type and its existing constructors remain supported, including entry construction and direct construction from external C++ ranges and views.
- **Deprecated Synonyms:** bounded map, fixed-capacity map, associative map
- **Related:** MapEntry, Associative, Lookup, Contains, LinearScan, SwapAndRemove, CopyOnModifyCollection, LogicalTraversalOrder, ConstRangeTraversal, ReadOnlyInteropAccessor, HashMapFactory
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `hash_map(1, 10, 2, 20)` creates a `Map<int, int, 2>`, and a later duplicate key replaces the earlier value; `hash_map<int, int, 4>()` creates an empty `Map<int, int, 4>`. `Map<int, String<16>, 4>{}` creates a bounded associative collection supporting `assoc`, `dissoc`, `contains`, `get`, and callable lookup `m(k)`; a missing key returns `String<16>{}` or a supplied fallback. `Map{MapEntry{1, 10}, MapEntry{2, 20}}` deduces `Map<int, int, 2>` and folds `assoc` over each entry in argument order; every argument must be exactly `MapEntry<int, int>`, and at least one argument is required (use `Map<int, int, N>{}` for the empty case).

### HashMapFactory
- **Definition:** The lowercase `hash_map` free-function family that is the idiomatic way to create a `Map` at runtime or compile time from alternating key and value arguments. `hash_map(k1, v1, ...)` deduces the key and value types from the unqualified first key and first value and the capacity from the pair count; `hash_map<K, V>(...)` names the key and value types; `hash_map<K, V, Capacity>(...)` names the capacity, which bounds the pair count and permits an empty or spare-capacity result. An empty call requires explicit key type, value type, and capacity, and an odd argument count is rejected at compile time. Every key and value constructs its declared type safely without throwing, pairs are associated in argument order so a later duplicate key replaces the earlier value, and the factory never allocates.
- **Deprecated Synonyms:** map maker, make_map
- **Related:** Map, MapEntry, Assoc, SourceConstruction, NothrowElementConstruction, CollectionMaximumElementCount, VectorFactory, HashSetFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `hash_map(1, 10, 2, 20)` creates a `Map<int, int, 2>`; `hash_map(1, 10, 1, 20)` maps `1` to `20`; `hash_map<int, int, 4>()` creates an empty `Map<int, int, 4>`.

### HashSetFactory
- **Definition:** The lowercase `hash_set` free-function family that is the idiomatic way to create a `Set` at runtime or compile time from individual element arguments. `hash_set(first, rest...)` deduces the element type from the unqualified first argument and the capacity from the argument count; `hash_set<T>(...)` names the element type; `hash_set<T, Capacity>(...)` names the capacity, which bounds the argument count and permits an empty or spare-capacity result. An untyped empty call is rejected at compile time because the element type cannot be deduced. Every argument constructs the element type safely without throwing, runtime duplicate elements deduplicate following Set construction semantics while the deduced capacity equals the argument count, constant-evaluated duplicate construction remains rejected by the Set compile-time rule the factory inherits, and the factory never allocates. It constructs individual elements and is not a range materializer; direct construction from external C++ ranges and views stays with the `Set` type.
- **Deprecated Synonyms:** set maker, make_set
- **Related:** Set, Conj, Contains, SourceConstruction, NothrowElementConstruction, NothrowStableEqualityComparable, CollectionMaximumElementCount, VectorFactory, HashMapFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `hash_set(1, 2, 3)` creates a `Set<int, 3>`; `hash_set(1, 2, 2)` creates a `Set<int, 3>` whose logical count is 2 because runtime duplicates deduplicate; `hash_set<int, 4>()` creates an empty `Set<int, 4>`.

### MapEntryFactory
- **Definition:** The lowercase `map_entry` free-function family that is the idiomatic way to create a `MapEntry` at runtime or compile time from exactly one key and one value. `map_entry(key, value)` deduces the key and value types from the unqualified argument types; `map_entry<K, V>(key, value)` names the key and value types. It constructs a fixed key/value pair, so it has no capacity parameter and no spare-capacity form; a call with arity other than two is rejected at compile time. Every key and value constructs its declared type safely without throwing, and the factory never allocates. It duplicates no collection behavior: the result is exactly the value the equivalent `MapEntry` constructor produces.
- **Deprecated Synonyms:** map entry maker, make_map_entry
- **Related:** MapEntry, Map, HashMapFactory, VectorFactory, NothrowElementConstruction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `map_entry(1, 10)` creates a `MapEntry<int, int>`; `map_entry<long, long>(1, 10)` creates a `MapEntry<long, long>`.

### Set
- **Definition:** The cljonic fixed-capacity unordered collection type storing unique elements using flat bounded array-backed storage and bounded linear scans with immutable copy-on-modify updates. Use the lowercase `hash_set(first, rest...)`, `hash_set<T>(...)`, or `hash_set<T, Capacity>(...)` factory, which takes individual elements, as the idiomatic way to create sets at runtime or compile time. The public `Set<T, Capacity>` type and its existing constructors remain supported, including direct construction from external C++ ranges and views.
- **Deprecated Synonyms:** bounded set, fixed-capacity set, unique element collection
- **Related:** StableEquality, Contains, LinearScan, SwapAndRemove, CopyOnModifyCollection, LogicalTraversalOrder, ConstRangeTraversal, ReadOnlyInteropAccessor, HashSetFactory
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `Set<int, 4>{1, 2, 3}` creates a bounded set supporting `conj`, `disj`, `contains`, `get`, and callable lookup `s(v)`; `hash_set(1, 2, 3)` creates the same value through the factory idiom.

### Queue
- **Definition:** The cljonic fixed-capacity FIFO sequential collection type supporting insertion at the rear, removal at the front, peek/pop observation, and const logical traversal with immutable copy-on-modify updates. Queue interoperability is provided by `begin()`/`end()` in FIFO order; Queue does not provide a contiguous `view` because circular storage may wrap. Use the lowercase `queue(e1, ...)`, `queue<T>(...)`, or `queue<T, Capacity>(...)` factory, which takes individual elements, as the idiomatic way to create queues at runtime or compile time. The public `Queue<T, Capacity>` type and its existing constructors remain supported, including direct construction from external C++ ranges and views.
- **Deprecated Synonyms:** bounded queue, fixed-capacity queue, FIFO queue
- **Related:** Sequence, CopyOnModifyCollection, Traversal, ConstRangeTraversal, LogicalTraversalOrder, ContiguousStorage, ReadOnlyInteropAccessor, QueueFactory
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `Queue<int, 4>{}` creates a bounded FIFO queue supporting `conj` (enqueue at rear), `peek` (front observation), and `pop` (removal from front); `can_conj(q, x)` reports whether another value fits, and `conj()` on a full queue returns an unchanged copy. `Queue{10, 20, 30}` deduces `Queue<int, 3>` and folds `conj` over each argument in argument order, establishing FIFO order matching argument order. `begin()`/`end()` preserve that order after physical storage wraps.

### QueueFactory
- **Definition:** The lowercase `queue` free-function family that is the idiomatic way to create a `Queue` at runtime or compile time from individual element arguments. `queue(first, rest...)` deduces the element type from the unqualified first argument and the capacity from the argument count; `queue<T>(...)` names the element type; `queue<T, Capacity>(...)` names the capacity, which bounds the argument count and permits an empty or spare-capacity result. `queue<T>()` returns an empty `Queue<T, 0>`, following the vector typed empty construction principle. An untyped empty call is rejected at compile time because the element type cannot be deduced. Every argument constructs the element type safely without throwing, arguments are associated in argument order so the first argument becomes the queue front, a sole cljonic collection or producer argument is accepted as one element rather than materialized, and the factory never allocates. It constructs individual elements and is not a range materializer; direct construction from external C++ ranges and views stays with the `Queue` type.
- **Deprecated Synonyms:** queue maker, make_queue
- **Related:** Queue, Conj, Peek, Pop, SourceConstruction, NothrowElementConstruction, CollectionMaximumElementCount, VectorFactory, HashMapFactory, HashSetFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `queue(10, 20, 30)` creates a `Queue<int, 3>` whose front is `10`; `queue<int>()` creates an empty `Queue<int, 0>`; `queue<int, 4>(10, 20)` creates a `Queue<int, 4>` with room for later `conj` operations.

### String
- **Definition:** The cljonic fixed-capacity array-backed collection type with ordered ASCII byte storage (range `0x01`–`0x7F`) and an uncounted null terminator immediately following its content. Use the lowercase `string("Hi")`, `string<Capacity>(...)`, or `string<Capacity>()` factory, which takes text sources, as the idiomatic way to create strings at runtime or compile time. The public `String<Capacity>` type and its existing constructors remain supported, including direct construction from external C++ ranges and views.
- **Deprecated Synonyms:** bounded string, fixed-capacity string, cljonic string
- **Related:** CopyOnModifyCollection, Capacity, Sequence, BoundedStorage, Indexed, CallableLookup, LogicalTraversalOrder, ConstRangeTraversal, ReadOnlyInteropAccessor, Regex, StringFactory
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `String<32>{"hello"}` or capacity-inferred `String{"hello"}` stores valid ASCII bytes with a terminating null outside the counted content length. A fixed-extent `std::span<const char, N>` can use `String{span}` to deduce `String<N>`, while a dynamic-extent span uses an explicit destination capacity and bounded-prefix construction. `s(2)` and `get(s, 2)` return the byte at content index two; invalid indices return `char{}` or a supplied fallback, while `contains(s, index)` distinguishes valid content indices from the terminator and out-of-range indices.

### StringFactory
- **Definition:** The lowercase `string` free-function family that is the idiomatic way to create a `String` at runtime or compile time from text sources. `string("Hi")` deduces the capacity from the string literal's content length, excluding the automatic null terminator; `string<Capacity>(...)` names the capacity, bounds the imported content, and permits an empty result, including zero capacity. An untyped empty call is rejected at compile time because no capacity can be deduced and String has no element-type parameter to supply. Explicit-capacity calls import `std::string_view` and non-cljonic char range/view sources following the String source-construction contracts, with bounded-prefix copying for dynamic extents and compile-time rejection for oversized static extents; byte validity follows the existing String contracts with runtime replacement and constant-evaluation rejection of invalid bytes. There is no variadic individual-character form: String preserves its own text-import construction semantics. The factory never allocates, and direct construction from external C++ ranges and views stays with the `String` type.
- **Deprecated Synonyms:** string maker, make_string
- **Related:** String, Capacity, SourceConstruction, NothrowElementConstruction, CollectionMaximumElementCount, VectorFactory, HashMapFactory, HashSetFactory, QueueFactory
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `string("Hi")` creates a `String<2>`; `string<8>()` creates an empty `String<8>`; `string<16>(std::string_view{"from view"})` creates a `String<16>` importing the view's bytes.

### Regex
- **Definition:** The root-namespace `cljonic::Regex<N>` bounded pattern value, whose capacity `N` measures pattern bytes excluding the terminator. Literal construction parses and validates the pattern during constant evaluation and may infer capacity from the literal's content length. Runtime `cljonic::core::re_pattern` construction from `String<N>` returns a tagged checked result: success contains a `Regex<N>` with the input string's capacity; an invalid pattern produces the failure state, not a sentinel Regex claiming validity. Regex and its required companion values `RegexMatcher`, `RegexMatch`, and `RegexGroup` are self-contained, immutable, bounded root-namespace values without allocation or exceptions. This records the required domain contract, not implementation readiness or additional matcher/group APIs.
- **Deprecated Synonyms:** bounded regex value
- **Related:** String, OwningValue, CheckedFailureResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** The required literal form `cljonic::Regex{"^[A-Z]+$"}` validates at compile time; invalid runtime pattern construction returns the documented checked failure state.

### RegexGroup
- **Definition:** The root-namespace `cljonic::RegexGroup` public regex value type representing one capture group within a successful pattern match, identified by its group index. It is self-contained, immutable, bounded, and lives in the root `cljonic` namespace. It is approved-but-unimplemented: its lifecycle status is DeferredStatus until its behavioral specification, tests, and implementation are separately propagated.
- **Deprecated Synonyms:** regex_group, regex capture group value
- **Related:** Regex, RegexMatch, RegexMatcher, String, LifecycleClassification, DeferredStatus
- **Usage:** Requirements, architecture, specifications, and documentation
- **Examples:** `RegexGroup` is named by `REQ-VAL-018` as one of the public cljonic regex value types; no supported construction or observation exists today.

### RegexMatch
- **Definition:** The root-namespace `cljonic::RegexMatch` public regex value type representing one successful pattern match: the matched extent together with its capture groups. It is self-contained, immutable, bounded, and lives in the root `cljonic` namespace. It is approved-but-unimplemented: its lifecycle status is DeferredStatus until its behavioral specification, tests, and implementation are separately propagated.
- **Deprecated Synonyms:** regex_match, regex match value
- **Related:** Regex, RegexMatcher, RegexGroup, String, LifecycleClassification, DeferredStatus
- **Usage:** Requirements, architecture, specifications, and documentation
- **Examples:** `RegexMatch` is named by `REQ-VAL-018` as one of the public cljonic regex value types; no supported construction or observation exists today.

### RegexMatcher
- **Definition:** The root-namespace `cljonic::RegexMatcher` public regex value type pairing a bounded pattern value with the bounded input it searches, and yielding RegexMatch results. It is self-contained, immutable, bounded, and lives in the root `cljonic` namespace. It is approved-but-unimplemented: its lifecycle status is DeferredStatus until its behavioral specification, tests, and implementation are separately propagated.
- **Deprecated Synonyms:** regex_matcher, regex matcher value
- **Related:** Regex, RegexMatch, RegexGroup, String, LifecycleClassification, DeferredStatus
- **Usage:** Requirements, architecture, specifications, and documentation
- **Examples:** `RegexMatcher` is named by `REQ-VAL-018` as one of the public cljonic regex value types; no supported construction exists today.

### SwapAndRemove
- **Definition:** An $O(1)$ removal strategy for unsorted collections (`Map` and `Set`) where the target element or key-value entry is overwritten by the last active stored element before decrementing the count.
- **Deprecated Synonyms:** swap and remove, swap-with-back, unordered removal
- **Related:** Map, Set, ContiguousStorage, Dissoc, Disj
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** Calling `disj(set, val)` or `dissoc(map, key)` copies the final element into the vacated slot and decrements the collection count without preserving internal traversal order.

### ContiguousStorage
- **Definition:** Flat bounded array-backed internal storage (`std::array`-like) holding collection elements or key-value entries without indirection or node allocation. ContiguousStorage describes the physical backing storage; it does not by itself guarantee that a collection's complete active logical range is physically contiguous or representable by one standard view.
- **Deprecated Synonyms:** flat storage, contiguous array storage, inline array buffer
- **Related:** BoundedStorage, Capacity, StaticInspectableStorage, ContiguousConstView
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `std::array<MapEntry<K, V>, N>` and `std::array<T, N>` provide flat bounded backing storage; a circular queue may store its active logical range across two physical segments.

### CallableLookup
- **Definition:** Invocation of a collection instance via `operator()` providing concise read-only lookup with an optional fallback argument that defaults to the collection's default lookup result, behaviorally equivalent to `get`. CallableLookup mirrors Clojure's `IFn` invocability for `Vector`, `Map`, `Set`, and `String`, and it also makes a collection an ordinary callback candidate for higher-order free functions when the collection's concrete lookup signature and result match the callback contract. Admission remains governed by the consuming operation's parameter-conversion, arity, copy, invocation, result, purity, no-throw, and no-allocation rules. A producer's bounded-observation predicate does not grant CallableLookup: `Range` is a producer, not an `Indexed` collection or `IFn` value, so it exposes no callable `operator()`.
- **Deprecated Synonyms:** callable collection, functional lookup syntax, operator() lookup, IFn
- **Related:** SentinelBasedAccess, DefaultElement, Indexed, Lookup
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `xs(2)` on a Vector, `m(key)` on a Map, `s(val)` on a Set, and `text(2)` on a String invoke callable lookup without mutating the collection; each uses the default fallback and is behaviorally equivalent to `get` without an explicit fallback. `Range<int>{0, 5}` has no such callable form.

### LinearScan
- **Definition:** A bounded $O(N)$ sequential search over the active stored elements or key-value entries of a collection whose lookup or membership contract requires linear search, currently `Map` and `Set`. LinearScan does not require every collection's logical traversal range to be physically contiguous and does not describe the general `ConstRangeTraversal` mechanism.
- **Deprecated Synonyms:** linear search, sequential scan, bounded scan
- **Related:** Map, Set, ContiguousStorage, Contains, StableEquality, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `contains(m, key)` performs a linear scan over active map entries matching key equality.

### Conj
- **Definition:** The primitive collection free function that returns a new collection with element(s) added according to the target collection's type conventions (end of a `Vector` or `String`, rear of a `Queue`, membership insertion for a `Set`, entry association for a `Map`). `String` owns and applies its character-validity policy. `Set` and `Map` handle a duplicate element or key by ignoring it or replacing its value; sequence-like collections append when capacity remains. The zero-value form `conj(coll)` returns an unchanged copy, matching Clojure's `(conj coll)`; the one-value form adds a single element; the variadic form takes two or more values and applies them left to right, each value following the same per-collection policy. A value that cannot be added because the accumulator is full leaves the accumulator unchanged without throwing, allocating, or mutating the source — for the variadic form this skips only the offending value and the remaining values still apply.
- **Deprecated Synonyms:** conjoin, insert element
- **Related:** CopyOnModifyCollection, CanConj, PreflightPredicate, ConjableCollection, Vector, Set, Map, Queue, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `conj(xs, 4)` appends 4 to a Vector; `conj(s, 4)` adds 4 to a Set if not already present; `conj(q, 4)` enqueues 4 at the rear; `conj(m, MapEntry<int, int>{1, 100})` associates key 1 with value 100; `conj(text, '!')` appends a character to a String; `conj(xs)` returns an unchanged copy of the Vector; `conj(xs, 4, 5)` folds two values into a new Vector left to right.

### Assoc
- **Definition:** The primitive `Associative` free function that returns a new collection with the supplied key-value association(s) added, replaced, or appended according to the collection's key-domain and capacity policy. Existing map keys, vector indexes, and string content indexes are replaced without increasing count; a vector or string key equal to logical count appends when capacity remains. The single-pair form takes one key and value; the variadic form takes two or more key-value pairs and applies them left to right, each pair following the same per-collection policy. Invalid keys and full-capacity append keys leave the accumulator unchanged without throwing, allocating, or mutating the source — for the variadic form this skips only the offending pair and the remaining pairs still apply. String validates associated characters using its own character-validity policy, which rejects invalid characters during constant evaluation and replaces them at runtime.
- **Deprecated Synonyms:** associate, map assoc
- **Related:** Associative, Lookup, Map, Vector, String, MapEntry, CanAssoc, Dissoc, CopyOnModifyCollection
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `assoc(m, key, val)` updates an existing value or inserts a new pair when capacity remains; `assoc(v, i, value)` replaces an existing index or appends at `count(v)`; `assoc(s, i, ch)` applies the same index policy while preserving the null terminator; `assoc(m, k₁, v₁, k₂, v₂)` folds two associations into a new map, the last value winning for a repeated key.

### AssocIn
- **Definition:** The copy-on-associate free function for exact `Map` and `Vector` shapes. `assoc_in(collection, path, value)` follows a bounded `Vector` path of Map keys or Vector indexes, updates the root level for a one-element path or the final nested level for a longer path through `assoc`, and creates a declared intermediate Map or Vector only for a missing intermediate Map key. It leaves the source unchanged and returns the root collection type.
- **Deprecated Synonyms:** nested assoc
- **Related:** Associative, Assoc, CanAssocIn, CopyOnModifyCollection, Map, Vector
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `assoc_in(root_map, vector("a","b"),42)`, `assoc_in(root_vector, vector(1,0),42)`

### GetIn
- **Definition:** The nested lookup free function for exact `Map`, `Vector`, `Set`, and `String` shapes. `get_in(root, path)` follows a bounded `Vector` path through successive levels and returns the default or supplied not-found value when a key, value, or index is missing or invalid. An empty path returns the unchanged root value.
- **Deprecated Synonyms:** nested get
- **Related:** Lookup, Indexed, Map, Set, Vector, String, SafeImplicitConversion
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `get_in(root_map, vector("name"))`, `get_in(root_vector, vector(1,0), -1)`, `get_in(root_set, vector(element))`

### Dissoc
- **Definition:** The primitive associative free function supported only for `Map`; zero keys return an unchanged copy, while one or more keys are removed left-to-right. Every key argument, in every variadic position, must satisfy SafeImplicitConversion to the Map's declared key type together with the operation-specific constraints. Present keys are removed via swap-and-remove; absent or repeated keys are no-ops.
- **Deprecated Synonyms:** disassociate, map remove, erase key
- **Related:** Map, Assoc, SwapAndRemove, CopyOnModifyCollection, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `dissoc(m)` returns an unchanged copy; `dissoc(m, key)` removes one key; `dissoc(m, key₁, key₂)` removes keys left-to-right. An absent or repeated key is a no-op. Each key must satisfy SafeImplicitConversion to the declared key type.

### Disj
- **Definition:** The primitive set free function that returns a new `Set` after removing zero or more specified elements via left-to-right swap-and-remove. Each value must satisfy SafeImplicitConversion to the Set's declared element type together with the operation-specific domain constraints; absent or repeated values are no-ops after any prior removal, and no values returns an unchanged copy.
- **Deprecated Synonyms:** disjoin, set remove, erase element
- **Related:** Set, Conj, SwapAndRemove, CopyOnModifyCollection, RejectionDiagnostic
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `disj(s, 1, 3, 1)` removes `1` and `3`; the repeated `1` is a no-op because it is already absent. `disj(s)` returns an unchanged copy.

### Count
- **Definition:** The free function that reports the count observation of a `SequenceableCollection` or `SequenceableProducer`. Collections return their exact stored logical element count. Finite Range returns the smaller of complete cardinality and its configured observation cap; other finite producers follow their specified count contracts. An unbounded producer returns its configured observable traversal cap, not its complete cardinality. Finite status alone does not establish complete observability.
- **Deprecated Synonyms:** element count function, count operation
- **Related:** SequenceableCollection, SequenceableProducer, CollectionMaximumElementCount, ProducerIteration
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `count(vector<int, 4>(1, 2))` and `count(Repeat{3U, 7})` return exact counts; `count(Repeat{7})` returns the `CollectionMaximumElementCount` observation cap.

### IsEmpty
- **Definition:** The non-throwing, non-allocating free-function predicate that returns `true` exactly when the `count(value)` observation is zero. It accepts `SequenceableCollection` and `SequenceableProducer` values and is not a member operation. For an unbounded producer, the count is the configured observation cap, not complete cardinality.
- **Deprecated Synonyms:** empty predicate, emptiness check
- **Related:** Collection, SequenceableCollection, SequenceableProducer, Count, FreeFunction, StatePredicate, SemanticPredicateName, RejectionDiagnostic, Empty, NotEmpty
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_empty(vector<int, 4>())` is true; `is_empty(vector<int, 4>(1))` is false; `is_empty(Range<int>{0, 3})` is false; a zero-step unbounded range has a nonzero observation count and is therefore not empty.

### Empty
- **Definition:** The `empty` free function whose result is an empty owning value of the same supported collection type as its input, preserving capacity when present. It admits `Vector`, `Map`, `Set`, `Queue`, and `String` values, preserves the input, and requires no allocation or exceptions. It is not the IsEmpty boolean predicate. The operation is part of the current public API.
- **Deprecated Synonyms:** empty owning-value operation
- **Related:** IsEmpty, NotEmpty
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `empty(vector<int, 4>(1, 2))` returns an empty `Vector<int, 4>` while leaving its input unchanged.

### First
- **Definition:** The free function that returns the first logical element of a cljonic collection or producer, or the key of a `MapEntry`. It also projects the first member of an admitted `std::pair` or tuple index zero of an admitted `std::tuple`. `Vector` and `String` yield the element at index zero, `Queue` yields its front element without removal, `Map` yields one value-semantic `MapEntry`, and `Set` yields one stored element. `Map` and `Set` traversal order is not semantically significant. An empty sequenceable collection yields its `DefaultElement`. Producer access returns an owning copy of the first observable element from any cljonic producer, including nested predicate adapters and Cycles over them; yielded MapEntry values remain whole entries. Empty or zero-cap producer observations yield the element type's `DefaultElement`; zero cap starts no traversal or callbacks. First access performs only the evaluation needed to find that element or establish absence, without an exact-count prepass, materialization, or later advancement. DropWhile may scan its entire bounded matching prefix. Each call uses fresh traversal under existing callback-state rules; authorized external effects may repeat. Producer support is active after separate explicit implementation approval and verification; existing collection and MapEntry behavior is unchanged. The operation is non-mutating, non-allocating, non-throwing, and `constexpr`.
- **Deprecated Synonyms:** head, first element, first entry
- **Related:** Ffirst, Sequence, SequenceableCollection, Producer, HasFirst, TakeWhile, DropWhile, Cycle, Traversal, LogicalTraversalOrder, MapEntry, DefaultElement, Peek, NothrowProjectionMember
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `first(vector<int, 4>(10, 20))` is `10`; `first(Queue<int, 4>{5, 6})` is `5`; `first(MapEntry<int, int>{1, 100})` is `1`; `first(vector<int, 4>())` is the default `int` value.

### Second
- **Definition:** The stakeholder-facing free function `second(argument)`. For a `MapEntry`, it returns the stored value directly, complementing `first(MapEntry)`, which returns the key. It also projects the second member of an admitted `std::pair` or tuple index one of an admitted `std::tuple`. Pair and tuple members satisfy `NothrowProjectionMember`, produce no heap allocation or deallocation, and return exact unqualified member types by value. Empty tuples and tuples smaller than two elements are compile-time rejection cases. For every other admitted argument, `second` is `first(next(argument))`. It admits every capability-compatible `CljonicSource`; registering a new collection or producer kind requires no `second` source-consumer edit. Pair/tuple calls are constexpr and noexcept where member operations support it. Collection tails preserve existing logical tail order, and producer tails follow existing `Next` and `First` policies. Wrong arities and unsupported domains are rejected at compile time with targeted diagnostics naming `second`.
- **Deprecated Synonyms:** second element
- **Related:** First, Next, Rest, SequenceableCollection, Producer, MapEntry, DefaultElement, RejectionDiagnostic, LogicalTraversalOrder, NothrowProjectionMember
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `second(vector<int, 4>{10, 20, 30})` is `20`; `second(vector<int, 4>{10})` is the default `int` value; `second(repeat(3, 7))` is `7`; `second(map_entry(1, 100))` is `100`.

### Ffirst
- **Definition:** The stakeholder-facing free function `ffirst(argument)`, defined as `first(first(argument))` with exactly one argument admitted by the `First` free-function API. It is defined when the value returned by the first call to `first` is also admitted by that API, and returns the result of the second call. This includes `MapEntry` as an outer argument: `first(MapEntry)` returns its key, and `ffirst` then applies `first` to that key when admitted. No materialized nested result or result wrapper is introduced. Each nested traversal follows the existing `First` observation policy and evaluates only what is needed to obtain the first observable value or establish its absence. Typed absence at either call follows the `DefaultElement` behavior of `First`; `Map` and `Set` supplied to either call follow existing `LogicalTraversalOrder` semantics, with no semantically significant choice of first element. Repeated traversal preserves the argument and nested value-held state, while callback-backed effects follow the underlying `First` contract. The operation is `constexpr` when the nested `First` operations support constant evaluation, and is non-throwing, non-allocating, non-mutating, and uses no RTTI. Wrong arities, arguments not admitted by `First`, and intermediate values not admitted by `First` are rejected at compile time with one targeted `RejectionDiagnostic` naming `ffirst` and its supported nested domains.
- **Deprecated Synonyms:** nested first, first of first
- **Related:** First, SequenceableCollection, Producer, DefaultElement, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `ffirst(vector<vector<int, 4>, 2>{vector<int, 4>{10, 20}})` is `10`; `ffirst(vector<vector<int, 4>, 2>{})` is the default `int` value; `ffirst(vector<vector<int, 4>, 2>{vector<int, 4>{}})` is the default `int` value.

### Fnext
- **Definition:** The stakeholder-facing free function `fnext(argument)`, defined as `first(next(argument))` with exactly one argument admitted by the `Next` free-function API. The returned tail must be admitted by `First`. Collection tails preserve existing logical tail order, and producer tails follow the existing `Next` and `First` observation policies. Empty tails follow the typed `DefaultElement` behavior of `First`. `Map` and `Set` tails follow existing `LogicalTraversalOrder` semantics. The operation adds no result wrapper or nested materialization, preserves input value-owned state, and is `constexpr` when the nested operations support constant evaluation, and is non-throwing, non-allocating, non-mutating, and uses no RTTI. Wrong arities and arguments unsupported by `Next` or whose returned tail is unsupported by `First` are rejected at compile time with one targeted `RejectionDiagnostic` naming `fnext` and its supported collection and producer domains.
- **Deprecated Synonyms:** first of next
- **Related:** First, Next, Rest, SequenceableCollection, Producer, DefaultElement, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `fnext(vector<int, 4>{10, 20, 30})` is `20`; `fnext(vector<int, 4>{10})` is the default `int` value; `fnext(repeat(3, 7))` is `7`.

### Nfirst
- **Definition:** The stakeholder-facing free function `nfirst(argument)`, defined exactly as `next(first(argument))` with one argument admitted by `First`. The value returned by `First` must be admitted by `Next`. Collection tails preserve the nested collection's logical tail order, and producer tails follow the existing `Next` observation and ownership policies. `Map` and `Set` traversal remains semantically unordered. The operation adds no result wrapper or nested materialization, preserves input value-owned state, and is `constexpr` when `First` and `Next` support constant evaluation. It is non-throwing, non-allocating, non-mutating, and uses no RTTI. Wrong arities, unsupported outer arguments, and first results unsupported by `Next` are rejected at compile time with a targeted `RejectionDiagnostic` naming `nfirst` and its supported nested domains.
- **Deprecated Synonyms:** next of first
- **Related:** First, Next, Rest, HasNfirst, TryNfirst, SequenceableCollection, Producer, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `nfirst(vector<vector<int, 4>, 2>{vector<int, 4>{10, 20}, vector<int, 4>{30}})` yields the tail of the first nested vector; `nfirst(vector<vector<int, 4>, 2>{})` uses typed absence behavior through the composed calls.

### HasNfirst
- **Definition:** The presence-carrying preflight for `nfirst(argument)`. It reports whether `next(first(argument))` has an observable tail result. It preserves the outer `First` and inner `Next` admission and observation contracts, supports admitted pair and tuple domains, returns false for empty outer values or absent inner tails, performs no exact counting or nested materialization, and is constexpr when supported, non-throwing, non-allocating, non-mutating, and uses no RTTI. Wrong arity and unsupported collection, producer, MapEntry, pair, or tuple inner domains are rejected at compile time with a targeted `RejectionDiagnostic` naming `has_nfirst`.
- **Deprecated Synonyms:** nfirst presence predicate
- **Related:** Nfirst, TryNfirst, First, Next, HasNext, TryResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_nfirst(vector(10, 20, 30))` is false for an inner scalar value; `has_nfirst(vector(vector(10, 20, 30)))` is true; `has_nfirst(Vector<Vector<int, 4>, 2>{})` is false.

### TryNfirst
- **Definition:** The presence-carrying `nfirst(argument)` alternative. It returns `TryResult<T>` containing the nested tail with explicit presence true, or `T{}` with presence false, exactly when `nfirst` has no observable result. It shares `has_nfirst` presence semantics and the same outer, inner, bounded, collection, producer, MapEntry, pair, tuple, and diagnostic domains. Wrong arity and unsupported inner domains are rejected at compile time with a targeted `RejectionDiagnostic` naming `try_nfirst`.
- **Deprecated Synonyms:** presence-carrying nfirst
- **Related:** Nfirst, HasNfirst, TryResult, Present, Deref
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_nfirst(vector(vector(10, 20, 30)))` is present with `vector(20, 30)`; `try_nfirst(vector(Vector<int, 4>{}))` is absent.

### Frequencies
- **Definition:** The free function `frequencies(source)` that returns a bounded owning `Map` containing one entry per distinct observed source element, with the element as key and its exact occurrence count as the `std::size_t` value. Its source domain is every capability-compatible `CljonicSource`; producer registration does not require a producer-kind edit to `frequencies`. Result capacity is the source's observable-count bound, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. Source elements require stable, non-throwing equality and no-throwing storage suitable for Map keys. Map and Set traversal is semantically unordered. MapEntry inputs, external ranges and containers, arrays, unsupported elements, and wrong arities are rejected with targeted diagnostics. The operation preserves input, is `constexpr` when supported, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** frequency map, element counts
- **Related:** Map, MapEntry, StableEqualityComparable, NothrowStableEqualityComparable, SequenceableCollection, Producer, CljonicSource, Count, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `frequencies(vector(1, 2, 1, 3, 1))(1) == 3`; `frequencies(string<11>("mississippi"))('s') == 4`; `frequencies(vector<int, 0>{}).count() == 0`.

### GroupBy
- **Definition:** The stakeholder-facing free function `group_by(callback, source)` that invokes a pure, non-throwing callback once for each logically observed capability-compatible `CljonicSource` element and returns a bounded owning `Map` from each distinct callback key to an owning `Vector` of the corresponding source elements in source observation order.

  It admits every capability-compatible `CljonicSource`; registering a new producer kind does not require a `group_by` source-consumer edit. Both Map and inner Vector capacities derive from the source's observable-count bound, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. Callback keys require stable, non-throwing equality and no-throwing storage; source elements require no-throwing storage. Map and Set traversal is semantically unordered. External ranges and containers, arrays, scalars, MapEntry sources, unsupported callbacks or elements, floating-point or callable keys, and wrong arities are rejected with targeted diagnostics. The operation preserves input, is `constexpr` when supported, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** group by key, keyed groups
- **Related:** Map, Vector, StableEqualityComparable, NothrowStableEqualityComparable, NothrowCollectionElement, SequenceableCollection, Producer, CljonicSource, SafeImplicitConversion, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `group_by([](int n) noexcept { return n % 2; }, vector(1, 2, 3))(0)(0) == 2`; groups preserve corresponding-element order; `group_by(..., Vector<int, 0>{})` returns an empty typed Map.

### HasFnext
- **Definition:** The stakeholder-facing free-function preflight `has_fnext(argument)`, reporting whether `fnext(argument)` has an observable result. It admits exactly the collection and producer inputs admitted by `Next`; the result is true exactly when the existing `Next` tail has at least one observable element. Collection presence follows logical element count, while producer presence follows the existing `Next` tail and observation policy without an exact-count prepass or complete materialization. Typed absence and typed default values do not count as observed tail values. `Map` and `Set` tails retain unordered logical traversal semantics. The operation preserves input-owned state, is `constexpr` when supported by the nested observation operations, and is non-throwing, non-allocating, non-mutating, and uses no RTTI. Wrong arities and unsupported inputs are rejected at compile time with one targeted `RejectionDiagnostic` naming `has_fnext` and its supported collection and producer domains.
- **Deprecated Synonyms:** has second
- **Related:** Fnext, Next, HasNext, First, SequenceableCollection, Producer, DefaultElement, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_fnext(vector<int, 4>{10, 20, 30})` is true; `has_fnext(vector<int, 4>{10})` is false; `has_fnext(repeat(3, 7))` is true.

### Some
- **Definition:** The free function `some(predicate, source)` that invokes a pure, non-allocating, non-throwing predicate once per logically observed `CljonicSource` element and returns the first predicate result that is logically true. It returns the predicate-result type's default value when no match is found or the source is empty. Source admission follows the repository `CljonicSource` capability/domain; registering a producer does not require a producer-kind edit to `some`, `has_some`, or `try_some`. Predicate results require no-throwing bounded storage and a nothrow Boolean conversion. Operation-specific callback, element, result, and logical-truth restrictions remain separate from source admission. Map and Set traversal is semantically unordered. Unsupported sources or callbacks and wrong arities are rejected with targeted diagnostics. The operation preserves input, short-circuits, is `constexpr` when supported, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** first truthy predicate result
- **Related:** FreeFunction, DefaultElement, SequenceableCollection, Producer, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `some([](int n) noexcept { return n % 2 == 0 ? n : 0; }, vector(1, 2, 3)) == 2`; `some([](int n) noexcept { return n > 10 ? n : 0; }, vector(1, 2, 3)) == 0`.

### HasSome
- **Definition:** The presence-predicate preflight `has_some(predicate, source)` that reports whether `some(predicate, source)` would observe a logically true predicate result. It has the same callback and `CljonicSource` admission rules as `Some`; registering a producer does not require a `has_some` source-kind edit. It short-circuits at the first match, preserves input, is `constexpr` when supported, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** has some match
- **Related:** Some, FreeFunction, DefaultElement, SequenceableCollection, Producer, RejectionDiagnostic
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_some([](int n) noexcept { return n % 2 == 0 ? n : 0; }, vector(1, 2, 3))` is true; `has_some([](int n) noexcept { return n > 10 ? n : 0; }, vector(1, 2, 3))` is false.

### IsEvery
- **Definition:** The stakeholder-facing free function `is_every(predicate, source)` that invokes an exact-`bool`, pure, non-allocating, non-throwing predicate once per observed `CljonicSource` element and returns false at the first false result. It returns true for an empty source or a source with zero observable capacity and a complete observed traversal with no false result. Source admission follows the repository `CljonicSource` capability/domain; registering a producer does not require a producer-kind source-consumer edit. A callable `Vector`, `Map`, `Set`, or `String` collection may be used directly as the predicate. Map and Set traversal is semantically unordered; String observations are characters. Wrong arities, unsupported sources or predicates, throwing predicates, and predicate results other than exactly `bool` are rejected at compile time.
- **Deprecated Synonyms:** every predicate over a sequence, all
- **Related:** FreeFunction, Some, EveryPred, SequenceableCollection, Producer, RejectionDiagnostic, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `is_every([](int n) noexcept { return n % 2 == 0; }, vector(2, 4, 6))` is true; `is_every([](int n) noexcept { return n > 4; }, vector(2, 4, 6))` is false.

### Find
- **Definition:** The map lookup free function `find(map, key)`. For a present key, it returns an owning value-semantic `MapEntry` containing the matching key and associated value; for a missing key, it returns the default `MapEntry`. It returns a `MapEntry` directly and does not use a standard-library optional or expected wrapper. Because a default result may also be a real entry, use `contains(map, key)` when presence must be distinguished. Key admission and equality follow the Map lookup contract. The operation preserves its input and is `constexpr`, non-throwing, non-allocating, and non-mutating.
- **Deprecated Synonyms:** None
- **Related:** Map, MapEntry, Contains, Lookup, DefaultElement, FreeFunction, TryFind, TryResult
- **Usage:** Requirements, specification, tests, implementation, and documentation
- **Examples:** `find(m, key)` returns the matching `MapEntry`; if `key` is absent, it returns a default `MapEntry`.

### TryFind
- **Definition:** The implemented presence-carrying proof free function `try_find(map, key)`. It returns `TryResult<MapEntry<K, V>>`: a present result contains the matching owning `MapEntry<K, V>`; an absent result carries the default `MapEntry<K, V>` as its candidate but has an explicit false presence state. Presence is independent of whether the entry or its fields equal their defaults. It uses the existing `find` Map lookup and key-admission contract and shares presence with `contains(map, key)`. The two-argument `deref` overload returns a safely converted supplied fallback only for an absent result.
- **Deprecated Synonyms:** none
- **Related:** Find, TryFreeFunctionFamily, TryResult, Present, Deref, Fallback, Contains, MapEntry, Lookup, DefaultReturningResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_find(m, key)` distinguishes a present default-valued entry from an absent key; `deref(try_find(m, key), fallback_entry)` returns the stored entry or the explicitly supplied fallback.

### TryFreeFunctionFamily
- **Definition:** The repository-wide presence-carrying free-function naming family `try_*`. A concrete `try_*` operation corresponds to an explicitly approved convenience operation with a meaningful absence or missing-value state and returns `TryResult<T>` without inventing different domains or failure semantics. It does not automatically apply to every function with a preflight or every operation with a fallback; boolean predicates, complete-result collection shaping, always-valid operations, feasibility-only operations, and richer checked failures remain outside it unless separately approved. Concrete composition, fallback, and preflight behavior is defined by binding operation requirements.
- **Deprecated Synonyms:** try operation family
- **Related:** TryResult, TryFind, Present, Deref, Fallback, PreflightPredicate, DefaultReturningResult, CheckedFailureResult
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_find(map, key)` is the initial proof family member; the implemented family also includes `try_get`, `try_get_in`, `try_first`, `try_last`, `try_ffirst`, `try_fnext`, and `try_some`.

### Last
- **Definition:** The free function that returns the final logical element of a cljonic collection, producer, or `MapEntry`. `Vector` and `String` yield the element at the final index without removal, `Queue` yields the final element in FIFO traversal order without removal, `Map` yields one value-semantic `MapEntry`, and `Set` yields one stored element; `Map` and `Set` traversal order is not semantically significant. A `MapEntry` input yields its value, so `last(first(map))` returns the value. An empty sequenceable collection yields its `DefaultElement`. Producer access returns an owning copy of the final observable element from any cljonic producer, including nested predicate adapters and Cycles over them; yielded MapEntry values remain whole entries. Producer last access traverses the entire observable window exactly once to reach the final element, without an exact-count prepass, materialization, cached result, second observation, or advancement beyond the window; TakeWhile stops at its first false candidate or window exhaustion, DropWhile scans its entire bounded matching prefix, and Cycle follows its current logical starting position and existing restart policy. Empty or zero-cap producer observations yield the element type's `DefaultElement`; zero cap starts no traversal or callbacks. Each call uses fresh traversal under existing callback-state rules; authorized external effects may repeat. Producer and MapEntry support are active after separate explicit implementation approval and verification; existing collection behavior is unchanged. Unsupported sources and wrong arities are rejected with targeted compile-time diagnostics. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** last element, final element
- **Related:** First, TakeLast, DropLast, Sequence, SequenceableCollection, Producer, TakeWhile, DropWhile, Cycle, Traversal, LogicalTraversalOrder, MapEntry, DefaultElement, Peek
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `last(vector<int, 4>(10, 20, 30))` is `30`; `last(Queue<int, 4>{5, 6})` is `6`; `last(MapEntry<int, int>{1, 100})` is `100`; `last(vector<int, 4>())` is the default `int` value.

### NotEmpty
- **Definition:** The `not_empty` free function whose result is an independent owning copy of a nonempty input or the corresponding empty owning value when the input is empty, preserving the supported collection type and capacity when present. It admits `Vector`, `Map`, `Set`, `Queue`, and `String`, but not producers or external ranges. It preserves the input and requires no allocation or exceptions. It is not a boolean alias for IsEmpty and is part of the current public API.
- **Deprecated Synonyms:** nonempty owning-value operation
- **Related:** IsEmpty, Empty
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `not_empty(vector<int, 4>(1, 2))` returns an independent `Vector<int, 4>` containing `1, 2`; an empty input returns an empty `Vector<int, 4>`.

### Next
- **Definition:** The free function implemented as `drop(1, source)`. It admits every collection and producer source admitted by `DropProducer` and returns a lazy owning finite `DropProducer` of the source element type. Construction copies the source and fixed count without traversal or callback invocation. Traversal skips exactly one element in the original bounded observation window and exposes the remaining suffix. Count uses independent fresh bounded traversal. Map/Set order remains semantically unordered; Queue and String preserve logical traversal order. Value-held state is preserved; authorized referenced/static callback effects remain shared. Pure callbacks permit repeatable independent traversal; impure callbacks have no snapshot guarantee. No cache or ring buffer is used. The operation is constexpr, non-allocating, non-throwing, and preserves input values.
- **Boundary rules:** Empty and zero-observation tails remain empty without traversal or callbacks. Counts covering the original observation window return exact typed-empty behavior. Dropping consumes rather than replenishes the source window. All producer-specific behavior follows the source's `DropProducer` traversal contract rather than a specialized next-tail mechanism.
- **Deprecated Synonyms:** tail, sequence remainder
- **Related:** First, Rest, DropProducer, Seq, Sequence, SequenceableCollection, SequenceableProducer, Traversal, LogicalTraversalOrder, Vector, MapEntry, Queue, Repeat, Range, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, Producer
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `next(vector<int, 4>(10, 20, 30))` returns a lazy `DropProducer` with elements `20, 30`; `next(queue<int, 4>(10, 20))` returns a lazy tail with element `20`; `next(Vector<int, 0>{})` and `next(repeat(1, 7))` return empty typed observations; `count(next(repeat(3, 7)))` is `2`; `count(next(Range{0, 3}))` is `2`; `count(next(Range{0, 1}))` is `0`; `next(Range{0, 5, 0})` retains lazy bounded-zero-step traversal; `next(cycle(vector(1, 2, 3)))` returns a lazy tail of the cycle's logical traversal.

### Rest
- **Definition:** The exact generic forwarding alias for `Next`: `rest(input)` returns exactly `next(input)`. It returns the same lazy owning `DropProducer` tail for collections and producers. Rest follows `LogicalTraversalOrder`, not `Pop`, and preserves source ownership, callback timing/effects, and bounded observation semantics. Unsupported inputs are exactly those not admitted by `Next`. The operation is `constexpr`, non-allocating, non-throwing, and preserves input values.
- **Deprecated Synonyms:** None
- **Related:** Next, First, DropProducer, Sequence, SequenceableCollection, SequenceableProducer, Traversal, LogicalTraversalOrder, Vector, MapEntry, Queue, Repeat, Range, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, Pop
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `rest(vector<int, 4>(10, 20, 30))` returns exactly `next(vector<int, 4>(10, 20, 30))`; `rest(queue<int, 4>(10, 20))` has one observable element `20`; `count(rest(repeat(3, 7)))` is `2`; `count(rest(Range{0, 3}))` is `2`; `rest(cycle(vector(10, 20, 30)))` yields `20, 30, 10` over repeated traversal. Adapter tails defer callbacks under the lazy `DropProducer` traversal contract.

### Peek
- **Definition:** The primitive sequential operation that returns the accessible element without removing it: `Vector::peek()` or `peek(vector)` returns the last logical element, while `Queue::peek()` or `peek(queue)` returns the front element. An empty input returns its `value_type` default value.
- **Deprecated Synonyms:** peek front, peek top
- **Related:** Pop, Queue, Vector, SentinelBasedAccess
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `peek(q)` and `q.peek()` return the head of a nonempty FIFO queue; `peek(v)` and `v.peek()` return the last logical element of a nonempty vector. Empty inputs return their element type's default value.

### Pop
- **Definition:** The primitive sequential operation that returns a new collection with its accessible element removed: `Vector::pop()` or `pop(vector)` removes the last logical element, while `Queue::pop()` or `pop(queue)` removes the front element. Empty collections return unchanged copies.
- **Deprecated Synonyms:** pop front, pop back, dequeue
- **Related:** Peek, Queue, Vector, CopyOnModifyCollection
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `pop(q)` returns a queue copy without its front element; `pop(v)` returns a vector copy without its last logical element. Empty collections return unchanged copies.

### Seq
- **Definition:** The active primitive traversal free function (`seq`) converting a supported collection or supported producer into an owning, value-semantic, independently valid bounded `Vector` of its logical traversal elements in traversal order. A `Vector` input returns a by-value copy of itself; a `Map` input yields `Vector<MapEntry<K, V>, N>`; a `Set` or `Queue` input yields a vector of its stored elements; a `String` input yields `Vector<char, N>` of its characters. A supported producer (`Repeat`, `Range`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, `DropWhile`) materializes its observable traversal into a vector of observation-cap capacity. `seq` preserves its input, does not support `MapEntry` input, and does not support arbitrary external ranges, iterables, arrays, or containers.
- **Deprecated Synonyms:** sequence conversion, to-seq, seq conversion
- **Related:** Seqable, ConstRangeTraversal, ProducerIteration, BoundedResult, Vector, MapEntry, Traversal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `seq(m)` returns an owning `Vector<MapEntry<K, V>, N>` of the map's entries; `seq("AB")`-style conversion over a `String` yields `Vector<char, N>` of its characters; `seq(Range{0, 5})` yields the five observed values.

### MapFunction
- **Definition:** The multi-source mapping free function (`map`) applying its transforming function to corresponding elements of one or more cljonic sources. Each source is a `Vector`, `Map`, `Set`, `Queue`, or `String` collection, or a `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, or `DropWhile` producer; a unary function is applied over one source, a binary function over two sources, and so on, and traversal terminates when the shortest effective source is exhausted. The result is a finite owning `MapProducer` of the function results. The producer owns copies of the callback and sources, does not invoke the callback during construction or count observation, and performs no heap allocation or dynamic traversal state. Its count is the minimum effective source count, capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. The callback must be copy-constructible, invoked without throwing, and return a storable element, and each callback parameter must accept its corresponding source element through a safe implicit conversion (an identical type or a value-preserving arithmetic conversion, never a narrowing conversion or a crossing into or out of the Boolean, character, enumeration, pointer, or user-defined domains), with uninspectable callables such as generic lambdas admitted on nothrow invocability alone. Map and Set traversal order is semantically unordered. Standard-library ranges, containers, throwing callbacks, and unstorable results are rejected at compile time. The operation is `constexpr`, non-allocating, non-throwing, and preserves every source value. Distinct from the `Map` collection type.
- **Deprecated Synonyms:** None
- **Related:** MapProducer, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, Seqable, Traversal, NothrowCollectionElement, BoundedResult
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `map(inc_fn, vector(1, 2, 3))` yields `Vector<int, 3>` containing `2, 3, 4`; `map(f, vector(1, 2), queue(10, 20, 30))` terminates at the shorter source's two steps; mapping over an unbounded producer yields the observation-cap capacity.

### MapIndexedFunction
- **Definition:** The indexed mapping free function (`map_indexed`) that accepts exactly one callback followed by exactly one cljonic collection or producer. It invokes `callback(index, element)` with a zero-based `std::size_t` index and yields callback results in source traversal order. The callback is copy-constructible and nothrow-invocable; Map and Set source order remains semantically unordered.
- **Deprecated Synonyms:** None
- **Related:** MapIndexedProducer, MapFunction, MapProducer, Producer, CljonicSource, Traversal, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `map_indexed(callback, vector(10, 20, 30))` yields callback results for indexes 0, 1, and 2.

### MapIndexedProducer
- **Definition:** The finite owning lazy Producer returned by `MapIndexedFunction`. It owns copies of the callback and source, performs no traversal or callback invocation during construction or count, and lazily invokes the callback with restarting zero-based indexes for independent traversals. It uses no heap allocation or result cache and its exact count is the bounded source window.
- **Deprecated Synonyms:** None
- **Related:** MapIndexedFunction, MapFunction, MapProducer, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `map_indexed(callback, range(1, 4))` yields callback results for indexes 0, 1, and 2.

### MapcatFunction
- **Definition:** The variadic mapping and concatenation free function (`mapcat`) that accepts one callback followed by one or more admitted cljonic sources. It invokes the callback for corresponding source elements, requires each callback result to be an admitted cljonic collection or producer, and lazily yields that result's elements before the next callback result. The result is an owning finite lazy `MapcatProducer`; sources and callback are copied, traversal is lockstep, and independent observations repeat without a result cache.
- **Deprecated Synonyms:** None
- **Related:** MapcatProducer, MapFunction, MapProducer, Producer, CljonicSource, Traversal, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `mapcat(callback, vector(1, 2, 3))` lazily emits each callback-returned collection's elements in callback and result traversal order.

### MapcatProducer
- **Definition:** The finite owning lazy Producer returned by `MapcatFunction`. It owns copies of the callback and all sources, performs no callback invocation or source traversal during construction, and lazily invokes the callback as independent source windows are observed. It traverses each callback-returned collection or producer as one result level, uses no heap allocation or result cache, and has an exact independently computed capped count.
- **Deprecated Synonyms:** None
- **Related:** MapcatFunction, MapFunction, MapProducer, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `mapcat([](int value) noexcept { return repeat(2, value); }, vector(1, 2))` yields `1, 1, 2, 2`.

### MapvFunction
- **Definition:** The eager bounded Vector-producing mapping free function (`mapv`) that accepts one callback followed by one or more admitted cljonic sources. It invokes `callback(element₁, …, elementₙ)` for corresponding source elements, terminates at the first exhausted source, and eagerly returns an owning `Vector` of callback results. Its callback and result storage contracts follow `map`, but it is distinct from `MapProducer` and never exposes lazy producer behavior.
- **Deprecated Synonyms:** None
- **Related:** MapFunction, MapProducer, Vector, CljonicSource, Traversal, NothrowCollectionElement, BoundedResult
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `mapv(add, vector(1, 2, 3), vector(10, 20))` eagerly returns `Vector<int, 2>` containing `11, 22`.

### MapProducer
- **Definition:** The finite owning lazy Producer returned by `MapFunction` for `map(function, sources...)`. It owns copies of the callback and every source, performs no callback invocation or source traversal during construction or count observation, and lazily invokes the callback for corresponding source elements. Traversal terminates at the shortest effective source, and exact count is the minimum effective source count capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. It uses no heap allocation, dynamic traversal state, result cache, or ring buffer. Map and Set source order remains semantically unordered.
- **Deprecated Synonyms:** None
- **Related:** MapFunction, Producer, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `map(inc_fn, vector(1, 2, 3))` yields a `MapProducer`; observing it yields `2, 3, 4`.

### FilterFunction
- **Definition:** The filtering free function (`filter`) accepting a predicate and one cljonic source. It returns an owning finite `FilterProducer` with the source element type, copying the predicate and source without callback invocation or source traversal during construction. Observation lazily visits the bounded source window and yields elements for which the predicate returns exactly `bool` true. `count(result)` independently obtains the exact matching count. The predicate should be pure, copy-constructible without throwing, non-throwing on a const source element, and exactly `bool`; statically inspectable parameter types follow safe implicit-conversion rules, while generic callables are admitted on non-throwing invocation and exact `bool` result. `Map` and `Set` traversal order is semantically unordered. Standard-library ranges, containers, non-cljonic sources, throwing predicates, unsafe parameter conversions, and non-`bool` results are rejected at compile time. The operation is `constexpr`, non-allocating, non-throwing, and preserves its input.
- **Deprecated Synonyms:** None
- **Related:** FilterProducer, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, Seqable, Traversal, SafeImplicitConversion, NothrowCollectionElement, Producer
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `filter(is_even, vector(1, 2, 3, 4))` yields a lazy `FilterProducer`; materializing it yields `2, 4`; an empty source yields no observations.

### FilterProducer
- **Definition:** The owning finite lazy Producer returned by `FilterFunction` for `filter(predicate, source)`. It owns copies of the predicate and source, performs no callback invocation or source traversal during construction, and lazily yields source elements for which the predicate returns exactly `bool` true. Independent observations and `count` traversal follow the source and callback state rules, with no cached result. The element type is the source element type, and Map and Set traversal order remains semantically unordered.
- **Deprecated Synonyms:** None
- **Related:** FilterFunction, Producer, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `filter(is_even, vector(1, 2, 3, 4))` yields a `FilterProducer`; materializing or observing it yields `2, 4`.

### KeysFunction
- **Definition:** The `keys(map)` free function returning an owning finite lazy `KeysProducer`. It accepts exactly one Map and yields independent copies of each Map key in the Map's logical traversal order. Empty Maps yield no keys; the input Map remains unchanged.
- **Deprecated Synonyms:** keys function, Map key projection
- **Related:** KeysProducer, Map, MapEntry, Seq, Producer, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keys(hash_map(1, 10, 2, 20))` yields keys `1` and `2` in Map logical traversal order.

### KeysProducer
- **Definition:** The owning lazy producer returned by `KeysFunction`. It owns a copy of the input Map, performs no traversal or key materialization during construction, yields copied keys through independent const traversal, and exposes the copied Map key count as its bounded count.
- **Deprecated Synonyms:** None
- **Related:** KeysFunction, Map, MapEntry, Seq, Producer
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keys(hash_map(1, 10, 2, 20))` yields a `KeysProducer` that can be observed or counted without mutating the Map.

### ValsFunction
- **Definition:** The `vals(map)` free function returning an owning finite lazy `ValsProducer`. It accepts exactly one Map and yields independent copies of each Map value in the Map's logical traversal order. Empty Maps yield no values; the input Map remains unchanged.
- **Deprecated Synonyms:** vals function, Map value projection
- **Related:** ValsProducer, Map, MapEntry, Seq, Producer, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `vals(hash_map(1, 10, 2, 20))` yields values `10` and `20` in Map logical traversal order.

### ValsProducer
- **Definition:** The owning lazy producer returned by `ValsFunction`. It owns a copy of the input Map, performs no traversal or value materialization during construction, yields copied values through independent const traversal, and exposes the input Map entry count as its bounded count.
- **Deprecated Synonyms:** None
- **Related:** ValsFunction, Map, MapEntry, Seq, Producer
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `vals(hash_map(1, 10, 2, 20))` yields a `ValsProducer` that can be observed or counted without mutating the Map.

### MergeFunction
- **Definition:** The `merge(&maps)` free function that conjoins one or more bounded Maps left to right into an owning bounded Map. A later mapping replaces the earlier mapping for a duplicate key; the source Maps remain unchanged. Untyped calls derive the result types and sum Map capacities. `merge<K, V, Capacity>()` returns a typed empty Map, and explicit typed calls use the caller-selected Capacity.
- **Deprecated Synonyms:** merge function, Map conjoining
- **Related:** Map, HashMapFactory, Conj, Assoc, NothrowElementConstruction, CollectionMaximumElementCount
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `merge(hash_map(1, 10, 2, 20), hash_map(2, 200, 3, 30))` returns a Map whose key `2` maps to `200`.

### MergeWithFunction
- **Definition:** The canonical left-to-right Map merging free function `merge_with(callback, map₁, …, mapₙ)`. It accepts one callback and zero or more cljonic Maps, copies unique keys and values, and invokes the callback only for duplicate keys with the accumulated and later values. Source Maps remain unchanged; Map traversal and result insertion order remain semantically unordered.
- **Deprecated Synonyms:** merge-with function
- **Related:** Map, SafeImplicitConversion, NothrowElementConstruction, NothrowStableEqualityComparable
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `merge_with([](int lhs, int rhs) noexcept { return lhs + rhs; }, hash_map(1, 10), hash_map(1, 3, 2, 20))` returns a bounded Map with key 1 mapped to 13 and key 2 mapped to 20.

### KeepFunction
- **Definition:** The `keep(transformer, source)` free function returning an owning finite lazy `KeepProducer`. It invokes a nonthrowing transformer once per visited source element, retains exactly the present `TryResult<T>` values, and preserves present false/zero/default-valued T values. Traversal and count remain bounded by the source observation window.
- **Deprecated Synonyms:** None
- **Related:** TryResult, KeepProducer, KeepIndexedFunction, KeepIndexedProducer, FilterFunction, MapFunction, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keep([](const int n) noexcept { return is_even(n) ? TryResult{n, true} : TryResult{int{}, false}; }, vector(1,2,3))`.

### KeepProducer
- **Definition:** The owning lazy producer returned by `KeepFunction`. It owns transformer and source copies, has no cached materialized output, and yields present `TryResult<T>` transformer values in bounded source traversal order.
- **Deprecated Synonyms:** None
- **Related:** KeepFunction, KeepIndexedFunction, KeepIndexedProducer, TryResult, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keep(present_even_text, vector(1,2,3))` lazily yields present text outputs.

### KeepIndexedFunction
- **Definition:** The `keep_indexed(transformer, source)` free function returning an owning finite lazy `KeepIndexedProducer`.
  It invokes a nonthrowing transformer as `transformer(index, element)`, where `index` is a zero-based `std::size_t`
  and `element` is the same const source element passed to `KeepFunction`, and retains exactly the present
  `TryResult<T>` values.
- **Deprecated Synonyms:** None
- **Related:** KeepFunction, KeepProducer, KeepIndexedProducer, TryResult, Producer, CljonicSource, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keep_indexed([](const auto index, const auto value) noexcept { using T = std::remove_cvref_t<decltype(value)>; return is_odd(index) && is_even(value) ? TryResult{value, true} : TryResult{T{}, false}; }, vector(1,2,3))`.

### KeepIndexedProducer
- **Definition:** The owning lazy producer returned by `KeepIndexedFunction`. It owns transformer and source copies, invokes the transformer with a fresh zero-based traversal index on independent observations, has no cached materialized output, and yields present `TryResult<T>` values in bounded source traversal order.
- **Deprecated Synonyms:** None
- **Related:** KeepIndexedFunction, KeepFunction, KeepProducer, TryResult, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `keep_indexed([](const auto index, const auto value) noexcept { using T = std::remove_cvref_t<decltype(value)>; return is_odd(index) && is_even(value) ? TryResult{value, true} : TryResult{T{}, false}; }, vector(1,2,3))`.

### FiltervFunction
- **Definition:** The Clojure-style `filterv` free function accepts the same predicate and cljonic source contract as `filter`, but eagerly returns a bounded owning `Vector` containing source elements for which the predicate returns logical true. It does not return a `FilterProducer`. Its result element type is the source element type and its capacity is the source's observable-count bound.
- **Deprecated Synonyms:** None
- **Related:** FilterFunction, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `filterv(is_even, vector(1, 2, 3, 4))` eagerly yields an owning `Vector<int, 4>` containing `2, 4`.

### TakeProducer
- **Definition:** The finite owning producer result of `take(count, source)`. It owns copies of the normalized count and source, performs no traversal or callback invocation during construction, and lazily emits the observable bounded prefix. Exact `count` uses independent traversal and is `min(normalized count, actual traversal length, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)`; it is never a cached or upper-bound-only result. It preserves source/callback ownership and existing callback timing while prohibiting result caching and ring-buffer state.
- **Deprecated Synonyms:** None
- **Related:** Take, SplitAt, Producer, CljonicSource, FiniteObservation, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `take(3, vector(1, 2, 3, 4))` yields a lazy `TakeProducer` whose three elements are `1, 2, 3`.

### Take
- **Definition:** The prefix free function `take(count, source)` accepts one cljonic collection or producer and returns a finite owning `TakeProducer` of the source element type. Construction copies the normalized count and source by value and invokes neither source traversal nor callbacks. The result lazily yields up to the normalized count of elements from the original bounded observation window. Exact `count` is `min(normalized count, actual source traversal length, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)`; it uses independent traversal and is not cached or upper-bound-only. Zero, negative, zero-capacity, and actual-empty sources yield exact count zero without callbacks. Oversized requests yield the complete observable source prefix. Iteration never advances beyond the requested prefix or actual endpoint. `Repeatedly` callbacks occur once per returned element; `Iterate` steps occur between returned elements. Independent traversals may repeat callback/state behavior; callbacks are assumed pure, and no result cache or ring buffer is used. Source and callback state held by value remain preserved; referenced or static callback state remains shared. `Map` and `Set` traversal order is semantically unordered; `Queue` preserves FIFO, `String` yields characters, and `Map` yields `MapEntry` values. Invalid counts, unsupported sources, wrong arities, `MapEntry` inputs, and external C++ ranges are rejected at compile time. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** TakeProducer, SplitAt, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, CljonicSource, Producer, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `take(2, vector(1, 2, 3))` returns `Vector<int, 3>` containing `1, 2`; `take(-1, source)` is empty; oversized requests return the complete observable prefix.

### Drop
- **Definition:** The suffix free function `drop(count, source)` accepts one cljonic collection or producer and returns a finite owning `DropProducer` of the source element type. Construction copies the normalized count and source by value and invokes neither source traversal nor callbacks. The result lazily skips the requested prefix and yields the remaining elements of the original bounded observation window. Exact `count` is `max(min(actual source traversal length, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE) - normalized count, 0)` using independent bounded traversal and no cached or upper-bound-only result. Counts covering the observation-window count bound or zero capacity return exact count zero without traversal or callbacks. Negative, zero, or other nonpositive counts preserve the complete observable window. Iteration does not advance beyond the original window, the final retained value, or the actual endpoint. `Repeatedly` callbacks occur once per visited value, including skipped values; `Iterate` steps occur between visited values. Independent traversals may repeat callback/state behavior; callbacks are assumed pure, and no result cache or ring buffer is used. Source and callback state held by value remain preserved; referenced or static callback state remains shared. `Map` and `Set` traversal order is semantically unordered; `Queue` preserves FIFO, `String` yields characters, and `Map` yields `MapEntry` values. Invalid counts, unsupported sources, wrong arities, `MapEntry` inputs, and external C++ ranges are rejected at compile time. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** DropProducer, Take, SplitAt, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, CljonicSource, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `drop(2, vector(1, 2, 3))` returns `Vector<int, 3>` containing `3`; `drop(-1, source)` retains the original observable window; dropping three values from an unbounded producer with observation cap 100 retains 97 values, not 100.

### DropProducer
- **Definition:** The finite owning lazy Producer returned by `Drop` for `drop(count, source)`. It owns copies of the normalized count and source, performs no construction-time traversal or callback invocation, and lazily skips the requested prefix of the original bounded observation window. Exact count uses independent bounded traversal and is never cached or upper-bound-only. It preserves source/callback ownership and existing callback timing, and uses no result cache or ring buffer.
- **Deprecated Synonyms:** None
- **Related:** Drop, Next, Rest, NthNext, NthRest, SplitAt, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `drop(2, vector(1, 2, 3, 4))` yields a `DropProducer` whose elements are `3, 4`.

### SplitAt
- **Definition:** The `split_at(count, source)` free function returns a `std::pair` containing two independently owned finite producer views. The first view is exactly `take(count, source)` and the second is exactly `drop(count, source)`. Construction copies the source independently for each view and invokes neither source traversal nor callbacks. Both views use the same original bounded observation window, with the prefix retaining the normalized-count prefix and the suffix retaining the remaining elements. Count normalization, source admission, exact-count traversal, callback timing/state, negative-count behavior, short-source behavior, and compile-time rejection follow `Take` and `Drop`. Independent traversals may replay pure callback work; no result cache, cross-view cache, or ring buffer is used. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** Take, TakeProducer, Drop, DropProducer, CljonicSource, Producer, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `auto [prefix, suffix] = split_at(2, vector(1, 2, 3));` yields `prefix` containing `1, 2` and `suffix` containing `3`; `split_at(-1, source)` yields an empty prefix and the complete source suffix.

### SplitWith
- **Definition:** The `split_with(predicate, source)` free function returns a `std::pair` containing two independently owned finite lazy producer views. The first view is exactly `take_while(predicate, source)` and yields the initial consecutive true prefix, excluding the first false element. The second view is exactly `drop_while(predicate, source)` and skips the initial true prefix while retaining the first false element and every remaining element of the original bounded observation window. Construction copies the predicate and source independently for both views and invokes neither source traversal nor predicate callbacks. Both views use the same original bounded source window, determine exact counts through independent fresh traversals, may replay pure callback work, and use no result cache, cross-view cache, or ring buffer. Predicate admission, source admission, callback timing, callback state, Map/Set unordered traversal, Queue FIFO traversal, String characters, and compile-time rejection follow `TakeWhile` and `DropWhile`.
- **Deprecated Synonyms:** None
- **Related:** TakeWhile, DropWhile, SplitAt, CljonicSource, Producer, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `auto [prefix, suffix] = split_with([](int x) noexcept { return x < 3; }, vector(1, 2, 4, 1));` yields `prefix` containing `1, 2` and `suffix` containing `4, 1`.

### Nth
- **Definition:** The positional lookup free function `nth(source, index)` returns the exact observed source element at a zero-based integral index, or the source element type's `DefaultElement` for an out-of-bounds index. `nth(source, index, not_found)` returns the supplied `not_found` value for an out-of-bounds index. Compile-time-known negative or out-of-bounds indexes produce a targeted compile-time diagnostic naming `nth`; runtime indexes use the documented typed fallback behavior. For `std::tuple<Ts...>` and `std::pair<T1,T2>`, runtime `nth` lookup returns a cljonic `Variant` over normalized, first-occurrence-deduplicated member types; tuple and pair lookup are fixed-size, non-traversing, non-mutating operations, not CljonicSource admission or sequence traversal.
- **Deprecated Synonyms:** None
- **Related:** NthNext, Indexed, CljonicSource, Producer, DefaultElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `nth(vector(10, 20, 30), 1)` is `20`; `nth(vector(10, 20), 5)` is the vector element type's `DefaultElement`; `nth(vector(10, 20), 5, -1)` is `-1`.

### NthNext
- **Definition:** The lazy tail free function `nthnext(source, n)` is exactly `drop(n, source)`. It accepts a source first and count second, then returns the same finite owning `DropProducer` of the source element type as `drop(n, source)`. Argument normalization, source admission, bounded observation window, exact count, traversal, callback timing, callback-state behavior, negative-count behavior, overflow protection, and compile-time rejection are inherited unchanged from `Drop`.
- **Deprecated Synonyms:** None
- **Related:** NthRest, Drop, DropProducer, CljonicSource, Producer, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `nthnext(vector(1, 2, 3), 2)` has exactly the same result as `drop(2, vector(1, 2, 3))`; `nthnext(source, -1)` has exactly the same result as `drop(-1, source)`.

### NthRest
- **Definition:** The exact forwarding alias `nthrest(source, n)` returns exactly `nthnext(source, n)` and therefore exactly `drop(n, source)`. Its argument order, result type, count normalization, source domain, bounded window, callback behavior, and rejection policy are identical to `NthNext`.
- **Deprecated Synonyms:** None
- **Related:** NthNext, Drop, DropProducer, CljonicSource, Producer
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `nthrest(source, n)` is exactly equivalent to `nthnext(source, n)` and `drop(n, source)`.

### DropLast
- **Definition:** The suffix-removal free function `drop_last(count, source)` accepts count first and exactly one cljonic source. `drop_last(source)` is the source-only default-one overload. It reuses counted `Repeat` integer admission and normalizes nonpositive counts to zero before unsigned conversion. It returns a finite owning `DropLastProducer` of the source element type. Construction copies the source and normalized count without traversal or callback invocation. The producer independently observes the original bounded window, yields every element except the final normalized count, and uses no result cache or ring buffer. Nonpositive counts retain the complete window. Counts at least the observation-window bound yield no elements. Producers preserve existing callback timing and callback state. Map and Set logical traversal order is semantically unordered; Queue is FIFO, String yields characters, and Map yields MapEntry values. Unsupported sources, invalid counts, wrong arities, and MapEntry inputs are rejected with targeted compile-time diagnostics. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** Take, Drop, DropLastProducer, TakeLast, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `drop_last(2, vector(1, 2, 3, 4))` lazily yields `1, 2`; `drop_last(0, source)` retains the complete observable window; `drop_last(100, source)` is empty when it removes at least the whole window.

### ButLast
- **Definition:** The suffix-removal free function `butlast(source)` accepts exactly one cljonic source and returns a finite owning `DropLastProducer` configured to remove exactly one final element. This replaces the former eager `Vector` result. Construction copies the source without traversal or callback invocation. Exact count and iteration independently observe the original bounded window; repeated traversals may repeat pure callback work. No cache or ring buffer is used. Source admission, callback-state behavior, traversal ordering, and diagnostics follow the producer/source conventions defined by `REQ-FN-044`.
- **Deprecated Synonyms:** None
- **Related:** DropLast, DropLastProducer, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `butlast(vector(1, 2, 3, 4))` lazily yields `1, 2, 3`.

### DropLastProducer
- **Definition:** The finite owning lazy producer returned by `drop_last(count, source)`, `drop_last(source)`, and `butlast(source)`. It owns copies of the source and normalized count, performs no construction-time traversal, independently observes the original bounded window, and yields the retained prefix with no result cache or ring buffer.
- **Deprecated Synonyms:** None
- **Related:** DropLast, Drop, Producer, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `drop_last(2, vector(1, 2, 3, 4))` yields `1, 2` lazily.

### TakeNth
- **Definition:** The strided selection free function `take_nth(n, source)` accepts a stride first and exactly one cljonic source. It returns a finite owning `TakeNthProducer` of the source element type. Construction copies the stride and source without traversal or callback invocation. The producer lazily emits offsets `0, n, 2n, ...` in the original bounded observation window. Count is `ceil(observed_count / n)`, capped at the collection maximum. Nonpositive strides or empty sources produce an empty result. A unit stride returns the complete observation window. Producers retain existing callback timing and callback-state preservation. Map and Set logical traversal order is semantically unordered; Queue is FIFO, String yields characters, and Map yields MapEntry values. Unsupported sources, invalid strides, wrong arities, and MapEntry inputs are rejected with targeted compile-time diagnostics. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** TakeNthProducer, Take, TakeLast, DropLast, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, CljonicSource, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `take_nth(2, vector(1, 2, 3, 4, 5))` yields `1, 3, 5` lazily; `take_nth(1, source)` yields the complete observable window; `take_nth(0, source)` is empty.

### TakeNthProducer
- **Definition:** The finite owning lazy Producer returned by `TakeNth` for `take_nth(stride, source)`. It owns copies of the stride and source, performs no construction-time traversal or callback invocation, and lazily emits source elements at offsets `0, stride, 2 * stride, ...` in the original bounded observation window. Exact count is `ceil(observed_count / stride)` capped at the collection maximum. It preserves source/callback ownership and existing callback timing, and uses no result cache or ring buffer.
- **Deprecated Synonyms:** None
- **Related:** TakeNth, Producer, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `take_nth(2, vector(1, 2, 3, 4, 5))` yields a `TakeNthProducer` whose elements are `1, 3, 5`.

### Partition
- **Definition:** The lazy bounded partitioning free function with overloads `partition(n, source)`, `partition(n, step, source)`, and `partition(n, step, pad, source)`. It accepts a positive normalized chunk size `n`, an optional positive normalized step, one optional pad source, and exactly one cljonic source. It returns an owning finite `PartitionProducer` whose logical elements are independently owning bounded `Vector<SourceElement, ChunkCapacity>` chunks. `ChunkCapacity` is the normalized positive `n`, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. The two-argument form uses `step == n`; positive step values greater than `n` leave gaps and values less than `n` permit overlap. No-pad forms omit final short chunks. The padded form fills the final unfinished chunk from the pad source, repeating it as needed, and stops after the final available source/pad result even when it is shorter than `n`. Construction copies `n`, `step`, pad, and source without traversal or callback invocation.
- **Deprecated Synonyms:** fixed-size partition, lazy partition sequence
- **Related:** PartitionProducer, BoundedResult, OwningValue, Vector, CljonicSource, SafeImplicitConversion, NothrowCollectionElement, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `partition(2, vector(1, 2, 3, 4, 5))` yields chunks `Vector{1, 2}`, `Vector{3, 4}` and omits the final short chunk. `partition(3, 2, vector(1, 2, 3, 4))` permits overlapping chunks at source offsets zero and two.

### PartitionProducer
- **Definition:** The finite owning lazy producer returned by `partition`. It owns copies of normalized `n`, normalized `step`, the optional pad, and the source. It performs no source or pad traversal during construction and materializes one bounded owning `Vector<SourceElement, ChunkCapacity>` chunk only when that logical partition element is observed. Each observation and exact count use independent bounded fresh traversals of the source and pad, assume pure callbacks and source/pad values, use no complete partition matrix, result cache, or ring buffer, and preserve the existing callback timing and callback-state rules of supported cljonic producers. The emitted count excludes omitted short no-pad chunks and includes the padded final chunk when applicable.
- **Deprecated Synonyms:** partition sequence, partition chunk producer
- **Related:** Partition, Producer, Vector, OwningValue, BoundedResult, Traversal, LogicalTraversalOrder
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** Observing the first logical element of `partition(3, vector(1, 2, 3, 4))` yields an independently owned `Vector<int, 3>{1, 2, 3}`; observing it again produces a fresh chunk through an independent traversal.

### PartitionAll
- **Definition:** The lazy bounded partitioning free function `partition_all(n, source)` or `partition_all(n, step, source)`. It includes the final nonempty short chunk. It returns an owning finite `PartitionAllProducer` whose logical elements are bounded owning `Vector<SourceElement, ChunkCapacity>` chunks. `ChunkCapacity` is normalized positive `n`, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`. The two-argument form uses `step == n`.
- **Deprecated Synonyms:** partition-all sequence, lazy partition-all sequence
- **Related:** PartitionAllProducer, Partition, PartitionProducer, Producer, Vector, CljonicSource, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `partition_all(2, vector(1, 2, 3, 4, 5))` yields `Vector{1, 2}`, `Vector{3, 4}`, and `Vector{5}`.

### PartitionAllProducer
- **Definition:** The finite owning lazy producer returned by `partition_all`. It owns copies of normalized `n`, normalized `step`, and the source. Construction performs no traversal or callback invocation. It materializes one bounded owning chunk only when observed and counts the exact emitted chunks independently.
- **Deprecated Synonyms:** partition-all chunk producer
- **Related:** PartitionAll, Producer, Vector, OwningValue, BoundedResult, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** Observing `partition_all(3, 2, vector(1, 2, 3, 4))` yields independent chunks at offsets zero and two.

### PartitionBy
- **Definition:** The lazy callback-key partitioning free function `partition_by(callback, source)`. It accepts exactly one pure, non-allocating, non-throwing callback and one capability-compatible cljonic source. It starts a new bounded owning chunk whenever the callback key changes from the previous logically observed source element. It returns an owning finite `PartitionByProducer`; construction performs no source traversal or callback invocation.
- **Deprecated Synonyms:** partition-by sequence, callback-key partition
- **Related:** PartitionByProducer, SourceObservationCapacity, Partition, PartitionAll, Producer, Vector, StableEquality, CljonicSource, LogicalTraversalOrder, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `partition_by([](int value) { return value / 2; }, vector(1, 2, 3, 4))` groups consecutive observations whose callback keys are equal.

### PartitionByProducer
- **Definition:** The finite owning lazy producer returned by `partition_by`. It owns copies of the callback and source and contains no complete partition matrix, key table, result cache, source window cache, or ring buffer. Each logical element is independently materialized as a bounded owning `Vector<SourceElement, SourceObservationCapacity>` chunk. Each traversal invokes callback work once per observed source element to recompute consecutive key boundaries; exact count uses an independent bounded traversal. Map and Set traversal is semantically unordered.
- **Deprecated Synonyms:** partition-by chunk producer
- **Related:** PartitionBy, SourceObservationCapacity, Producer, Vector, OwningValue, BoundedResult, StableEquality, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** Each observation of the first chunk returns a freshly owned bounded Vector using the source's and callback's independently recomputed logical traversal.

### TakeLast
- **Definition:** The trailing-window free function `take_last(count, source)` accepts count first and exactly one cljonic source. It reuses counted `Repeat` integer admission and normalizes nonpositive counts to zero before unsigned conversion. It returns an independently owning bounded `Vector` of the source element type, with collection declared capacity or producer observation-capacity, saturated at the collection maximum. The runtime count does not change the result type or capacity. It returns up to the normalized count of elements from the end of the original bounded observation window, as presented by iteration, or the complete window when the count exceeds or equals its length. Zero, negative, zero-capacity, and actual-empty cases return a typed empty Vector without traversal or callbacks. Producers are observed once within the original window, with existing callback timing and callback-state preservation. Map and Set logical traversal order is semantically unordered; Queue is FIFO, String yields characters, and Map yields MapEntry values. Unsupported sources, invalid counts, wrong arities, and MapEntry inputs are rejected with targeted compile-time diagnostics. The operation is `constexpr`, non-throwing, non-allocating, non-mutating, and uses no RTTI.
- **Deprecated Synonyms:** None
- **Related:** Take, Drop, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, CljonicSource, BoundedResult, Traversal
- **Usage:** Requirements and future architecture, specification, tests, implementation, and documentation
- **Examples:** `take_last(2, vector(1, 2, 3))` returns `Vector<int, 3>` containing `2, 3`; `take_last(0, source)` is empty; `take_last(100, source)` returns the complete observable window.

### TakeWhile
- **Definition:** The active `take_while(predicate, source)` owning finite producer, explicitly approved and independently verified. It copies a cljonic source and predicate without evaluating either, then yields the initial true prefix of the original capped source window. The first false element is examined but excluded, with no later advancement. Each traversal uses fresh predicate state; `count` independently traverses to compute exact output cardinality without caching. Predicate admission follows `FilterFunction`, additionally requiring non-throwing owned copies. Empty traversal and zero cap invoke no callbacks. Source and predicate state owned by value are preserved; authorized referenced/static effects remain shared. Map/Set prefix membership depends on unordered traversal. Capturing predicates are supported; collection-element storage remains conditional on `NothrowCollectionElement`. Producer parameter equality remains unavailable. `has_next` and its exact `has_rest` alias accept producers admitted by `next`. Deferred exact-type next/rest tails and dependent Cycle tails are active under Next after separate explicit implementation approval and verification.
- **Deprecated Synonyms:** None
- **Related:** DropWhile, Producer, CljonicSource, SequenceableProducer, FilterFunction, FiniteObservation, Traversal, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** With source values `1, 2, 4, 1` and predicate `< 3`, traversal yields `1, 2`; exact count is `2`. An always-false predicate yields an empty producer with count `0`.

### DropWhile
- **Definition:** The active `drop_while(predicate, source)` owning finite producer, explicitly approved and independently verified. It copies a cljonic source and predicate without evaluation, skips the initial true prefix, retains the first false element, and yields the remaining original capped window without further predicate calls. Skipping consumes, rather than replenishes, that window. Each traversal uses fresh predicate state; exact `count` requires independent traversal without caching. All-true windows yield empty; empty traversal and zero cap invoke no callbacks. Predicate, source ownership, conditional element storage, unordered Map/Set membership, and authorized external effects follow `TakeWhile`. Producer parameter equality remains unavailable. `has_next` and its exact `has_rest` alias accept producers admitted by `next`. Deferred exact-type next/rest tails and dependent Cycle tails are active under Next after separate explicit implementation approval and verification; tail observation omits output after the original prefix removal, never restarting that removal on the retained suffix.
- **Deprecated Synonyms:** None
- **Related:** TakeWhile, Producer, CljonicSource, SequenceableProducer, FilterFunction, FiniteObservation, Traversal, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** With source values `1, 2, 4, 1` and predicate `< 3`, traversal yields `4, 1`; the predicate is evaluated on `1, 2, 4` only. An always-true predicate yields an empty producer with count `0`.

### Concat
- **Definition:** The `concat(source...)` owning finite lazy Producer that sequentially concatenates zero or more admitted cljonic Collection or Producer sources. Zero sources yield an empty producer; unary concat preserves one source; binary and variadic calls exhaust each source in argument order. It owns copies of every source, preserves inputs, uses no heap allocation or dynamic traversal state, and supports exact bounded count. Source and mixed element domains require cljonic source admission and a nothrow storable lossless common element type. Map and Set traversal order remains semantically unordered.
- **Deprecated Synonyms:** lazy concatenation sequence, hidden lazy sequence
- **Related:** Producer, CljonicSource, Interleave, Traversal, LogicalTraversalOrder, SafeImplicitConversion, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `concat(vector(1, 2), range(10, 13))` yields `1, 2, 10, 11, 12`; `concat()` yields no elements.

### Interleave
- **Definition:** The `interleave(source...)` owning finite Producer that round-robins elements across zero or more admitted cljonic Collection or Producer sources. Zero sources yield an empty producer; one source preserves observation order; two or more sources emit each source position before advancing to the next position and stop at the shortest source. It owns copies of all source values and preserves them. Map and Set traversal order remains semantically unordered. External ranges, containers, arrays, and incompatible element domains are rejected at compile time.
- **Deprecated Synonyms:** lazy interleave sequence, hidden lazy sequence
- **Related:** Producer, CljonicSource, Interpose, Traversal, LogicalTraversalOrder, SafeImplicitConversion
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `interleave(vector(1, 2), vector(10, 20))` yields `1, 10, 2, 20`; `interleave()` yields no elements.

### Interpose
- **Definition:** The active `interpose(separator, source)` owning finite Producer that inserts one copy of the separator between adjacent source elements. It accepts exactly two arguments and one admitted cljonic Collection or Producer source. It emits no separator before the first element or after the last element, preserves source observation order, owns copies of the separator and source, uses no heap allocation or dynamic traversal state, and returns no bounded owning collection. The separator and source elements require one lossless common element type. External ranges, containers, arrays, and unsupported sources are rejected at compile time. Map and Set traversal order remains semantically unordered.
- **Deprecated Synonyms:** lazy interposition sequence, hidden lazy sequence
- **Related:** Producer, CljonicSource, Interleave, Traversal, LogicalTraversalOrder, SafeImplicitConversion, NothrowCollectionElement
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `interpose(',', vector('a', 'b', 'c'))` yields `'a', ',', 'b', ',', 'c'`; `interpose(0, vector(7))` yields `7`; `interpose(0, range(1, 1))` yields no elements.

### Dedupe
- **Definition:** The active `dedupe(source)` owning producer that removes consecutive duplicate values from one cljonic source without creating a bounded owning collection result. It owns a copy of the source, yields in source traversal order, and performs no source traversal or materialization during construction. Source elements require stable, non-throwing equality and no-throwing storage. Fresh count and emptiness observations traverse the bounded output window independently. Complete conversion uses `into`; `fits_into` follows existing preflight semantics. Dedupe producers are valid sources for nested Dedupe calls and source-taking free functions.
- **Deprecated Synonyms:** lazy sequence, hidden lazy sequence
- **Related:** Producer, CljonicSource, SequenceableProducer, StableEqualityComparable, NothrowStableEqualityComparable, Into, FitsInto, Count, IsEmpty, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `dedupe(vector(1, 1, 2, 2, 1))` yields `1, 2, 1`; `dedupe(dedupe(vector(1, 1, 2)))` yields the same consecutive values.

### Distinct
- **Definition:** The `distinct(source)` owning producer that yields each source element once according to stable equality with every earlier yielded element. It admits exactly one capability-compatible `CljonicSource`; `Map`, `Set`, and `MapEntry` are operation-specific exclusions, external ranges and containers, arrays, scalar sources, and other non-cljonic sources are rejected, and producer registration requires no `distinct` source-consumer edit. It owns a copy of the source and performs no traversal or materialization during construction. Source elements require stable, non-throwing equality and no-throwing storage; opaque user-defined equality semantics remain the type author's responsibility. Fresh `count` and `is_empty` traversals are exact over the bounded output window. Complete conversion uses `into` and completeness preflight uses `fits_into`. It is `constexpr`, non-throwing, non-allocating, non-mutating, and has no bounded owning collection result or result-capacity parameter.
- **Deprecated Synonyms:** lazy sequence, hidden lazy sequence
- **Related:** Producer, CljonicSource, SequenceableProducer, StableEqualityComparable, NothrowStableEqualityComparable, Dedupe, Into, FitsInto, Count, IsEmpty, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `distinct(vector(1, 2, 1, 3, 2))` yields `1, 2, 3`; nested `distinct(dedupe(...))` remains a valid producer composition.

### Flatten
- **Definition:** The `flatten(source)` owning finite Producer that recursively traverses admitted nested cljonic sequences in depth-first left-to-right order and incrementally emits one common deduced leaf element type. It admits exactly one capability-compatible `CljonicSource`; `Map`, `Set`, and `MapEntry` are operation-specific exclusions, and producer registration requires no `flatten` source-consumer edit. Strings contribute characters at every nesting level, while scalar nested values are atomic leaves. External ranges and containers, arrays, unsupported nested types, scalar top-level values, and wrong arity are rejected. It owns or otherwise preserves its source according to existing owning-Producer conventions, performs no eager materialization or heap allocation, exposes a compile-time maximum output count, and composes with existing Producer operations and materialization.
- **Deprecated Synonyms:** lazy flatten sequence, hidden lazy flattening, dynamically growing flatten traversal
- **Related:** Producer, CljonicSource, SequenceableProducer, Vector, Queue, String, Into, FitsInto, Count, IsEmpty, Traversal
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `flatten(vector(vector(1, 2), vector(3)))` emits `1, 2, 3`; `flatten(vector(string("ab")))` emits `'a', 'b'`.

### ReduceFunction
- **Definition:** The reduction free function (`reduce`) folding a cljonic source into a single accumulator value. It accepts a copy-constructible reducing function invoked without throwing as `(accumulator, element)` and returning exactly the accumulator type, and it always traverses the source's saturated observed element count (`count(source)` capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`), so an unbounded producer folds over its configured observable traversal cap and the operation always terminates. The no-initial form `reduce(f, source)` requires a statically inspectable function signature, takes the first declared parameter type as the accumulator type, requires the first source element to convert safely to that type, seeds the accumulator from that element, and folds the remaining elements left to right; over an empty source it yields the accumulator type's default value. Each callback parameter must safely accept its corresponding argument, the no-initial form's first source element must safely convert to the accumulator type, and the explicit-initial form's initial value must safely convert to the accumulator type. The explicit-initial form `reduce(f, initial, source)` seeds from the safely convertible initial value and folds every observed element; it is the only form that admits a function whose parameter types cannot be inspected, since the initial value supplies the accumulator type. Each consumed argument position must accept its argument through a safe implicit conversion (an identical type or a value-preserving arithmetic conversion, never narrowing and never crossing into or out of the Boolean, character, enumeration, pointer, or user-defined domains). The source is a `Vector`, `Map`, `Set`, `Queue`, or `String` collection, or a `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, or `DropWhile` producer; standard-library ranges, containers, throwing functions, and unstorable accumulators are rejected at compile time. Map and Set traversal order is semantically unordered. The operation is `constexpr`, non-allocating, non-throwing, and preserves every source value.
- **Deprecated Synonyms:** None
- **Related:** MapFunction, Vector, Map, Set, Queue, String, Range, Repeat, Cycle, Iterate, Repeatedly, Seqable, Traversal, SafeImplicitConversion, NothrowCollectionElement, DefaultElement, CompleteResult
- **Usage:** Requirements, architecture, specification, tests, implementation, and documentation
- **Examples:** `reduce(add_fn, vector(1, 2, 3))` yields `6` from the first element plus the remaining two; `reduce(add_fn, 10, vector(1, 2, 3))` yields `16`; `reduce(add_fn, 0, vector<int, 0>())` yields `0` from the initial value; the no-initial form over an empty source yields the accumulator type's default value.

### CanConj
- **Definition:** The canonical preflight capability predicate (`can_conj`) checking whether all supplied values can be accepted cumulatively, left-to-right, under the paired `conj` rules. Each later value is checked against the intermediate result of earlier insertions; independent checks against the original collection are insufficient. Zero supplied values return true. For `Set` and `Map`, an element or key already present returns true because insertion is a no-op or a value replacement that needs no capacity; for `Vector` and `Queue` the result depends only on remaining capacity. For `String`, both capacity and a valid non-NUL ASCII character are required; invalid characters return false even though runtime `conj` normalizes them to `.`.
- **Deprecated Synonyms:** can_conj, can-conj predicate
- **Related:** Conj, Conjable, CapabilityPredicate, PreflightPredicate, FullState, Vector, Set, Map, Queue, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_conj(s, x)` returns true if `s` is not full or if `s` already contains `x`; `can_conj(m, entry)` is true for a present key or an insertable absent key; `can_conj(q, x)` is true only when the queue has room; `can_conj(text, ch)` requires room and a valid character, and returns false for NUL.

### CanAssoc
- **Definition:** The canonical `Associative` preflight predicate (`can_assoc`) checking whether `assoc` can produce its documented result without key-domain, capacity, or value-domain failure. For multiple key/value pairs, feasibility is cumulative and left-to-right: each pair is checked against the intermediate result of earlier associations, not independently against the original collection. For `Map`, existing keys are valid and new keys require spare capacity; for `Vector`, existing indexes are valid and the logical-count append index is valid only when capacity remains; for `String`, the same index rules apply and the character value must be non-NUL ASCII. Invalid, full-capacity append keys, and invalid String characters return false.
- **Deprecated Synonyms:** can-assoc predicate
- **Related:** Assoc, Associative, CapabilityPredicate, PreflightPredicate, FullState, Map, Vector, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_assoc(m, k, v)` is true for an existing key or an insertable new key; `can_assoc(v, count(v), value)` is true only when capacity remains; `can_assoc(s, count(s), c)` is true only when capacity remains and `c` is a valid character.

### CanAssocIn
- **Definition:** The cumulative preflight for `assoc_in`. `can_assoc_in(collection, path, value)` verifies every Map and Vector level and the final association against the state produced by earlier levels, and returns false for a runtime-invalid path or capacity failure.
- **Deprecated Synonyms:** can-assoc-in predicate
- **Related:** AssocIn, Assoc, CanAssoc, CopyOnModifyCollection, Map, Vector
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `can_assoc_in(root_map, vector("a","b"),42)`

### CharacterIsValid
- **Definition:** The `String` character predicate available as `String<N>::character_is_valid(char)` and the free function `character_is_valid(value)`. The free function accepts non-`bool` integral values and one-character C-strings; an integral value returns false if it is outside the range representable by `char`; a one-character C-string (`char` array of static extent two) returns true only when its second byte is the null terminator and the single character is valid; either form then applies the String rule: NUL is invalid and unsigned byte values greater than `0x7F` are invalid. Unsupported types, and a C-string of any other length, produce a targeted compile-time diagnostic.
- **Deprecated Synonyms:** valid character predicate
- **Related:** String, Conj, CanConj, Assoc
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `character_is_valid('A')`, `character_is_valid(65)`, and `character_is_valid("A")` are true; `character_is_valid(300)`, `character_is_valid('\0')`, `character_is_valid("\0")`, and `character_is_valid(static_cast<char>(0x80))` are false; a floating-point argument, a `const char*`, and a multi-character string literal such as `"AB"` are rejected at compile time.

### Iterate
- **Definition:** A `Producer` and `CljonicSource` whose element type satisfies `NothrowCollectionElement`, owning an initial value and a pure, non-allocating, copy-constructible step callback. `iterate(step, initial)` produces `initial` first and then applies `step` to the previously produced value for each subsequent element. Named functions, lambdas, and function objects are accepted; the factory stores the function or function object, including a copyable function pointer for a named function. The step may be moved from an rvalue during construction when supported, but the resulting producer remains copyable. The callback is not evaluated during construction. `Iterate` uses `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` as its observable traversal cap rather than claiming a finite complete result, may be consumed directly by source-taking free functions, and converts to an owning destination through `into`. Its construction and traversal are constexpr-capable when the supplied arguments are and remain usable at runtime. It is not `Indexed`, is not invocable (`IFn`), and exposes no `contains`, positional retrieval, key-based lookup, or `get`.
- **Deprecated Synonyms:** iterated sequence
- **Related:** Producer, CljonicSource, UnboundedProducer, ProducerMaterialization, PreflightPredicate, CollectionMaximumElementCount, OwningValue
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `iterate([](int value) noexcept { return value < std::numeric_limits<int>::max() ? value + 1 : value; }, 0)` produces an unbounded sequence starting `0, 1, 2, 3, ...` and repeating the maximum `int` once reached, observed only through its configured traversal cap or an explicit destination.

### Repeatedly
- **Definition:** A `Producer` and `CljonicSource` whose element type satisfies `NothrowCollectionElement`, owning a copy-constructible zero-argument step callback that produces a fresh element for every produced value; the step MAY maintain state or produce side effects, mirroring Clojure's `repeatedly`, but MUST NOT throw or allocate when invoked. `repeatedly(step)` is unbounded; `repeatedly(count, step)` produces exactly the normalized count of elements, with an empty result for zero or negative counts, and places the count before the step as in Clojure's `(repeatedly n f)` form. A finite count may have a signed or unsigned integral type other than Boolean or character types, provided its nonnegative type range fits `std::size_t`. Nonpositive counts normalize to zero before unsigned conversion; positive counts are preserved exactly. Boolean, character, floating-point, user-defined, and integral count types whose nonnegative range does not fit are rejected without wrapping or truncation (`REQ-CONV-002E`). Named functions, lambdas, and function objects are accepted; the factory stores the function or function object, including a copyable function pointer for a named function. The step may be moved from an rvalue during construction when supported, but the resulting producer remains copyable. The callback is not evaluated during producer construction. Each traversal invokes a copy of the producer's stored callback, so mutable state stored by value starts from the producer's stored state on each traversal; callback state reached through references or static storage remains shared across traversals. The callback is invoked once per produced element during each materialization; nonpositive counts invoke no callbacks during construction or traversal. The uncounted form uses `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` as its observable traversal cap rather than claiming a finite complete result, may be consumed directly by source-taking free functions, and converts to an owning destination through `into`; the counted form uses its normalized runtime count for materialization. Construction and traversal are constexpr-capable when the supplied arguments are and remain usable at runtime. It is not `Indexed`, is not invocable (`IFn`), and exposes no `contains`, positional retrieval, key-based lookup, or `get`.
- **Deprecated Synonyms:** repeatedly sequence
- **Related:** Producer, CljonicSource, UnboundedProducer, ProducerMaterialization, PreflightPredicate, CollectionMaximumElementCount, OwningValue, Repeat
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `repeatedly(3, []() noexcept { return 7; })` produces the finite sequence `7, 7, 7`; `repeatedly(3, [value = 0]() mutable noexcept { return ++value; })` produces `1, 2, 3` on each traversal of that producer; a callback that captures an external value by reference shares its mutations across traversals. `repeatedly(-2, []() noexcept { return 7; })` produces no values and invokes no callbacks; the uncounted `repeatedly([]() noexcept { return 7; })` is unbounded, observed only through its configured traversal cap or an explicit destination.

### DeterministicOverflowPolicy
- **Definition:** The numeric overflow contract requiring checked fixed-width arithmetic by default, rejection of compile-time-known arithmetic overflow during constant evaluation, and a runtime preflight whose failure yields the documented default without changing inputs. Wrapping and saturating alternatives, when provided, use separately named operations and never replace the default implicitly. Outcomes remain stable, documented, non-allocating, and free of undefined behavior.
- **Deprecated Synonyms:** overflow policy, deterministic overflow behavior
- **Related:** DeterministicBehavior
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** When an arithmetic preflight such as `can_add` returns false, the corresponding default operation returns its documented default and leaves inputs unchanged; wrapping or saturation requires a separately named alternative.

### CheckedArithmeticOperation
- **Definition:** A numeric free-function operation whose operand admission, working type, result type, failure conditions, and matching preflight are explicit parts of its contract. Integer operands may combine only through a lossless statically selected integer working and result type. Floating operands must have one identical supported binary floating-point type. `add<T>()` returns `T{}`, unary `add(x)` returns `x`, binary `add(x,y)` sums, and variadic `add(x,y,& more)` folds left to right. `sub(x)` negates, `sub(x,y)` subtracts, and `sub(x,y,& more)` subtracts left to right; `sub()` is rejected. `mult<T>()` returns `T{1}`, unary `mult(x)` returns `x`, and binary or variadic `mult` multiply left to right. Unary `div(x)` is floating-only and returns `1/x`; binary and variadic `div` divide left to right, preserving integer fixed-width quotient semantics and floating checked division semantics. Binary and variadic forms use one static lossless common result type across the complete operand type list. A known checked failure fails constant evaluation; at runtime the operation returns the value-initialized fallback and leaves operands unchanged.
- **Deprecated Synonyms:** checked numeric operation
- **Related:** NumericPolicy, DeterministicOverflowPolicy, ArithmeticOperandDomain, ArithmeticResultType, PreflightPredicate
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `add` and `div` are checked arithmetic operations; runtime division by zero returns the result type's value-initialized value, while `can_div` returns false for that case.

### ArithmeticOperandDomain
- **Definition:** The compile-time set of type pairs admitted by CheckedArithmeticOperation. The approved domain admits supported integer with supported integer and identical supported binary floating-point with identical supported binary floating-point. Mixed integer/floating, Boolean, character, byte, enum, pointer, and user-defined operands are rejected.
- **Deprecated Synonyms:** arithmetic input domain
- **Related:** CheckedArithmeticOperation, NumericPolicy, DiscreteNumericType, SafeImplicitConversion
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `int` with `unsigned long` is admitted only when a lossless static common integer type exists; `float` with `double` is rejected.

### ArithmeticResultType
- **Definition:** The statically selected destination type of a CheckedArithmeticOperation. Identical integer operand types preserve that type; different integer operand types select the smallest supported built-in integer type containing both complete operand domains, or reject the call when none exists. Identical floating operands preserve their floating type. Runtime values do not select the result type.
- **Deprecated Synonyms:** arithmetic output type
- **Related:** CheckedArithmeticOperation, ArithmeticOperandDomain, DiscreteNumericType, DeterministicOverflowPolicy
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** Same-type `short` addition returns `short`; mixed signed/unsigned arithmetic requires a compile-time result type whose complete domain contains both operand domains.

### IntegerDivisionSemantics
- **Definition:** The signed integer behavior of checked division operations. `div` and `quot` truncate the mathematical quotient toward zero. `rem` uses the truncated quotient and has the dividend's sign. `mod` uses the quotient rounded toward negative infinity and has the divisor's sign. Division by zero and the minimum signed integer divided by negative one are checked failures.
- **Deprecated Synonyms:** integer division contract
- **Related:** CheckedArithmeticOperation, DeterministicOverflowPolicy, ArithmeticResultType, PreflightPredicate
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `quot(-7, 3)` is `-2`, `rem(-7, 3)` is `-1`, and `mod(-7, 3)` is `2`.

## Result and Lifecycle Vocabulary

### OwningValue
- **Definition:** A self-contained cljonic value whose validity does not depend on another value, temporary, external storage, hidden borrowed state, or hidden result cache.
- **Deprecated Synonyms:** owning value, self-contained value
- **Related:** NonOwningView, CopyOnModifyCollection, PersistentValueSemantics, Regex
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Collection values, string values, regex values, map-entry values, and producer parameters are owning values.

### NonOwningView
- **Definition:** A read-only observation of an existing cljonic value that does not own storage, does not extend source lifetime, and does not allow source mutation. A NonOwningView is not an owning cljonic result and MUST NOT be returned by a public semantic cljonic free function; it MAY be returned only by an explicitly identified collection-owned C++ interoperability accessor or equivalent const logical-range interoperability mechanism governed by the interoperability requirements, or used internally without escaping the operation.
- **Deprecated Synonyms:** non-owning view, borrowed view
- **Related:** OwningValue, ReadOnlyInteropAccessor, ContiguousConstView, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A collection-owned interoperability accessor returns a non-owning view whose validity is limited by the source lifetime and invalidation rules.

### CompleteResult
- **Definition:** The full result defined by an operation's contract.
- **Deprecated Synonyms:** full result
- **Related:** BoundedPrefixResult, PreflightPredicate
- **Usage:** Requirements, specification, tests, and documentation
- **Examples:** When `fits_into` is true, the corresponding materialization operation returns a complete result.

### BoundedPrefixResult
- **Definition:** A bounded result that intentionally contains only a deterministic prefix or reduced subset because the complete result could not fit under the documented capacity or result policy.
- **Deprecated Synonyms:** partial result, prefix result
- **Related:** CompleteResult, PartialResult, PreflightPredicate, EffectiveBoundedPrefixBoundary
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** An over-capacity `into` operation may return a bounded-prefix result when its preflight indicates non-fit.

### EffectiveBoundedPrefixBoundary
- **Definition:** The adjusted exclusive endpoint a producer normalizes to when its requested result is an oversized finite form, marking where its bounded-prefix result ends.
- **Deprecated Synonyms:** effective endpoint boundary, adjusted exclusive end
- **Related:** BoundedPrefixResult
- **Usage:** Architecture, specification, and documentation
- **Examples:** An oversized finite Range normalizes its effective exclusive end to the EffectiveBoundedPrefixBoundary after its bounded prefix.

### DefaultReturningResult
- **Definition:** A documented default value result used when an operation cannot produce its requested result. The approved but unimplemented explicit conversion API returns a destination-specific fallback on normal-mode failure; the fallback may also be a valid successful result and therefore does not by itself prove failure. Diagnostic-mode conversion failure is a documented non-returning exception.
- **Deprecated Synonyms:** default result, sentinel-return result
- **Related:** DefaultElement, CheckedFailureResult, TryResult, ProbeFirstAccess, ExplicitConversion, ConversionDiagnosticMode
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** `get` on a missing key returns a default-returning result according to its contract.

### TryResult
- **Definition:** A bounded, repository-owned, stack-only aggregate result carrying a candidate value `T` and an explicit presence state. The public aggregate remains suitable for C++ structured binding and has no implicit conversion to `T`. A present candidate is present even when its value equals `T{}`; absence is represented only by the explicit presence state. It is the presence-bearing alternative to a `DefaultReturningResult`, not a replacement for `CheckedFailureResult`. Its storage and copy rules are operation-specific and must satisfy the existing owning-value, collection-element, and no-throw constraints.
- **Deprecated Synonyms:** presence wrapper, optional result, expected result
- **Related:** DefaultReturningResult, CheckedFailureResult, Present, Deref, Fallback, OwningValue, NothrowCollectionElement, PreflightPredicate
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `TryResult<MapEntry<K, V>>{entry, true}` is present; `TryResult<T>{T{}, false}` is absent; neither `T{}` equality nor fallback value equality determines presence.

### TryNth
- **Definition:** The presence-carrying positional lookup free function `try_nth(source, index)`. It accepts exactly the admitted source and integral-index domain of `nth(source, index)`. A valid lookup returns `TryResult<T>` with presence true and the exact candidate; an invalid index returns `T{}` with presence false. `std::tuple` and `std::pair` inputs return `TryResult<Variant<...>>` using the same normalized, deduplicated member alternatives as `nth`. A present default-valued candidate remains present. `try_nth` has no fallback argument and introduces no synthetic preflight.
- **Deprecated Synonyms:** none
- **Related:** Nth, TryResult, Present, Deref, DefaultElement, TryLookupSequenceFamily
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_nth(vector(10, 20), 1)` is present with candidate `20`; `try_nth(vector(10, 20), 9)` is absent with candidate `0`.

### HasFind
- **Definition:** The presence predicate `has_find(map, key)` for the admitted Map lookup domain. It reports whether `find(map, key)` can locate a matching entry, independent of whether the entry fields equal their default values.
- **Deprecated Synonyms:** none
- **Related:** Find, Contains, TryFind, Map, MapEntry
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_find(hash_map(1, 100, 2, 200), 2)` is true; `has_find(hash_map(1, 100), 9)` is false.

### HasGet
- **Definition:** The presence predicate `has_get(collection, key)` for an admitted Lookup or Indexed collection. It reports whether the collection contains or can index the key without retrieving or comparing the candidate value.
- **Deprecated Synonyms:** none
- **Related:** Contains, Lookup, Indexed
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_get(vector(10, 20), 1)` is true; `has_get(vector(10, 20), 9)` is false.

### HasGetIn
- **Definition:** The presence predicate `has_get_in(root, path)` for an admitted nested Map, Set, Vector, or String lookup path. It reports whether every path position resolves completely.
- **Deprecated Synonyms:** none
- **Related:** GetIn, Contains, Map, Set, Vector, String
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_get_in(root, vector(1, 2))` is true only when the complete nested path resolves.

### HasLast
- **Definition:** The presence predicate `has_last(source)` for an admitted collection, producer, or MapEntry domain. It reports whether `last(source)` has an observable result.
- **Deprecated Synonyms:** none
- **Related:** Last, HasFirst, SequenceableCollection, CljonicProducer, MapEntry
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_last(vector(10, 20))` is true; `has_last(Vector<int, 4>{})` is false.

### HasNth
- **Definition:** The presence predicate `has_nth(source, index)` for admitted `CljonicSource`, `std::tuple`, and `std::pair` domains. It reports whether the runtime position is present without selecting or constructing the candidate result.
- **Deprecated Synonyms:** none
- **Related:** Nth, TryNth, TryResult, PreflightPredicate
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_nth(vector(10, 20), 1)` is true; `has_nth(vector(10, 20), 9)` is false.

### HasPeek
- **Definition:** The presence predicate `has_peek(collection)` for admitted Vector and Queue values. It reports whether the collection has a logical front or last element.
- **Deprecated Synonyms:** none
- **Related:** Peek, TryPeek, Vector, Queue, PreflightPredicate
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `has_peek(vector(10, 20))` is true; `has_peek(Vector<int, 4>{})` is false.

### TryPeek
- **Definition:** The presence-carrying stack/queue access free function `try_peek(collection)`. It admits only `Vector<T, N>` and `Queue<T, N>`. A nonempty Vector returns `TryResult<T>` containing its last logical element; a nonempty Queue returns `TryResult<T>` containing its front logical element. Empty and zero-capacity inputs return `TryResult<T>{T{}, false}`. A present candidate equal to `T{}` remains present; absence is explicit and never inferred from candidate equality. Extraction follows `present` and `deref`; the operation is constexpr, noexcept, non-allocating, non-mutating, preserving input, and uses no RTTI.
- **Deprecated Synonyms:** none
- **Related:** Peek, Vector, Queue, TryResult, Present, Deref, DefaultElement
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_peek(vector(10, 20))` is present with candidate `20`; `try_peek(queue(10, 20))` is present with candidate `10`; `try_peek(Vector<int, 4>{})` is absent with candidate `0`.

### TryLookupSequenceFamily
- **Definition:** The presence-carrying lookup and sequence family comprising `try_get`, `try_get_in`, `try_first`, `try_last`, `try_nth`, `try_ffirst`, `try_fnext`, `try_nfirst`, and `try_some`. Each function preserves the admitted domain and candidate semantics of its corresponding convenience function while replacing default-only absence with an explicit `TryResult<T>`. Existing preflights such as `contains`, `has_first`, `has_fnext`, `has_nfirst`, and `has_some` remain independently useful and may share a presence decision.
- **Deprecated Synonyms:** lookup presence family, try sequence family
- **Related:** TryResult, TryFind, Present, Deref, Fallback, Lookup, Indexed, Seqable
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `try_get(m, key)`, `try_get_in(root, path)`, `try_first(source)`, `try_last(source)`, `try_nth(source, index)`, `try_ffirst(source)`, `try_fnext(source)`, `try_nfirst(source)`, and `try_some(predicate, source)`.

### Present
- **Definition:** The convenience presence predicate `present(result)` for a `TryResult<T>`. It returns the aggregate's explicit presence state and does not inspect or compare the candidate value. When `operator bool()` is provided, it is equivalent to `Present` semantics. `Present` is distinct from a preflight predicate: it reports the already-computed result, while `contains`, `has_*`, and `can_*` may independently measure feasibility or lookup presence before or alongside an operation.
- **Deprecated Synonyms:** present query, has value
- **Related:** TryResult, TryFind, PreflightPredicate, Deref, Fallback
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `present(try_find(m, key))` is true for a stored entry and false for an absent key, regardless of whether the entry equals `T{}`.

### Deref
- **Definition:** The presence-result extraction operation `deref(result)` and `deref(result, fallback)`. For a present result, both overloads return the candidate value. For an absent result, `deref(result)` returns `T{}` and `deref(result, fallback)` returns exactly the supplied fallback after the operation's approved safe implicit conversion to `T`. `Deref` does not infer presence from candidate equality and has no implicit effect that unwraps a `TryResult<T>` into `T`.
- **Deprecated Synonyms:** unwrap, extraction
- **Related:** TryResult, Present, Fallback, DefaultElement, SafeImplicitConversion
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `deref(try_find(m, key))` returns the stored entry or `MapEntry<K, V>{}`; `deref(try_find(m, key), fallback_entry)` returns the stored entry or converted fallback.

### Fallback
- **Definition:** A caller-supplied value returned explicitly by the two-argument presence-result extraction operation `deref(result, fallback)` when the `TryResult<T>` is absent. It is a convenience extraction input, not the presence flag, and must satisfy the operation-specific `SafeImplicitConversion` policy for conversion to `T`. A present result ignores the fallback; a present candidate equal to `T{}` remains present and is returned unchanged. Fallback conversion failures are compile-time or operation-documented failures, never inferred absence.
- **Deprecated Synonyms:** explicit fallback, extraction fallback
- **Related:** Deref, TryResult, Present, SafeImplicitConversion, DefaultElement
- **Usage:** Requirements, architecture, specifications, tests, implementation, and documentation
- **Examples:** `deref(try_find(m, missing_key), fallback_entry)` returns `fallback_entry` as a `MapEntry<K, V>` when the key is absent.

### CheckedFailureResult
- **Definition:** A documented non-throwing, non-allocating failure outcome indicating an operation could not complete successfully under the library's failure model.
- **Deprecated Synonyms:** checked failure, explicit failure result
- **Related:** DefaultReturningResult, DeterministicBehavior, NoExceptionConstraint, Regex
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** Runtime Regex construction through `re_pattern` returns its documented tagged failure state for an invalid pattern. Explicit conversions instead return destination values with normal-mode fallbacks or stop in diagnostic mode; they do not return checked-result wrappers.

### PreflightPredicate
- **Definition:** A non-throwing, non-allocating predicate that measures the same completion and failure conditions as its paired operation. The approved but unimplemented explicit conversion preflights agree with their conversion for the same source value and policy, and do not change diagnostic state or invoke the failure handler. `fits_into(destination, source)` tests whether the complete source can be inserted under the destination's insertion semantics, accounting for Set duplicates and Map key replacements rather than treating every source value as capacity growth. It is false for an UnboundedProducer regardless of its capped observable count, and for a finite source whose complete consumption exceeds its approved traversal bound, even if duplicates or replacements avoid capacity growth; it never inspects an unobservable suffix. Value-sensitive preflight may evaluate producer callbacks; without shared realization caching, its prediction depends on the later operation observing the same values.
- **Deprecated Synonyms:** preflight check, capability precheck
- **Related:** CompleteResult, BoundedPrefixResult, ProbeFirstAccess
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** `fits_into`, `can_add`, and `has_next` are preflight predicates when they govern completion semantics.

### LifecycleClassification
- **Definition:** The explicit API-surface status assigned to each public function under review: candidate, deferred, excluded, or requirements-backed.
- **Deprecated Synonyms:** lifecycle status, API classification
- **Related:** RequirementsBacked
- **Usage:** Requirements, architecture, specification governance, and documentation
- **Examples:** A function can remain candidate during feasibility review and becomes requirements-backed only after governing requirements are approved.

### RequirementsBacked
- **Definition:** A lifecycle classification indicating a function's public scope, governing behavior, and resource constraints are approved by stable requirements.
- **Deprecated Synonyms:** requirements backed, approved-by-requirements
- **Related:** LifecycleClassification, CandidateStatus, DeferredStatus, ExcludedStatus
- **Usage:** Requirements, architecture, specification governance, and documentation
- **Examples:** A requirements-backed function may still need detailed overload and diagnostics design, but it is already part of supported scope.

### CandidateStatus
- **Definition:** A lifecycle classification indicating a function is feasible and under review, but not approved supported behavior.
- **Deprecated Synonyms:** candidate, in-review status
- **Related:** LifecycleClassification, RequirementsBacked, DeferredStatus, ExcludedStatus
- **Usage:** Requirements, architecture, specification governance, and documentation
- **Examples:** Vocabulary presence alone does not move a candidate function into supported behavior.

### DeferredStatus
- **Definition:** A lifecycle classification indicating a function is intentionally postponed because required scope or governing requirements are not yet complete.
- **Deprecated Synonyms:** deferred, postponed status
- **Related:** LifecycleClassification, CandidateStatus, RelationModel
- **Usage:** Requirements, architecture, specification governance, and documentation
- **Examples:** Relational operations can be deferred until a complete relation model is approved.

### ExcludedStatus
- **Definition:** A lifecycle classification indicating a function is outside cljonic scope or incompatible with the project boundary and semantic model.
- **Deprecated Synonyms:** excluded, out-of-scope status
- **Related:** LifecycleClassification, CandidateStatus
- **Usage:** Requirements, architecture, specification governance, and documentation
- **Examples:** Runtime macro or reflection features can be excluded by boundary requirements.

### StandardViewType
- **Definition:** A read-only non-owning view type aligned with standard C++ view conventions and cljonic lifetime rules, used only as an explicitly identified collection interoperability representation. StandardViewType is optional, does not imply that every collection has one contiguous view, and MUST NOT be returned by a public semantic cljonic free function.
- **Deprecated Synonyms:** standard view, standard span-style view
- **Related:** NonOwningView, ReadOnlyInteropAccessor, ContiguousConstView, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A read-only interoperability accessor may expose a standard view type that cannot outlive its source; semantic operations still return owning cljonic results.

### UnboundedProducer
- **Definition:** An explicit producer value with no finite caller-independent complete-result bound, requiring bounded materialization semantics. It reports false from `is_finite()` and has ordinary const traversal capped by `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`; that count is an observable traversal bound, not a complete cardinality.
- **Deprecated Synonyms:** infinite producer, open-ended producer
- **Related:** ProducerMaterialization, PreflightPredicate
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** Unbound forms of `range`, `repeat`, `cycle`, `iterate`, and `repeatedly` are unbounded producers until bounded by destination materialization.

### ProducerMaterialization
- **Definition:** The explicit process of folding a producer's values into a copy of a selected bounded Vector, Set, Map, Queue, or String under its insertion semantics. `fits_into` determines whether the complete source can be inserted; `into` processes the source prefix ending before the first insertion requiring unavailable capacity. Duplicates and matching-key replacements consume no capacity, so source count need not equal result count growth. Invalid String characters normalize at runtime and are rejected during constant evaluation. Complete materialization covers the entire finite result, not merely a capped observation. Unbounded producers and finite sources whose complete consumption exceeds their approved traversal bounds never satisfy complete-result preflight, even when duplicates or replacements avoid capacity growth; no unobservable suffix is inspected.
- **Deprecated Synonyms:** producer realization, producer into-materialization
- **Related:** UnboundedProducer, PreflightPredicate, ProducerIteration
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** `into(destination, producer)`, preflighted by `fits_into(destination, producer)`, defines producer materialization completeness.

### ProducerIteration
- **Definition:** The ordinary const traversal of a producer's elements from `begin()` to `end()`, bounded by `count()`. For an UnboundedProducer, the configured count is the observable traversal cap rather than a complete result cardinality. ProducerIteration is distinct from ProducerMaterialization, which folds those values into an owning bounded result under the destination's insertion semantics.
- **Deprecated Synonyms:** producer iteration, producer traversal
- **Related:** ProducerMaterialization, UnboundedProducer
- **Usage:** Architecture, specification, and documentation
- **Examples:** Ordinary const `begin()`/`end()` observation visits a producer's elements within its count bound without invoking ProducerMaterialization; `into` separately copies produced elements into an owning destination.

### RelationModel
- **Definition:** The explicit model that must define row representation, capabilities, duplicate semantics, nested-result representation, traversal order, capacity arithmetic, preflight, and bounded failure behavior before relational operations are supported.
- **Deprecated Synonyms:** relational model, map/set relation contract
- **Related:** LifecycleClassification, DeferredStatus
- **Usage:** Requirements, architecture, specification, tests, and documentation
- **Examples:** `REQ-FN-024` and `REQ-FN-030` approve the relation model governing `index`, `project`, `rename`, and `join`; requirements approval alone does not establish implementation readiness.

### StatePredicate
- **Definition:** A predicate whose canonical naming uses `is_` to express a state or adjectival condition.
- **Deprecated Synonyms:** `is_` predicate
- **Related:** VerbPredicate
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** `is_empty`, `is_zero`, and `is_subset` are state predicates.

### IsZero
- **Definition:** The public `is_zero(x)` state predicate that accepts exactly one supported integral scalar and returns true exactly when the value is zero.
- **Deprecated Synonyms:** zero predicate, numeric zero check
- **Related:** StatePredicate, IsPositive, IsNegative, IsEven, IsOdd, ArithmeticOperandDomain
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_zero(0)` is true; `is_zero(1)` is false.

### IsPositive
- **Definition:** The public `is_positive(x)` state predicate that accepts exactly one supported integral scalar and returns true exactly when the value is greater than zero.
- **Deprecated Synonyms:** positive predicate, numeric positive check
- **Related:** StatePredicate, IsZero, IsNegative, IsEven, IsOdd, ArithmeticOperandDomain
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_positive(1)` is true; `is_positive(0)` is false.

### IsNegative
- **Definition:** The public `is_negative(x)` state predicate that accepts exactly one supported integral scalar and returns true exactly when the value is less than zero.
- **Deprecated Synonyms:** negative predicate, numeric negative check
- **Related:** StatePredicate, IsZero, IsPositive, IsEven, IsOdd, ArithmeticOperandDomain
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_negative(-1)` is true; `is_negative(0)` is false.

### IsEven
- **Definition:** The public `is_even(x)` state predicate that accepts exactly one supported integral scalar and returns true exactly when the value is divisible by two.
- **Deprecated Synonyms:** even predicate, numeric parity check
- **Related:** StatePredicate, IsZero, IsPositive, IsNegative, IsOdd, ArithmeticOperandDomain
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_even(4)` is true; `is_even(3)` is false.

### IsOdd
- **Definition:** The public `is_odd(x)` state predicate that accepts exactly one supported integral scalar and returns true exactly when the value is not divisible by two.
- **Deprecated Synonyms:** odd predicate, numeric parity check
- **Related:** StatePredicate, IsZero, IsPositive, IsNegative, IsEven, ArithmeticOperandDomain
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `is_odd(3)` is true; `is_odd(4)` is false.

### Min
- **Definition:** The public `min(x₁, …, xₙ)` integral scalar selection free function. Unary calls return the operand unchanged; binary and variadic calls select the least value in the lossless common integral comparison type for the complete operand type list. Ties return the earliest operand's value.
- **Deprecated Synonyms:** minimum, scalar minimum
- **Related:** Max, ArithmeticOperandDomain, ArithmeticResultType, SafeImplicitConversion, FreeFunction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `min(3)` is `3`; `min(3, 1, 2)` is `1`; `min(1, 1L, 2)` returns the earliest `1` converted to the statically selected common type.

### Max
- **Definition:** The public `max(x₁, …, xₙ)` integral scalar selection free function. Unary calls return the operand unchanged; binary and variadic calls select the greatest value in the lossless common integral comparison type for the complete operand type list. Ties return the earliest operand's value.
- **Deprecated Synonyms:** maximum, scalar maximum
- **Related:** Min, ArithmeticOperandDomain, ArithmeticResultType, SafeImplicitConversion, FreeFunction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `max(3)` is `3`; `max(3, 1, 2)` is `3`; `max(1, 1L, 2)` returns the earliest `1` converted to the statically selected common type.

### KeyFunction
- **Definition:** The callback used by key-selection APIs to derive an admitted numeric key from each candidate. The callback is invoked without materializing or caching candidates and is governed by the admitted numeric comparison and safe-conversion contracts.
- **Deprecated Synonyms:** key callback, numeric key function
- **Related:** MinKey, MaxKey, Compare, ArithmeticOperandDomain, SafeImplicitConversion, FreeFunction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** In `min_key(k, x₁, …, xₙ)` and `max_key(k, x₁, …, xₙ)`, `k(candidate)` produces the candidate's numeric key.

### MaxKey
- **Definition:** The public `max_key(k, x₁, …, xₙ)` selection free function. Unary calls return `x`; binary and variadic calls compare numeric keys produced by invoking `k` once per candidate, using the numeric comparison domain of `Compare`. The candidate with the greatest key is returned unchanged. Ties use comparison equivalence and return the last candidate; candidate values need not be equality-comparable.
- **Deprecated Synonyms:** maximum by key, numeric key maximum
- **Related:** Max, Compare, ArithmeticOperandDomain, SafeImplicitConversion, FreeFunction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `max_key([](const auto value) noexcept { return value.length(); }, first, second)` returns the candidate whose key is greatest; tied keys return the later candidate.

### MinKey
- **Definition:** The public `min_key(k, x₁, …, xₙ)` selection free function. Unary calls return `x`; binary and variadic calls compare numeric keys produced by invoking `k` once per candidate, using the numeric comparison domain of `Compare`. The candidate with the least key is returned unchanged. Ties use comparison equivalence and return the last candidate; candidate values need not be equality-comparable.
- **Deprecated Synonyms:** minimum by key, numeric key minimum
- **Related:** Min, Compare, ArithmeticOperandDomain, SafeImplicitConversion, FreeFunction
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `min_key([](const auto value) noexcept { return value.length(); }, first, second)` returns the candidate whose key is least; tied keys return the later candidate.

### VerbPredicate
- **Definition:** A readable direct-verb predicate name used when the predicate naturally expresses an action-like test.
- **Deprecated Synonyms:** direct-verb predicate
- **Related:** StatePredicate
- **Usage:** Requirements, specification, implementation, tests, and documentation
- **Examples:** `contains`, `starts_with`, `ends_with`, and `includes` are verb predicates.

## Supporting Vocabulary

### EmbeddedConstraint
- **Definition:** The platform constraint set that assumes embedded targets with bounded resources and therefore prioritizes fixed capacity, predictable execution, and explicit profiles.
- **Deprecated Synonyms:** embedded constraint, embedded system constraint
- **Related:** StaticInspectableStorage, NoHeapConstraint, NoExceptionConstraint, NoRttiConstraint, SingleThreadedExecutionModel, DeterministicBehavior
- **Usage:** Architecture, specification, implementation, and documentation
- **Examples:** Collection APIs use fixed-capacity storage and avoid runtime allocation on strict profiles.

### NoHeapConstraint
- **Definition:** The rule that cljonic code never allocates from or deallocates to the heap, directly or transitively. User code is assumed to meet the same hard no-heap obligation; cljonic cannot generally verify arbitrary user code. The rule covers construction, update, lookup, traversal, transformation, failure handling, and destruction, including standard-library and dependency behavior invoked by cljonic.
- **Deprecated Synonyms:** no heap allocation, no-heap rule
- **Related:** EmbeddedConstraint, StaticInspectableStorage, DeterministicBehavior
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** Verification gates prohibit forbidden allocation APIs and bounded collections store data without dynamic allocation.

### NoExceptionConstraint
- **Definition:** The rule that cljonic code never throws and does not depend on exception-based control flow. User code is assumed to meet the same hard non-throwing obligation; cljonic cannot generally verify arbitrary user code.
- **Deprecated Synonyms:** no exceptions, non-throwing rule
- **Related:** EmbeddedConstraint, SentinelBasedAccess, DeterministicBehavior
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** Missing access returns documented default values instead of throwing; unsuccessful operations use their documented preflight/default/bounded-result or checked-result mechanism, or compile-time rejection when applicable, without process termination.

### NoMutationConstraint
- **Definition:** The rule that cljonic semantic operations, read-only traversal mechanisms, and supported callbacks supplied to higher-order operations MUST NOT mutate input collection values or expose a mutable path to source storage. Copy-on-modify operations satisfy this constraint by returning independent owning results.
- **Deprecated Synonyms:** no input mutation, read-only mutation rule
- **Related:** ReferentialTransparency, PersistentValueSemantics, DeterministicBehavior, NoHeapConstraint, ConstRangeTraversal, ReadOnlyInteropAccessor
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A traversal may inspect a collection through const access, while `assoc` returns a changed copy and leaves its input unchanged.

### CollectionMaximumElementCount
- **Definition:** The compile-time configuration boundary that sets the maximum element count allowed for cljonic collections. The current preprocessor macro `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` is one configuration mechanism that exposes this boundary.
- **Deprecated Synonyms:** collection max element count, maximum collection element count, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT macro
- **Related:** CapacityConstruction, StaticInspectableStorage, EmbeddedConstraint, DeterministicBehavior
- **Usage:** Architecture, specification, implementation, build, and documentation
- **Examples:** A project can set the boundary by defining `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` before including cljonic headers or from compiler/build flags; a collection declaration above it is a CompileTimeFailure.

### DeterministicBehavior
- **Definition:** The requirement that equal explicit inputs, arguments, and fixed configuration produce equivalent results, failure modes, and profile-selected semantics.
- **Deprecated Synonyms:** deterministic semantics, deterministic execution
- **Related:** EmbeddedConstraint, NoHeapConstraint, NoExceptionConstraint, ReferentialTransparency
- **Usage:** Architecture, specification, tests, and documentation
- **Examples:** Full-capacity `conj` returns the unchanged value deterministically, and invalid runtime regex construction returns the documented tagged checked-failure result.

### HeaderOnlyDistribution
- **Definition:** The packaging model in which the library is delivered as headers only, with development sources organized separately from the generated distribution artifact. The generated AmalgamatedHeader exposes the distributable library through one public include.
- **Deprecated Synonyms:** header-only, header-only library
- **Related:** AmalgamatedHeader
- **Usage:** Architecture, implementation, build, and documentation
- **Examples:** Production implementation units live as headers and are combined into a distributable single-header output.

### AmalgamatedHeader
- **Definition:** The generated single-header distribution artifact assembled from the per-function production headers that remain the source of truth during development.
- **Deprecated Synonyms:** amalgamated header, single-header distribution
- **Related:** HeaderOnlyDistribution
- **Usage:** Implementation, build, tests, and documentation
- **Examples:** Build automation regenerates the distributable header from the production header tree.

### CompileTimeFailure
- **Definition:** A result classification indicating an operation or construction is rejected during compilation rather than producing a runtime value. For the approved but unimplemented explicit conversion API, a failed conversion required to be a constant expression fails compilation; a call not required to be constant-evaluated follows runtime mode even when its input is a literal.
- **Deprecated Synonyms:** compile-time failure, compile-time rejection
- **Related:** CapacityConstruction, CheckedFailureResult
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** An oversized Vector initializer and an oversized finite Range constructed in a constexpr context are both CompileTimeFailure outcomes.

### RejectionDiagnostic
- **Definition:** A targeted compile-time diagnostic for any public free function whose supported domain is closed and expressible through named capability concepts — present or added later. Primary admission remains concept-based; the RejectionDiagnostic is a diagnostic overload constrained on the negation of the admission gate, provided for each supported arity, that never returns a value and is never a supported call target. It exists so that an argument outside the supported domain fails with a single targeted diagnostic that names the operation, the rejected operand types, and the violated domain rule, instead of a list of rejected concept candidates. Message content states the meaning and the violated constraint rather than depending on compiler-specific wording. Compile-time detection of domain support uses the named admission concepts and their `*_admissible_v` predicates, never callability detection such as `requires { call(...) }`. The obligation is universal and future-binding: a fallback is provided wherever a distinct overload can be formed that is viable only for a rejected call, and where none can (a domain gated before any call candidate is considered, or no sibling candidate exists) a documented exclusion is recorded instead and the single named constraint diagnostic is accepted.
- **Deprecated Synonyms:** diagnostic fallback, rejection fallback, diagnostic overload, targeted rejection diagnostic
- **Related:** CompileTimeFailure, CapacityConstruction, Equal, NotEqual, Variant, Assoc, Conj, Contains, Lookup, SequenceableCollection, Dissoc, Disj, Peek, Pop, CanAssoc, CanConj, StatePredicate, ProducerMaterialization, FitsInto
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `equal(1.0, 1.0)`, `equal(vector<int, 2>(1), 1)`, and `not_equal(1.0, 1.0)` each resolve to a diagnostic overload whose `static_assert` names the operation and the violated equality-domain rule; the valid overloads are still selected for admitted operands. The collection primitives (`assoc`, `conj`, `get`, `contains`, `count`, `dissoc`, `disj`, `peek`, `pop`, `can_assoc`, `can_conj`, `is_empty`, `into`, `fits_into`) carry the same obligation, each with a fallback where its rejection surface admits one.

### DiagnosticMessageLabel
- **Definition:** The fully-qualified opening label of every targeted compile-time diagnostic message in the library source: `cljonic::` followed by the public free-function or class-template name and a colon, for example `cljonic::conj:` or `cljonic::Vector:`, followed by a plain-language statement of the violated constraint. DiagnosticMessageLabel applies to every `static_assert` message the library emits — including the class-internal capacity, initializer-count, constructor, range/view, and static-extent assertions — not only to the closed-domain RejectionDiagnostic and SourceConstructionDiagnostic fallbacks. Where a rejection carries no message, because a class-template constraint already fails with one named compiler diagnostic, there is no label to check. The label is a governance property of message text, not an observable behaviour of an operation.
- **Deprecated Synonyms:** diagnostic prefix, message prefix, diagnostic label
- **Related:** RejectionDiagnostic, SourceConstructionDiagnostic, CompileTimeFailure, CapacityConstruction
- **Usage:** Requirements, architecture, implementation, tests, and documentation
- **Examples:** `cljonic::Vector: initializer count exceeds the declared capacity` opens the Vector initializer-count diagnostic, and `cljonic::conj: the first argument must be a Vector, a Set, a Map, a Queue, or a String.` opens the conj rejection diagnostic, while the same Vector class previously opened its class-internal assertions with a bare `Vector ` and no delimiter.

## Behavioral Specification Vocabulary

### CapacityConstruction
- **Definition:** The construction contract that supports both literal-deduced and explicit-capacity creation. Oversized explicit-capacity initializers and declared capacities above CollectionMaximumElementCount are CompileTimeFailure outcomes; the latter diagnostic identifies both the declared capacity and configured maximum.
- **Deprecated Synonyms:** collection construction pattern, explicit-capacity construction, literal-deduced construction
- **Related:** CollectionMaximumElementCount, CompileTimeFailure, CopyOnModifyCollection
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** Explicit-capacity empty construction is valid, but an initializer count that exceeds capacity is a compile-time failure.

### ClosedNominalCollectionDomain
- **Definition:** The fixed set of types eligible for cljonic collection recognition: Vector, Map, Set, Queue, and String. Standard containers, external containers, and third-party types cannot enter this domain through structural similarity.
- **Deprecated Synonyms:** closed collection domain, nominal collection domain
- **Related:** NominalCollectionRecognition, CollectionKind, Vector, Map, Set, Queue, String
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `std::vector<int>` is not a member of the ClosedNominalCollectionDomain even if it provides operations similar to Vector.

### NominalCollectionRecognition
- **Definition:** The two-stage recognition model in which a type must first be admitted by cljonic-owned traits before an operation evaluates structural capabilities.
- **Deprecated Synonyms:** nominal admission, collection identity gate
- **Related:** ClosedNominalCollectionDomain, CollectionKind
- **Usage:** Architecture, implementation, and tests
- **Examples:** `cljonic_collection<T>` depends on cljonic-owned trait admission rather than matching an external container structurally.

### CollectionKind
- **Definition:** The closed discriminant used by nominal traits and concepts to distinguish the supported collection families.
- **Deprecated Synonyms:** collection category, nominal collection kind
- **Related:** ClosedNominalCollectionDomain, NominalCollectionRecognition, ProducerKind
- **Usage:** Architecture, implementation, and tests
- **Examples:** A collection trait classifies an admitted type as vector, map, set, queue, or string.

### ProducerKind
- **Definition:** The closed discriminant used by nominal producer traits and concepts to distinguish supported producer families.
- **Deprecated Synonyms:** producer category, nominal producer kind
- **Related:** ProducerConcept, CljonicProducer, CljonicRange, CljonicRepeatedly, Producer, CollectionKind
- **Usage:** Architecture, implementation, and tests
- **Examples:** A producer trait classifies an admitted type as range, repeat, cycle, iterate, or repeatedly in the current active slice.

### CollectionConcept
- **Definition:** A C++20 concept that gates a type on its cljonic nominal collection identity (admission to the ClosedNominalCollectionDomain), rather than on structural similarity to an external container.
- **Deprecated Synonyms:** nominal concept, public nominal concept
- **Related:** ClosedNominalCollectionDomain, NominalCollectionRecognition, CollectionKind, CapabilityConcept, CljonicCollection, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicCollection<T>` is a CollectionConcept that depends on cljonic-owned trait admission.

### ProducerConcept
- **Definition:** A C++20 concept that gates a type on its cljonic nominal producer identity, parallel to CollectionConcept but admitted through the producer domain and ProducerKind classification rather than the ClosedNominalCollectionDomain.
- **Deprecated Synonyms:** producer concept, nominal producer concept
- **Related:** Producer, ProducerKind, CljonicProducer, CljonicRange, CljonicSource, CollectionConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicProducer<T>` is a ProducerConcept that depends on cljonic-owned producer trait admission.

### VariantConcept
- **Definition:** A C++ concept category for nominal admission of `cljonic::Variant` types through cljonic-owned variant traits, distinct from collection and producer identity.
- **Deprecated Synonyms:** nominal variant concept
- **Related:** Variant, CljonicVariant, CollectionConcept, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicVariant<T>` implements the VariantConcept admission gate for the closed `cljonic::Variant` value family.

### CljonicCollection
- **Definition:** The C++ concept identifier implementing the CollectionConcept for the full closed collection domain; it admits a type to the ClosedNominalCollectionDomain through cljonic-owned traits.
- **Deprecated Synonyms:** cljonic_collection, cljonic collection concept
- **Related:** CollectionConcept, ClosedNominalCollectionDomain, CollectionKind, CljonicVector, CljonicMap, CljonicSet, CljonicQueue, CljonicString
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `template<class T> concept CljonicCollection = detail::is_cljonic_collection_v<T>;`

### CljonicVector
- **Definition:** The C++ concept identifier implementing the nominal CollectionConcept for the Vector collection family.
- **Deprecated Synonyms:** cljonic_vector, cljonic vector concept
- **Related:** CollectionConcept, CljonicCollection, Vector, CollectionKind
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicVector<Vector<int, 4>>` is satisfied while an external container is not.

### CljonicMap
- **Definition:** The C++ concept identifier implementing the nominal CollectionConcept for the Map collection family.
- **Deprecated Synonyms:** cljonic_map, cljonic map concept
- **Related:** CollectionConcept, CljonicCollection, Map, CollectionKind
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicMap<Map<int, int, 4>>` is satisfied while an external container is not.

### CljonicSet
- **Definition:** The C++ concept identifier implementing the nominal CollectionConcept for the Set collection family.
- **Deprecated Synonyms:** cljonic_set, cljonic set concept
- **Related:** CollectionConcept, CljonicCollection, Set, CollectionKind
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicSet<Set<int, 4>>` is satisfied while an external container is not.

### CljonicQueue
- **Definition:** The C++ concept identifier implementing the nominal CollectionConcept for the Queue collection family.
- **Deprecated Synonyms:** cljonic_queue, cljonic queue concept
- **Related:** CollectionConcept, CljonicCollection, Queue, CollectionKind
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicQueue<Queue<int, 4>>` is satisfied while an external container is not.

### CljonicString
- **Definition:** The C++ concept identifier implementing the nominal CollectionConcept for the String collection family.
- **Deprecated Synonyms:** cljonic_string, cljonic string concept
- **Related:** CollectionConcept, CljonicCollection, String, CollectionKind
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicString<String<16>>` is satisfied while an external container is not.

### CljonicVariant
- **Definition:** The C++ concept identifier implementing VariantConcept and admitting only nominal `cljonic::Variant<Alternatives...>` types through cljonic-owned variant traits; structural similarity to `std::variant` does not satisfy it.
- **Deprecated Synonyms:** cljonic_variant, cljonic variant concept
- **Related:** Variant, VariantConcept, NothrowVariantAlternative, ComparableVariantAlternative
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicVariant<cljonic::Variant<int, long>>` is satisfied, while `std::variant<int, long>` is not.

### CljonicProducer
- **Definition:** The C++ concept identifier implementing the ProducerConcept nominal-admission pattern: admission to the producer nominal identity through cljonic-owned trait specialization, parallel to but distinct from `CljonicCollection`.
- **Deprecated Synonyms:** cljonic_producer, cljonic producer concept
- **Related:** ProducerConcept, ProducerKind, CollectionConcept, CljonicCollection, CljonicSource, Producer, CljonicRange, CljonicRepeat
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicProducer<Range<int>>` is satisfied while a stored collection type is not.

### CljonicRange
- **Definition:** The C++ concept identifier implementing the nominal producer identity for the Range producer family.
- **Deprecated Synonyms:** cljonic_range, cljonic range concept
- **Related:** CljonicProducer, Range, ProducerKind, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicRange<Range<int>>` is satisfied while `Vector<int, 4>` is not.

### CljonicRepeat
- **Definition:** The C++ concept identifier implementing the nominal producer identity for the Repeat producer family.
- **Deprecated Synonyms:** cljonic_repeat, cljonic repeat concept
- **Related:** CljonicProducer, Repeat, ProducerKind, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicRepeat<Repeat<int>>` is satisfied while `Vector<int, 4>` is not.

### CljonicCycle
- **Definition:** The C++ concept identifier implementing the nominal producer identity for the Cycle producer family.
- **Deprecated Synonyms:** cljonic_cycle, cljonic cycle concept
- **Related:** CljonicProducer, Cycle, ProducerKind, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicCycle<Cycle<Vector<int, 3>>>` is satisfied while `Vector<int, 3>` is not.

### CljonicIterate
- **Definition:** The C++ concept identifier implementing the nominal producer identity for the Iterate producer family.
- **Deprecated Synonyms:** cljonic_iterate, cljonic iterate concept
- **Related:** CljonicProducer, Iterate, ProducerKind, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicIterate<Iterate<int>>` is satisfied while `Vector<int, 4>` is not.

### CljonicRepeatedly
- **Definition:** The C++ concept identifier implementing the nominal producer identity for the Repeatedly producer family.
- **Deprecated Synonyms:** cljonic_repeatedly, cljonic repeatedly concept
- **Related:** CljonicProducer, Repeatedly, ProducerKind, ProducerConcept
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicRepeatedly<Repeatedly<int>>` is satisfied while `Vector<int, 4>` is not.

### CljonicSource
- **Definition:** The C++ concept identifier admitting a stored collection or producer to the combined source domain used by materialization and producer operations. CljonicSource requires nominal admission as `CljonicCollection ∨ CljonicProducer` and structural admission as `NothrowConstInputRange`; nominal admission or throwing traversal alone is insufficient.
- **Deprecated Synonyms:** cljonic_source, cljonic source concept
- **Related:** CljonicCollection, CljonicProducer, ConstInputRange, NothrowConstInputRange, Producer, ProducerMaterialization
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `CljonicSource<Range<int>>` and `CljonicSource<Vector<int, 4>>` are both satisfied because they provide const input traversal; an external container is not nominally admitted even when it models `std::ranges::input_range`.

### IterateStep
- **Definition:** The named capability concept admitting a step callable to `Iterate`: the step must be copy-constructible and non-allocating, must accept the producer's element type, must return that element type, and must not throw when invoked. It is the product-specific admission concept for the `iterate` producer factory, so an argument outside the domain fails the concept rather than degrading into a candidate list (`REQ-DIAG-009`).
- **Deprecated Synonyms:** iterate_step, iterate step concept
- **Related:** Iterate, CljonicSource, NothrowCollectionElement, CljonicProducer, Producer, ProducerMaterialization, CapabilityConcept
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `IterateStep<int, int (*)(int) noexcept>` is satisfied by a non-throwing function pointer; the `Iterate` class template is gated on this concept.

### RepeatedlyStep
- **Definition:** The named capability concept admitting a zero-argument step callable to `Repeatedly`: the step must be copy-constructible, must produce the producer's element type, and must not throw when invoked. It may have a non-const call operator. Each traversal invokes a copy of the producer's stored step; value-held mutable state therefore starts from the stored state, while referenced or static state can be shared across traversals. Unlike `IterateStep`, the step MAY maintain state or produce side effects. It is the product-specific admission concept for the `repeatedly` producer factory (`REQ-DIAG-009`).
- **Deprecated Synonyms:** repeatedly_step, repeatedly step concept
- **Related:** Repeatedly, CljonicSource, NothrowCollectionElement, CljonicProducer, Producer, ProducerMaterialization, CapabilityConcept
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `RepeatedlyStep<int, int (*)() noexcept>` is satisfied by a non-throwing generator; the `Repeatedly` class template is gated on this concept.

### ConstInputRange
- **Definition:** The named structural capability requiring a value to provide input-range traversal from a const source expression. ConstInputRange is the weaker traversal capability refined by `NothrowConstInputRange`; it does not by itself imply nominal cljonic collection or producer admission, ownership, no-heap behavior, or exact cardinality.
- **Deprecated Synonyms:** const input range, read-only input range
- **Related:** CljonicSource, ConstRangeTraversal, NothrowConstInputRange, Traversal, Sequence, Producer
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `ConstInputRange<Vector<int, 4>>`, `ConstInputRange<Queue<int, 4>>`, and `ConstInputRange<Range<int>>` are satisfied by their const `begin()`/`end()` traversal.

### NothrowConstInputRange
- **Definition:** The strengthened structural capability requiring a `ConstInputRange` whose const `begin`, `end`, dereference, pre-increment, post-increment, and iterator/sentinel comparison operations are non-throwing. NothrowConstInputRange is the structural traversal requirement of `CljonicSource` and does not replace nominal source admission.
- **Deprecated Synonyms:** non-throwing const input range, noexcept const input range
- **Related:** CljonicSource, ConstInputRange, ConstRangeTraversal, NoExceptionConstraint, Traversal
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `NothrowConstInputRange<Vector<int, 4>>`, `NothrowConstInputRange<Queue<int, 4>>`, and `NothrowConstInputRange<Range<int>>` are satisfied by their non-throwing const traversal operations.

### CapabilityBasedSourceAdmission
- **Definition:** The repository-wide source-admission policy for public sequence-consuming free functions: admit `CljonicSource` or a named operation-specific capability combination instead of enumerating `producer_kind_of_v` values or fixed registered producer-family lists. Operation-specific exclusions require a binding requirement, explicit admitted domain, rationale, and targeted rejection diagnostic.
- **Deprecated Synonyms:** producer kind whitelist, producer-family source gate
- **Related:** CljonicSource, CapabilityConcept, ProducerKind
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `map`, `filter`, `take`, and `next` admit capability-compatible sources; a genuinely kind-specific operation may use a nominal producer gate only where a binding semantic distinction requires it.

### CapabilityConcept
- **Definition:** A C++20 concept that expresses one of the named semantic capabilities a cljonic collection or producer must expose (`Indexed`, `Lookup`, `Seqable`, `Associative`, or `Conjable`) in order to participate in an operation, layered on top of nominal identity.
- **Deprecated Synonyms:** capability concept, semantic capability gate
- **Related:** CollectionConcept, ProducerConcept, Indexed, Lookup, Seqable, Associative, Conjable, CapabilityPredicate, SequenceableCollection, IndexedCollection, LookupCollection, AssociativeCollection, ConjableCollection, SequenceableProducer, IndexedProducer
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `SequenceableCollection<C>` is a CapabilityConcept requiring non-throwing `count()` observation; `is_empty(value)` also accepts `SequenceableProducer` and follows the same count observation.

### ClosedCapability
- **Definition:** A semantic capability whose membership is fixed by the library and cannot be conferred by a type outside the library's owned value family. A closed capability exposes no concept-specialization point, trait hook, adopter-supplied trait, or opt-in mechanism through which an external or new type can declare itself a member, and structural similarity to a member type never substitutes for library-owned nominal admission. `Seqable` is closed (`REQ-CAP-014`); the closure is stated per capability and does not by itself extend to `Indexed`, `Lookup`, `Associative`, or `Conjable`.
- **Deprecated Synonyms:** none
- **Related:** Seqable, CapabilityConcept, SequenceableCollection
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** No external or new type can satisfy `Seqable`; a user-defined `struct` with `count()` and a matching range interface remains non-`Seqable`, because membership is library-owned rather than structural.

### SequenceableCollection
- **Definition:** The C++ concept identifier implementing the current collection sequenceable CapabilityConcept baseline, requiring non-throwing `count` observation on an admitted collection. The public `is_empty(value)` free function accepts either `SequenceableCollection` or `SequenceableProducer` and derives its result from `count(value) == 0`; no collection `is_empty()` member is required. SequenceableCollection is intentionally bootstrapped and may grow only when a public operation needs stronger sequence behavior; it is not the complete semantic definition of `Sequenceable` and does not by itself imply `ConstRangeTraversal`, indexed access, lookup, contiguous storage, or a particular iterator category.
- **Deprecated Synonyms:** sequenceable_cljonic_collection, sequenceable collection concept
- **Related:** CapabilityConcept, Sequenceable, Traversal, ConstRangeTraversal, CljonicCollection, IndexedCollection, LookupCollection, AssociativeCollection
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `SequenceableCollection<C>` requires `c.count()`; `is_empty(c)` accepts a `SequenceableCollection` or `SequenceableProducer` and is derived from whether its count observation is zero.

### IndexedCollection
- **Definition:** The C++ concept identifier implementing the `Indexed` CapabilityConcept, extending the required lookup observation with callable indexed lookup and the `contains` (index-in-range) predicate.
- **Deprecated Synonyms:** indexed_cljonic_collection, indexed collection concept
- **Related:** CapabilityConcept, Indexed, Lookup, SequenceableCollection, CljonicCollection, Contains
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `IndexedCollection<C>` requires `c(i)` and `c.contains(i)`.

### LookupCollection
- **Definition:** The C++ concept identifier implementing the `Lookup` CapabilityConcept for an admitted collection, requiring an explicit `lookup_type`, callable lookup, and a matching `contains` predicate without implying map-style key-to-value association.
- **Deprecated Synonyms:** lookup collection concept, general lookup capability
- **Related:** CapabilityConcept, SequenceableCollection, IndexedCollection, AssociativeCollection, Map, Set, Contains
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `LookupCollection<Map<int, int, 4>>` and `LookupCollection<Set<int, 4>>` are satisfied when each exposes its lookup domain through `lookup_type`.

### AssociativeCollection
- **Definition:** The C++ concept identifier implementing the `Associative` CapabilityConcept, requiring key/value association, key-based callable lookup, membership testing, and the collection's immutable association/preflight surface.
- **Deprecated Synonyms:** associative_cljonic_collection, associative collection concept
- **Related:** CapabilityConcept, Associative, Lookup, SequenceableCollection, CljonicCollection, Contains, Assoc, CanAssoc
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `AssociativeCollection<C>` requires `c(k)` and `c.contains(k)`.

### ConjableCollection
- **Definition:** The C++ concept identifier implementing the `Conjable` CapabilityConcept, requiring a `conj` insertion operation that returns a new collection value and a matching `can_conj` preflight predicate that returns a boolean indicating whether insertion can succeed under the collection's admission, capacity, and value policies. Both operations preserve the source.
- **Deprecated Synonyms:** conjable_cljonic_collection, conjable collection concept
- **Related:** CapabilityConcept, Conjable, Conj, CanConj, SequenceableCollection, CljonicCollection, Vector, Set, Map, Queue, String
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `ConjableCollection<C>` requires `c.conj(v)` and `c.can_conj(v)`.

### SequenceableProducer
- **Definition:** The C++ concept identifier implementing the producer-domain baseline CapabilityConcept, requiring non-throwing `count()` observation on an admitted producer. Finite forms return their exact runtime result count under the producer's documented bounded-result policy. Unbounded forms return the configured observable traversal cap, `CollectionMaximumElementCount`, not their complete cardinality. This capability does not by itself promise Clojure's `Counted` interface or an exact O(1) complete size for every producer. SequenceableProducer does not imply `IndexedProducer`, `LookupCollection`, or any positional access; free-function observation remains the canonical producer access path for producers that are not `IndexedProducer`.
- **Deprecated Synonyms:** sequenceable_cljonic_producer, sequenceable producer concept
- **Related:** CapabilityConcept, CljonicProducer, CljonicRange, IndexedProducer, SequenceableCollection
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `SequenceableProducer<Range<int>>` requires only `r.count()`.

### IndexedProducer
- **Definition:** A reserved producer-domain concept for a producer that provides non-mutating positional value retrieval in O(1) time together with an availability predicate over the same bounded index domain. A producer's `contains` predicate alone is insufficient: `Range::contains` tests availability for bounded observation but does not retrieve a value, so `Range` is not an `IndexedProducer`. No currently supported producer provides positional value retrieval.
- **Deprecated Synonyms:** indexed_cljonic_producer, indexed producer concept
- **Related:** CapabilityConcept, CljonicProducer, CljonicRange, Indexed, IndexedCollection, Contains, SequenceableProducer
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** No currently supported producer satisfies `IndexedProducer`; a future producer would need to provide both O(1) positional value retrieval and its matching availability predicate.

### StableEqualityComparable
- **Definition:** The C++ concept identifier implementing the StableEquality capability: a non-throwing, non-floating-point, non-callable equality comparison admitting a type for equality-dependent operations. For composite values, StableEqualityComparable is recursive: it is satisfied only when every stored component admits stable equality. The recursion covers exactly the components the library can analyze; a qualifying user-defined class, aggregate or non-aggregate, is an opaque boundary, so the concept admits it when its own `operator==` is non-throwing and performs no member-level inspection of it (`REQ-NUM-018`). Library-analyzable components and explicitly excluded wrapper types retain their own admission rules. For producers, StableEqualityComparable is satisfied only when every stored parameter admits stable equality and the producer provides producer parameter equality as governed by ProducerParameterEquality.
- **Deprecated Synonyms:** stable_equality_comparable, stable equality comparable concept
- **Related:** StableEquality, TotalOrder, TotallyOrdered, AggregateLikeStruct, AlternativeStrictEquality, ProducerParameterEquality, Map, Set, MapEntry
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `StableEqualityComparable<T>` requires a non-throwing `a == b`, `T` not to be a floating-point type, and every component of a composite `T` (such as a `cljonic::Variant` alternative, a cljonic collection element, or a producer's stored parameter) to be stable-equality comparable. A callable component is never admitted.

### ProducerParameterEquality
- **Definition:** The equality capability for producer values that compares only the producer's bounded stored parameters, never traversing, observing, or materializing any produced sequence, and never implying that equal parameters yield equal materialized sequences. It is exposed only as the producer's native `operator==`; a producer provides no separately named comparison free function. It requires every stored parameter to admit stable equality and excludes callable parameters. When satisfied, the producer admits `StableEqualityComparable` and `NothrowStableEqualityComparable` and may be used as a map key or set element directly or as a composite component.
- **Deprecated Synonyms:** producer structural parameter equality, parameter-structural equality
- **Related:** StableEqualityComparable, StableEquality, GeneralEquality, FiniteDeepEquality, Producer, Range, Repeat, Cycle, Iterate, Repeatedly, Map, Set
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `Range{1, 5, 2} == Range{1, 5, 2}` is true; `Range{0, 5, 0} != Range{0, 7, 0}` even though both produce an infinite sequence of zeros; `Repeat{7} != Repeat{0U, 7}` because the unbounded and finite-empty forms have different stored parameters; `Iterate` and `Repeatedly` never provide parameter equality because their step is a callable component.

### Variant
- **Definition:** The cljonic nominal composite value type `cljonic::Variant<Alternatives...>` holding exactly one alternative at a time. Every alternative satisfies the NothrowCollectionElement storage contract, so a Variant is admissible as a map value, a vector element, and a queue element; floating-point and callable alternatives are admissible for storage but not for equality. A Variant provides alternative-strict value equality through `==` and `equal` exactly when every alternative satisfies NothrowStableEqualityComparable and compares without throwing; otherwise it provides no `==` and fails at compile time in any equality position, mirroring a storable-but-not-comparable element such as `Vector<float, N>`. A Variant has no valueless state and no throwing access path, and its supported operations are `constexpr`, `noexcept`, non-allocating, and RTTI-free. Its approved `cljonic::core` free-function API is `index`, `holds`, `get`, `can_get`, `count`, and `alternative`: index queries report the active alternative; type, compile-time-index, and runtime-index `holds` predicates query it; type and compile-time-index `get` operations return the active alternative or its default or supplied fallback; `can_get` preflights type and compile-time-index access; `count<T>()` reports its alternative count; and `alternative<I, T>` names an alternative type. It is requirements-backed by `REQ-CAP-012`, while implementation readiness remains separate. Ordering operators are provided exactly when every alternative satisfies TotallyOrdered. `std::variant` is not a cljonic value type: it is rejected as a cljonic value or equality operand, and `cljonic::Variant` is used instead.
- **Deprecated Synonyms:** cljonic variant, constrained variant, nothrow variant, constrained composite
- **Related:** AlternativeStrictEquality, NothrowStableEqualityComparable, StableEqualityComparable, TotallyOrdered, MapEntry, Map, Set, Vector, ProducerParameterEquality
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `cljonic::Variant<int, long>` is storable and comparable; `cljonic::Variant<int, double>` is storable but not comparable; `cljonic::Variant<int, long>{5}` (int alternative) is not equal to `cljonic::Variant<int, long>{5L}` (long alternative); the requirements-backed `index`, `holds<int>`, and `get<int>` operations query the active alternative without throwing or allocating; `std::variant<int, long>` is rejected at compile time as a cljonic value.

### VariantFactory
- **Definition:** The lowercase `variant` free function family for constructing `cljonic::Variant` values while keeping the alternative types explicit. `variant<Alternatives...>()` default-constructs the Variant, and `variant<Alternatives...>(value)` applies the same exact-alternative selection rule as direct Variant construction; it does not infer or expand the alternative list.
- **Deprecated Synonyms:** `make_variant`
- **Related:** Variant, NothrowVariantAlternative
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `variant<int, long>(1L)` creates a `Variant<int, long>` holding `long`; `variant<int, long>()` creates one holding the default value of its first alternative.

### ComparableVariantAlternative
- **Definition:** The C++ concept identifier admitting a `Variant` alternative for value equality when it satisfies both `NothrowStableEqualityComparable` and `NothrowEqualityComparable`, ensuring alternative-strict Variant equality is non-throwing.
- **Deprecated Synonyms:** comparable variant alternative, equality-admissible Variant alternative
- **Related:** Variant, NothrowVariantAlternative, NothrowStableEqualityComparable, NothrowEqualityComparable
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** An alternative with stable, non-throwing equality satisfies `ComparableVariantAlternative`; a floating-point alternative or a type with potentially throwing equality does not.

### AlternativeStrictEquality
- **Definition:** The equality semantics applied to `cljonic::Variant` values used as map keys or set elements: two variant values are equal only when they hold the same alternative and that alternative's values compare equal. Variants holding different alternatives compare unequal even when the alternative values would compare conventionally equal. Cross-type numeric unification and hash-based equality are not part of this capability.
- **Deprecated Synonyms:** alternative-strict equality, same-alternative equality
- **Related:** StableEqualityComparable, StableEquality, Variant, Map, Set, MapEntry
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `cljonic::Variant<int, long>{5}` (int alternative) is not equal to `cljonic::Variant<int, long>{5L}` (long alternative); two `cljonic::Variant<int, long>{5}` values are equal.

### TotallyOrdered
- **Definition:** The C++ concept identifier implementing the TotalOrder capability, layered on StableEqualityComparable and adding a strict ordering relation.
- **Deprecated Synonyms:** totally_ordered, totally ordered concept
- **Related:** TotalOrder, StableEqualityComparable, StableEquality, NumericPolicy
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `TotallyOrdered<T>` requires `a < b` in addition to stable equality.

### NothrowEqualityComparable
- **Definition:** The C++ concept identifier retaining an explicit non-throwing equality requirement for value-domain admission to operations declared `noexcept` (such as `Equal` and `NotEqual`). StableEqualityComparable already requires a non-throwing comparison, so potentially throwing equality is rejected at compile time by both concepts. The comparison's non-throwing exception specification may be explicitly declared or implicitly deduced.
- **Deprecated Synonyms:** nothrow_equality_comparable, non-throwing equality concept
- **Related:** StableEqualityComparable, StableEquality, Equal, NotEqual, AlternativeStrictEquality, Variant, NoExceptionConstraint
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `NothrowEqualityComparable<int>` is satisfied; an aggregate whose `operator==` is not `noexcept` is rejected; `NothrowEqualityComparable<cljonic::Variant<int, long>>` is satisfied because the `cljonic::Variant` declares a non-throwing `operator==` and its alternatives compare without throwing.

### NothrowStableEqualityComparable
- **Definition:** The C++ concept identifier combining StableEqualityComparable, NothrowCollectionElement, and a non-throwing comparison, the shared admission contract for map keys and set elements. The stable-equality component is recursive: every stored component of a composite key or set element must admit stable equality, and callable components are never admitted. The non-throwing-comparison component keeps a parameterized standard-library wrapper (`std::pair`, `std::optional`, `std::tuple`, `std::variant`) out of key and element positions whatever it is instantiated with, because such a wrapper would otherwise hide an unsupported component — a floating-point value, for example — behind a type the library cannot analyze.
- **Deprecated Synonyms:** nothrow_stable_equality_comparable, map key concept, set element concept
- **Related:** StableEqualityComparable, NothrowCollectionElement, Map, Set, MapEntry, AlternativeStrictEquality, Variant
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** `NothrowStableEqualityComparable<int>` is satisfied; a type with a throwing copy assignment is rejected even if it defines `operator==`; a type whose `operator==` can throw is rejected; `std::pair<double, double>` and `std::optional<double>` are rejected, so a floating-point component cannot enter a key or element position behind a standard-library wrapper; a `cljonic::Variant` containing a callable alternative is rejected because callable components never admit stable equality.

### NothrowVariantAlternative
- **Definition:** The C++ concept identifier admitting a `Variant` alternative for storage by requiring the `NothrowCollectionElement` contract; storage admission alone does not imply equality admission.
- **Deprecated Synonyms:** nothrow variant alternative, storable Variant alternative
- **Related:** Variant, CljonicVariant, ComparableVariantAlternative, NothrowCollectionElement
- **Usage:** Architecture, specification, implementation, tests, and documentation
- **Examples:** A nothrow-storable floating-point alternative can satisfy `NothrowVariantAlternative` while failing `ComparableVariantAlternative`.

### StaticInspectableStorage
- **Definition:** A storage property whose capacity, representation bound, and resource implications can be determined from a collection type or compile-time configuration.
- **Deprecated Synonyms:** static storage
- **Related:** CollectionMaximumElementCount, EmbeddedConstraint, NoHeapConstraint
- **Usage:** Requirements, architecture, implementation, tests, and documentation
- **Examples:** A fixed-capacity collection owns its buffer directly by value, allowing its capacity to be inspected from its type or configuration.

### PersistentValueSemantics
- **Definition:** The observable rule that an update returns a new independently valid value while leaving the prior value unchanged. This contract does not itself prescribe a storage algorithm.
- **Deprecated Synonyms:** persistent collection semantics, immutable update semantics
- **Related:** PersistentValue, CopyOnModifyCollection, DeepCopyUpdate, OwningValue
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Updating a Vector produces a new value while the original Vector remains valid and unchanged.

### PersistentValue
- **Definition:** An owning value whose updates produce a new independently valid value while preserving the prior value unchanged and valid. PersistentValue names the value property; PersistentValueSemantics names the observable update contract, and DeepCopyUpdate is the current realization strategy for the supported fixed-capacity collections.
- **Deprecated Synonyms:** persistent collection value, immutable value
- **Related:** PersistentValueSemantics, OwningValue, CopyOnModifyCollection, DeepCopyUpdate
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** A `Vector`, `Map`, `Set`, `Queue`, or `String` remains a valid PersistentValue when `assoc`, `conj`, `dissoc`, `disj`, `pop`, or another supported update returns a changed copy.

### DeepCopyUpdate
- **Definition:** The Module 1 implementation strategy for persistent collection updates: stored elements are copied into the returned value without structural sharing, reference counting, or shared internal storage.
- **Deprecated Synonyms:** deep-copy update, copy-on-write update
- **Related:** PersistentValueSemantics, CopyOnModifyCollection
- **Usage:** Requirements, architecture, implementation, and tests
- **Examples:** A collection update returns a new owning collection instance containing copied stored elements.

### NoRttiConstraint
- **Definition:** The rule that library behavior and implementation do not use RTTI facilities, including `typeid`, `dynamic_cast`, or virtual-dispatch machinery.
- **Deprecated Synonyms:** no RTTI, RTTI-free rule
- **Related:** EmbeddedConstraint, NoExceptionConstraint
- **Usage:** Requirements, architecture, implementation, and tests
- **Examples:** Collection recognition uses compile-time traits rather than runtime type inspection.

### NoHiddenGlobalInitialization
- **Definition:** The rule that ordinary cljonic operations introduce no hidden global initialization or library-managed mutable global state. The approved but unimplemented ConversionDiagnosticMode is a narrow exception: explicit compile-time selection permits one application-wide static conversion error code and the specified application-provided non-returning handler. It does not relax no-allocation, no-exception, or single-threaded/caller-confinement constraints.
- **Deprecated Synonyms:** no global initialization, no hidden global state
- **Related:** DeterministicBehavior, ReferentialTransparency, Atom
- **Usage:** Requirements, architecture, implementation, and tests
- **Examples:** A collection operation cannot rely on a library-initialized mutable registry to produce its result.

### SingleThreadedExecutionModel
- **Definition:** The library contract that neither requires nor provides synchronization, atomics, thread-local state, parallel execution, or concurrent-access safety. A multithreaded caller may use cljonic only when it confines each operation and value access to one thread at a time.
- **Deprecated Synonyms:** single-threaded model, non-concurrent execution model
- **Related:** DeterministicBehavior, NoHiddenGlobalInitialization, Atom
- **Usage:** Requirements, architecture, implementation, tests, and documentation
- **Examples:** cljonic does not synchronize concurrent accesses to a collection value.

### ReferentialTransparency
- **Definition:** The condition that, for equal explicit inputs and fixed configuration, an operation returns equivalent results without mutating inputs, performing I/O, reading or modifying hidden mutable state, or depending on it. The guarantee is conditional on the required operations of user-defined element, key, and value types being pure and non-allocating.
- **Deprecated Synonyms:** pure operation, functional purity
- **Related:** DeterministicBehavior, NoMutationConstraint, NoHeapConstraint, NoHiddenGlobalInitialization, OwningValue
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** Given equal Vector inputs and configuration, an update returns equivalent new values without changing its input.

### SimpleAggregateBoundary
- **Definition:** The admissible user-defined element, key, and value type boundary: simple aggregates are permitted only when every capability required by the applicable collection and operation is non-allocating and does not require forbidden runtime services. Storage alone does not require equality or ordering. Equality is admitted through the aggregate's own non-throwing `operator==`, defaulted or user-written; the library does not analyze the members, so the aggregate's internal equality semantics — including floating-point, NaN, and precision behavior — are the author's responsibility (`REQ-NUM-018`).
- **Deprecated Synonyms:** aggregate type boundary, user-defined aggregate boundary
- **Related:** NoHeapConstraint, NoExceptionConstraint, StaticInspectableStorage, StableEquality, AggregateEqualityBoundary
- **Usage:** Requirements, architecture, implementation, and tests
- **Examples:** A user-defined aggregate may be stored in a Vector when its required construction, copying, moving, and destruction capabilities satisfy the applicable operation contract; the same aggregate may be used in equality-dependent positions, including as a Map key or Set element, when its `operator==` is non-throwing.

### AggregateEqualityBoundary
- **Definition:** The rule that cljonic's stable-equality recursion stops at a qualifying user-defined class, whether aggregate or non-aggregate. The class is admitted on the strength of its own non-throwing `operator==`, defaulted or user-written, and the library performs no member-level analysis of it, so the semantic correctness of that class's equality — including any floating-point, NaN, or precision behavior — belongs to the type's author. The historical term name does not restrict this boundary to aggregates. Library-analyzable components and explicitly excluded wrappers retain their own admission rules under REQ-NUM-018. The boundary exists because no standard reflection is available to analyze arbitrary members; the type's own comparison is the contract.
- **Deprecated Synonyms:** aggregate equality escape, user-defined equality boundary
- **Related:** SimpleAggregateBoundary, StableEquality, StableEqualityComparable, AggregateLikeStruct, NumericEquality
- **Usage:** Requirements, architecture, specification, implementation, tests, and documentation
- **Examples:** `struct MyStruct { double x; int n; auto operator==(const MyStruct&) const -> bool = default; };` is stable-equality-capable and may be a Map key or Set element, even though it stores a `double`; `Vector<double, 2>` remains rejected because the library can analyze that element type.

## Relationship Notes

- CopyOnModifyCollection is the foundational value model for the repo.
- SentinelBasedAccess and ProbeFirstAccess define the canonical error-handling discipline for collection APIs.
- DeterministicOverflowPolicy defines the bounded numeric semantics that fit the embedded constraint model.
- OwningValue, NonOwningView, StandardViewType, ReadOnlyInteropAccessor, and ContiguousConstView define ownership and lifetime semantics for values versus views.
- ConstRangeTraversal and LogicalTraversalOrder define read-only collection traversal independently of whether a contiguous interoperability view is available.
- CompleteResult, BoundedPrefixResult, DefaultReturningResult, TryResult, Present, Deref, Fallback, CheckedFailureResult, and PreflightPredicate define canonical result-status, presence, extraction, and completion semantics.
- LifecycleClassification with RequirementsBacked, CandidateStatus, DeferredStatus, and ExcludedStatus defines API-surface governance vocabulary.
- UnboundedProducer and ProducerMaterialization define explicit producer-to-result boundaries.
- RelationModel governs when relational operations can move from deferred to requirements-backed.
- StatePredicate and VerbPredicate define canonical predicate naming constraints.
- EmbeddedConstraint, StaticInspectableStorage, NoHeapConstraint, NoExceptionConstraint, NoRttiConstraint, NoHiddenGlobalInitialization, SingleThreadedExecutionModel, and DeterministicBehavior define the platform and execution constraints.
- ClosedNominalCollectionDomain, NominalCollectionRecognition, and CollectionKind define which types may participate as cljonic collections.
- PersistentValue is the public value property; PersistentValueSemantics defines its observable update contract, while DeepCopyUpdate defines Module 1's required realization of that contract.
- HeaderOnlyDistribution and AmalgamatedHeader define the packaging vocabulary for build and user documentation.
- CompileTimeFailure and CapacityConstruction define observable construction behavior contracts that should map directly into Allium specs.
