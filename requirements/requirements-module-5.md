# cljonic Requirements - Module 5: Higher-Order Algorithms & Traversal

## Purpose and Scope

This module records higher-order sequence transformation requirements and specifies the collection-shaping/traversal inventory. The public `comp` free-function API is binding and active under `REQ-FN-033`. The `map`, `reduce`, `filter`, `filterv`, `take`, and `drop` free functions are binding under `REQ-FN-032`, `REQ-FN-034`, `REQ-FN-035`, `REQ-FN-036`, `REQ-FN-037`, and `REQ-FN-038`. `filter` returns an owning finite FilterProducer. `filterv` is a distinct eager operation that returns a bounded owning Vector, not a result alias of `filter`.

The `take_while` and `drop_while` producers are active under binding `REQ-FN-039` and `REQ-FN-040`, with shared integration under `REQ-FN-041`. The `take_last(count, source)` contract is binding under `REQ-FN-042`, `drop_last(count, source)` under `REQ-FN-043`, `butlast(source)` under `REQ-FN-044` as a lazy `DropLastProducer` replacing its former eager Vector result, `take_nth(n, source)` under `REQ-FN-045` as an owning finite TakeNthProducer, `ffirst(argument)` under `REQ-FN-049`, its preflight `has_ffirst(argument)` under `REQ-FN-050`, `find(map, key)` under `REQ-FN-051`, returning the matching `MapEntry` or the default `MapEntry` when absent, `flatten(source)` under `REQ-FN-052`, returning an owning finite Flatten Producer, `fnext(argument)` under `REQ-FN-053`, `has_fnext(argument)` under `REQ-FN-054`, `frequencies(source)` under `REQ-FN-055`, `group_by(callback, source)` under `REQ-FN-056`, `some(predicate, source)` under `REQ-FN-057`, `has_some(predicate, source)` under `REQ-FN-058`, and `is_every(predicate, source)` under `REQ-FN-080`. `second(argument)` is binding under `REQ-FN-073`: it returns a `MapEntry` value directly and otherwise behaves as `first(next(argument))`; implementation and focused verification are complete. `REQ-FN-074` defines fixed-arity pair/tuple projection for `first` and `second`, and `REQ-FN-075` defines fixed-arity presence for `has_first` and `has_second`; implementation and focused verification are complete. `nthnext(source, n)` and alias `nthrest(source, n)` are active under `REQ-FN-071` as lazy `DropProducer` tail aliases. Implementation and focused verification are complete.
`nth(source, index)` and `nth(source, index, not_found)` are contractually binding under `REQ-FN-081A` through `REQ-FN-081D`; the two-argument form returns the element type's `DefaultElement` and the three-argument form returns `not_found` for an out-of-bounds index. Runtime-indexed `std::tuple` lookup is additionally defined under `REQ-FN-081E`, and runtime-indexed `std::pair` lookup under `REQ-FN-081F`; each result is a cljonic `Variant` over the normalized, deduplicated member types and remains distinct from source-based `nth` and fixed-position `first`/`second` projection.
`try_nth(source, index)` is contractually binding under `REQ-FN-082` as the presence-carrying alternative to `nth(source, index)` for admitted cljonic sources and runtime-indexed `std::tuple`/`std::pair` values.
`map_indexed(callback, source)` is contractually binding under `REQ-FN-087` as an indexed owning lazy producer sibling of `map`.
`concat()` and `concat(source₁, …, sourceₙ)` are contractually binding under `REQ-FN-088` as an owning finite lazy producer that sequentially concatenates zero or more admitted cljonic sources.
`mapcat(callback, source₁, …, sourceₙ)` is contractually binding under `REQ-FN-089` as an owning finite lazy producer that maps corresponding source elements, requires each callback result to be an admitted cljonic collection or producer, and lazily concatenates those results in step and result traversal order.
`mapv(callback, source₁, …, sourceₙ)` is contractually binding under `REQ-FN-090` as the eager bounded Vector-producing sibling of `map` that invokes the callback for corresponding elements and terminates at the first exhausted source.

`partition(n, source)`, `partition(n, step, source)`, and `partition(n, step, pad, source)` are binding under `REQ-FN-076` as lazy bounded chunk producers; implementation, focused verification, and generated-header convergence are complete.

`partition_all(n, source)` and `partition_all(n, step, source)` are binding under `REQ-FN-077` as lazy bounded chunk producers that include the final short chunk; implementation, focused verification, and generated-header convergence are complete.

`partition_by(callback, source)` is contractually binding under `REQ-FN-078` as a finite owning lazy producer of bounded owning chunks; implementation, test work, and publication approval remain separate.

The `interleave()` free-function API is binding under `REQ-FN-069` as a producer-producing sequence operation; implementation approval remains separate.
The `interpose(separator, source)` free-function API is binding under `REQ-FN-070` as a producer-producing sequence operation; implementation approval remains separate.
The `split_at(n, source)` free-function API is binding under `REQ-FN-072` as a pair of lazy producer views; implementation and focused verification are complete.

### Function Composition (`comp`) & Multi-Source `map`

λ REQ-FN-032(x).
  ∀ `map`: accepts its transforming function as the first argument, followed by one or more compatible sources
  ∧ ∀ source: admitted exactly when it is a cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, or Repeatedly producer) ∧ ∀ standard-library range ∨ container ∨ non-cljonic source: rejected at compile time
  ∧ ∀ `map(f, source)`: returns a finite owning `MapProducer` whose element type is the function's result type over one source element ∧ whose logical elements are `f` applied to each source element in the source observation order
  ∧ ∀ multi-source `map(f, source₁, …, sourceₙ)`: invokes `f` with one corresponding element from each source per step ∧ terminates when the first source is exhausted ∧ returns a finite owning `MapProducer` of the successive `f` results in step order
  ∧ ∀ returned producer: owns copies of `f` and every admitted source ∧ performs no callback invocation or source traversal during construction or count observation
  ∧ ∀ producer count: is the minimum of the sources' effective counts, where a collection contributes its element count ∧ a finite producer contributes its count ∧ an unbounded producer contributes the configured observable traversal cap, with the result capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ callback `f`: copy-constructible ∧ invoked without throwing with one argument per source (a unary function over one source, a binary function over two sources, and so on) ∧ returns a storable element result satisfying the no-throwing element contract ∧ ∀ callback that can throw ∨ whose result cannot be stored: rejected at compile time
  ∧ ∀ callback parameter position: the declared parameter type accepts the corresponding source element type only through a safe implicit conversion — an identical type ∨ a permitted value-preserving arithmetic conversion under REQ-CONV-001, excluding integer/floating domain crossings ∧ ∀ `LossyConversion` (for example `long` to `int` ∨ `double` to `float`) ∧ ∀ crossing into ∨ out of the Boolean, character, enumeration, pointer, or user-defined domains: rejected at compile time
  ∧ ∀ callback whose parameter types are not statically inspectable (a generic lambda ∨ a templated `operator()`): the safe-conversion rule cannot be evaluated ∧ such a callback is admitted only when the per-position argument correspondence is nothrow-invocable, and the inspectable-parameter rule applies whenever the parameter types are statically known
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ the mapped result order carries no semantic significance
  ∧ ∀ `map` operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves every source value ∧ compile-time domain gating with targeted rejection diagnostics naming `map` and its supported domains
  rationale: the human approved activating the variadic multi-source `map` free function on 2026-10-31 with nothrow-invocable callbacks and the cljonic-source domain, mirroring Clojure's termination and multi-source arity shape. The result is now an owning finite MapProducer rather than an eager bounded Vector. The human further approved on 2026-10-31 that callback parameter conversion follows the library's safe implicit-conversion policy (narrowing and domain-crossing conversions rejected) rather than unrestricted overload resolution, with uninspectable callables falling back to nothrow invocability
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-31, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-033(x).
  ∀ core free-function API inventory: includes `comp` as a binding, active entry
  ∧ ∀ `comp`: accepts zero or more compatible element functions ∧ composes them into one returned function
  ∧ ∀ zero functions: produces an identity function whose result is the unchanged received argument
  ∧ ∀ one function: produces an equivalent function to that function
  ∧ ∀ two or more functions supplied as `comp(f, g, h, ...)`: compile-time checking verifies from right to left that each function accepts the return type of the function to its right ∧ the returned function accepts the rightmost function's input type and returns the leftmost function's result type
  ∧ ∀ returned function: invokes functions from right to left ∧ for `comp(f, g, h)` the invocation is `f(g(h(value)))`
  ∧ ∀ dynamic application context: a zero-length function sequence applied to `comp` produces the same identity function produced by `comp()` ∧ a non-empty function sequence composes the supplied functions in the sequence's right-to-left Clojure-compatible order
  ∧ ∀ incompatible parameter ∧ return types: rejected at compile time ∧ ∀ context: ¬∃ transducer composition ∨ destination-independent collection-processing semantics
  rationale: Clojure-compatible `comp` has identity behavior for no functions, preserves a single function, and composes multiple functions from right to left; transducers and destination-independent processing sit outside the bounded, materialization-first model of the library
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-27, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-034(x).
  ∀ `reduce`: accepts a reducing function followed by one cljonic source (the no-initial form) or by an initial value and one cljonic source (the explicit-initial form)
  ∧ ∀ source: admitted exactly when it is a cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, or Repeatedly producer) ∧ ∀ standard-library range ∨ container ∨ non-cljonic source: rejected at compile time
  ∧ ∀ accumulator type: the reducing function's first declared parameter type when its parameter types are statically inspectable ∧ the initial value's type when they are not
  ∧ ∀ reducing function: copy-constructible ∧ invoked without throwing as `(accumulator, element)` with the accumulator first and the current source element second ∧ its result type is exactly the accumulator type
  ∧ ∀ accumulator: satisfies the nothrow element storage contract
  ∧ ∀ no-initial form `reduce(f, source)`: requires a statically inspectable function signature ∧ ∀ function whose parameter types cannot be inspected (a generic lambda ∨ a templated `operator()`): rejected at compile time in this form ∧ admitted only in the explicit-initial form
  ∧ ∀ no-initial form with at least one observed element: the first element in source observation order converts safely to and seeds the accumulator, and the remaining elements are folded left to right
  ∧ ∀ no-initial form over an empty source: the result is the accumulator type's default value
  ∧ ∀ explicit-initial form `reduce(f, initial, source)`: the initial value seeds the accumulator ∧ the initial value converts safely to the accumulator type ∧ each source element is passed to the callback's second parameter under the safe-conversion rule, without requiring the source element type to convert to the accumulator type ∧ ∀ empty source: the observed elements are folded left to right over the initial value
  ∧ ∀ initial value: converts safely to the accumulator type ∧ ∀ unsafe initial conversion: rejected at compile time
  ∧ ∀ consumed argument position: the declared parameter type accepts its argument through a safe implicit conversion ∧ ∀ `LossyConversion` (for example `long` to `int`) ∧ ∀ crossing into ∨ out of the Boolean, character, enumeration, pointer, or user-defined domains: rejected at compile time
  ∧ ∀ function whose parameters are not statically inspectable: the per-position safe-conversion rule cannot be evaluated ∧ such a function is admitted in the explicit-initial form only when its accumulator/element correspondence is nothrow-invocable, and the inspectable-parameter rule applies whenever the parameter types are statically known
  ∧ ∀ runtime element count: `count(source)` saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE` ∧ an unbounded producer is therefore folded over its configured observable traversal cap and `reduce` terminates
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ the folded result carries no order-dependent guarantee beyond the reducing function's own associativity and commutativity
  ∧ ∀ `reduce` operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves every source value ∧ compile-time domain gating with targeted rejection diagnostics naming `reduce` and its supported domains
  rationale: the human approved activating the `reduce` free function on 2026-11-02 in Clojure's two-arity shape (no initial value, and explicit initial value) over the cljonic source domain, with the accumulator type derived from the reducing function's first parameter (or the initial value when the function's parameters cannot be inspected), a left-to-right fold that always traverses the saturated observable count, the accumulator type's default value for an empty no-initial source, inspectable signatures required wherever no initial value can supply the accumulator type, and the library's safe implicit-conversion policy for every consumed argument position
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-02, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-035(x).
  ∀ `filter`: accepts a predicate followed by exactly one cljonic source
  ∧ ∀ source: admitted exactly when it is a cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, or Repeatedly producer) ∧ ∀ standard-library range ∨ container ∨ non-cljonic source: rejected at compile time
  ∧ ∀ result: an owning finite `FilterProducer` with the source element type ∧ owns copies of the predicate and source ∧ performs no source traversal or predicate invocation during construction
  ∧ ∀ lazy traversal: visits the source's bounded observation in source observation order ∧ evaluates the predicate once per visited element ∧ yields only matching elements ∧ traversal ends at source exhaustion or the bounded observation
  ∧ ∀ `count(result)`: independently traverses the bounded source observation and returns the exact number of matching elements ∧ does not cache or mutate the stored source or predicate
  ∧ ∀ zero-capacity result: yields no elements and invokes neither the predicate nor producer callbacks
  ∧ ∀ source element type: satisfies the nothrow element storage contract
  ∧ ∀ predicate: should be a pure function with no side effects ∧ copy-constructible ∧ invoked without throwing on a const source element ∧ returns exactly `bool`
  ∧ ∀ predicate parameter type that is statically inspectable: accepts the source element only through a safe implicit conversion (an identical type ∨ a permitted value-preserving arithmetic conversion under REQ-CONV-001, excluding integer/floating domain crossings) ∧ ∀ `LossyConversion` ∨ crossing into or out of the Boolean, character, enumeration, pointer, or user-defined domains: rejected at compile time
  ∧ ∀ predicate whose parameter types are not statically inspectable (a generic lambda ∨ templated `operator()`): admitted only when nothrow-invocable with a const source element and its result type is exactly `bool`
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ result order has no semantic significance
  ∧ ∀ `filter` operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves every source value ∧ compile-time domain gating with targeted rejection diagnostics naming `filter` and its supported domains
  rationale: the human approved activating `filter` on 2026-11-02 for all cljonic collections and producers, and later approved changing it to a lazy owning FilterProducer. `filterv` remains the eager Vector-producing counterpart.
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-02, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-036(x).
  ∀ `filterv(predicate, source)`: accepts the same predicate and one-cljonic-source admission contract as `REQ-FN-035`, but is a distinct eager result operation
  ∧ ∀ admitted call: eagerly returns a bounded owning `Vector` containing source elements for which the predicate returns logical true
  ∧ ∀ result relationship: filterv does not return, delegate to, or expose `FilterProducer`; `filter(predicate, source)` and `filterv(predicate, source)` intentionally have different result types
  ∧ ∀ result: element type is the source element type ∧ capacity is the source observable-count bound (`Collection`'s `Capacity` ∨ `Producer`'s configured observation cap), saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ behavior: predicate evaluation, traversal, ordering, empty-source behavior, source preservation, constexpr, non-throwing, non-allocating, and non-mutating guarantees follow `REQ-FN-035`
  ∧ ∀ rejected call: the same invalid domains and predicate forms as `filter` are rejected at compile time with a targeted diagnostic naming `filterv` and its supported domains
  rationale: Clojure-style `filterv` eagerly returns a Vector; it shares filter's predicate and source contract while remaining a distinct eager Vector operation
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-03, rationale_source: origin_artifact, compound_by_design: true}

## Collection-Shaping and Traversal Family

λ REQ-FN-037(x).
  ∀ `take(count, source)`: accepts a count followed by exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a CljonicProducer)
  ∧ ∀ count: signed or unsigned integer type other than Boolean or character types, whose nonnegative type range fits `std::size_t` ∧ nonpositive counts normalize to zero before unsigned conversion ∧ positive counts are preserved without wrapping or truncation, as for counted Repeat
  ∧ ∀ result: a finite owning `TakeProducer` of the source element type ∧ construction copies count and source by value and invokes neither source traversal nor callbacks
  ∧ ∀ result count: the exact cardinality of the observable bounded prefix, equal to `min(normalized count, actual source traversal length, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)`, determined by independent source traversal ∧ count never returns a cached or upper-bound-only result ∧ zero count, zero configured observation capacity, negative count, and an actual-empty source return exact count zero without callbacks
  ∧ ∀ result elements: the first normalized-count elements in source observation order, bounded by actual source exhaustion and the collection maximum ∧ oversized counts yield all observable elements; source traversal never advances past the requested prefix or actual source endpoint
  ∧ ∀ traversal: each independent traversal is fresh and no result cache or ring buffer is used ∧ repeated traversal assumes pure callbacks and may recompute the same result ∧ callback state held by value is preserved in the source copy, while referenced or static callback state remains shared
  ∧ ∀ producer source: callback timing follows the source's existing traversal contract ∧ Iterate advances only between returned elements ∧ Repeatedly invokes its callback once for each produced result element ∧ count and later independent traversal may repeat callbacks under the pure-callback assumption
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ result: independently owning lazy prefix, with no eager `Vector`, nested result, absence sentinel, status wrapper, preflight predicate, transducer-only arity, result cache, or ring buffer
  ∧ ∀ MapEntry input ∨ external C++ range ∨ non-cljonic source ∨ invalid count type ∨ wrong arity: rejected at compile time with a targeted diagnostic naming `take` and its supported count/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: `take` becomes a lazy bounded prefix primitive; the operation owns a count and source copy, observes no callbacks during construction, and uses independent exact traversal for result cardinality without caching
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-16, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-038(x).
  ∀ `drop(count, source)`: accepts a count followed by exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a CljonicProducer)
  ∧ ∀ count: signed or unsigned integer type other than Boolean or character types, whose nonnegative type range fits `std::size_t` ∧ nonpositive counts normalize to zero before unsigned conversion ∧ positive counts are preserved without wrapping or truncation, as for counted Repeat
  ∧ ∀ result: a finite owning `DropProducer` of the source element type ∧ construction copies count and source by value and invokes neither source traversal nor callbacks
  ∧ ∀ observation window: the original source traversal bounded by `min(source.count(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)` and actual iterator exhaustion ∧ dropping consumes this window rather than starting a fresh producer observation window
  ∧ ∀ result count: exact cardinality of the observable suffix, equal to `max(min(actual source traversal length, collection maximum) - normalized count, 0)`, determined by independent bounded traversal ∧ count never returns a cached or upper-bound-only result ∧ normalized count at least the observation-window count bound ∨ zero capacity returns exact count zero without traversal or callbacks
  ∧ ∀ result elements: the suffix remaining after removing the first normalized count elements from that original observation window, in source observation order ∧ nonpositive counts retain all elements of the original window
  ∧ ∀ traversal: each independent traversal is fresh and no result cache or ring buffer is used ∧ repeated traversal assumes pure callbacks and may recompute the same result ∧ callback state held by value is preserved in the source copy, while referenced or static callback state remains shared
  ∧ ∀ producer source: skipped and retained values follow existing iterator callback timing ∧ Repeatedly invokes its callback once per visited value, including skipped values ∧ Iterate invokes its step only between visited values ∧ count and later independent traversal may repeat callbacks under the pure-callback assumption
  ∧ ∀ nonempty-result traversal: never advances beyond the original window, the final retained value, or actual endpoint ∧ source count is an upper bound and does not replace checking traversal exhaustion ∧ actual empty traversal, including Cycle over an empty source despite a nonzero count bound, yields no elements and invokes no callbacks
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ result: independently owning lazy suffix, with no eager `Vector`, nested result, absence sentinel, status wrapper, preflight predicate, transducer-only arity, result cache, or ring buffer
  ∧ ∀ MapEntry input ∨ external C++ range ∨ non-cljonic source ∨ invalid count type ∨ wrong arity: rejected at compile time with a targeted diagnostic naming `drop` and its supported count/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: `drop` becomes a lazy bounded suffix primitive; the operation owns a count and source copy, observes no callbacks during construction, uses independent exact traversal for result cardinality without caching, and preserves the original bounded observation window
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-16, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-039(x).
  ∀ `take_while(predicate, source)`: accepts exactly one predicate followed by one cljonic source ∧ returns an explicit owning `TakeWhile` producer with the source's element type, rather than a materialized collection
  ∧ ∀ source: a `Collection` or `Producer` admitted under `REQ-FN-041`, including nested `TakeWhile` and `DropWhile` sources ∧ external C++ ranges, containers, arrays, and a `MapEntry` value used as the source: rejected at compile time
  ∧ ∀ construction: owns independent copies of source and predicate ∧ invokes neither the predicate nor source `Producer` callbacks ∧ ¬∃ borrowed source lifetime, materialized result cache, result-capacity template parameter, or transducer-only arity
  ∧ ∀ observation window: the original source traversal limited to at most `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE` source elements and actual iterator exhaustion ∧ respects any smaller source traversal window ∧ determining a traversal budget does not require a preliminary exact-count traversal
  ∧ ∀ traversal: yields only the initial consecutive elements for which the predicate returns `true` ∧ evaluates the predicate exactly once per examined element ∧ evaluates but does not yield the first false element ∧ stops at that failure, source exhaustion, or the observation bound
  ∧ ∀ first false element: its production and predicate evaluation MAY occur to establish the boundary ∧ no subsequent source value is produced or examined ∧ no advance beyond the final source element of the observation window
  ∧ ∀ consumer that stops early: no further source advancement or predicate invocation occurs independently of an explicit subsequent observation
  ∧ ∀ empty source traversal ∨ zero observation cap: yields no elements and invokes neither predicate nor source `Producer` callbacks
  ∧ ∀ result: `is_finite()` returns `true` for the explicitly bounded adapter result, including when the underlying source is unbounded ∧ ¬∃ claim of observing the underlying unbounded source completely
  ∧ ∀ `count(result)`: performs a fresh bounded traversal and returns the exact number of yielded elements ∧ invokes the predicate and source callbacks according to that traversal ∧ preserves the stored source and predicate ∧ shares no cache with subsequent traversal
  ∧ ∀ predicate, ownership, storage, ordering, consumer admission, and rejected calls: follows `REQ-FN-041`
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ `NoRttiConstraint` ∧ preserves input values under their existing authorized external-effect contracts
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-03, compound_by_design: true}

λ REQ-FN-040(x).
  ∀ `drop_while(predicate, source)`: accepts exactly one predicate followed by one cljonic source ∧ returns an explicit owning `DropWhile` producer with the source's element type, rather than a materialized collection
  ∧ ∀ source: a `Collection` or `Producer` admitted under `REQ-FN-041`, including nested `TakeWhile` and `DropWhile` sources ∧ external C++ ranges, containers, arrays, and a `MapEntry` value used as the source: rejected at compile time
  ∧ ∀ construction: owns independent copies of source and predicate ∧ invokes neither the predicate nor source `Producer` callbacks ∧ ¬∃ borrowed source lifetime, materialized result cache, result-capacity template parameter, or transducer-only arity
  ∧ ∀ observation window: the original source traversal limited to at most `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE` source elements and actual iterator exhaustion ∧ respects any smaller source traversal window ∧ determining a traversal budget does not require a preliminary exact-count traversal
  ∧ ∀ traversal: skips only the initial consecutive elements for which the predicate returns `true` ∧ evaluates the predicate exactly once per examined prefix element, including the first false element ∧ retains the first false element and all subsequent elements of the original observation window
  ∧ ∀ traversal after the first predicate failure: invokes no further predicate calls ∧ subsequent matching elements remain in the result ∧ obtaining the first yielded value MAY require examining the entire matching prefix
  ∧ ∀ skipped elements: consume the original source observation budget ∧ ¬∃ replenishment of that budget or restart of the source after the skipped prefix ∧ no advance beyond the final source element of the observation window
  ∧ ∀ consumer that stops early: no further source advancement or predicate invocation occurs independently of an explicit subsequent observation
  ∧ ∀ all-true observation window ∨ empty source traversal ∨ zero observation cap: yields no elements ∧ empty traversal and zero cap invoke neither predicate nor source `Producer` callbacks
  ∧ ∀ result: `is_finite()` returns `true` for the explicitly bounded adapter result, including when the underlying source is unbounded ∧ ¬∃ claim of observing the underlying unbounded source completely
  ∧ ∀ `count(result)`: performs a fresh bounded traversal and returns the exact number of yielded elements ∧ invokes the predicate only through the first false element and source callbacks according to that traversal ∧ preserves the stored source and predicate ∧ shares no cache with subsequent traversal
  ∧ ∀ predicate, ownership, storage, ordering, consumer admission, and rejected calls: follows `REQ-FN-041`
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ `NoRttiConstraint` ∧ preserves input values under their existing authorized external-effect contracts
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-03, compound_by_design: true}

λ REQ-FN-041(x).
  ∀ `TakeWhile` ∨ `DropWhile`: admitted to the closed cljonic producer/source domain ∧ extends the source admission of `map`, `reduce`, `filter`, `filterv`, `take`, `drop`, `cycle`, `seq`, `into`, and `fits_into`, and the sequenceable domain of `count` and `is_empty`, without changing previously supported types' behavior
  ∧ ∀ nested adapters: admitted as sources without requiring their producer type to be default-constructible or copy-assignable merely for traversal ∧ source element types still satisfy `NothrowCollectionElement`
  ∧ ∀ owned source and predicate: copy-constructible without throwing ∧ captures that prevent predicate default construction or assignment do not by themselves reject a factory call
  ∧ ∀ predicate: follows the `filter` admission contract in `REQ-FN-035` (should be pure, must not allocate, nothrow-invocable on const source elements, exact `bool` result, safe inspectable parameter conversions, and generic-callable nothrow invocation fallback)
  ∧ ∀ traversal, including exact counting: uses fresh predicate state copied from the stored predicate and the source's existing traversal-copy semantics ∧ no cross-traversal cache ∧ callback state owned by value remains unchanged in the producer ∧ effects through references or static storage remain shared only as permitted by the underlying callback/source contract
  ∧ ∀ exact-count query followed by traversal or preflight followed by materialization: evaluations MAY repeat ∧ count/fit predictions apply when the independent traversals yield the same values ∧ ¬∃ promise of agreement when authorized external callback state changes those values
  ∧ ∀ producer default construction, assignment, or storage as a collection element: conditional on the corresponding existing nothrow storage capabilities ∧ ¬∃ relaxation of `NothrowCollectionElement`
  ∧ ∀ Map source: yields `MapEntry` values ∧ String yields characters ∧ Queue preserves FIFO order ∧ Map and Set prefix/suffix membership and result order depend on semantically unordered traversal
  ∧ ∀ producer creation and traversal: no additional element equality or ordering capability ∧ producer parameter equality and Map-key/Set-element admission remain unavailable because an owned component is callable
  ∧ ∀ `equal` ∨ `not_equal`: admits adapter observations in the sequential equality family subject to the existing element-comparison capability and safe-conversion rules, independently of producer parameter equality
  ∧ ∀ `is_empty`: retains `count(value) == 0` semantics ∧ `fits_into` retains finite-source exact-count preflight for Vector, Queue, and String and insertion-sensitive preflight for Map and Set ∧ these observations MAY now invoke the adapter predicate and source callbacks without changing existing types' contracts
  ∧ ∀ `next` and `rest` applied to these adapters or dependent Cycles: governed by the active `REQ-FN-002A4` and `REQ-FN-002A6` tail extension after separate explicit implementation approval and verification ∧ adapter tails are deferred and callback-free at creation, while finite adapter-source Cycle tails eagerly determine bounded length for compact rotation
  ∧ ∀ `has_next`: admits these adapters and dependent Cycles, as well as every producer admitted by `next` under `REQ-FN-002A3` ∧ returns true exactly when the `next` result has an observable first element ∧ callback behavior follows `next` plus first-element observation
  ∧ ∀ `first`: admits these adapters and Cycles over them under `REQ-FN-002A1`, with only-needed first-element evaluation, original-window bounds, default empty results, and existing callback-state rules ∧ producer-first support is active after separate explicit implementation approval and verification
  ∧ ∀ invalid source, predicate, or arity: rejected at compile time with a targeted diagnostic naming the operation and its supported source/predicate domain
  ∧ ∀ lifecycle: contracts are binding but implementation approval and verification remain explicit and separate for `take_while` and `drop_while` ∧ no publication or implementation claim follows from contract approval
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-04, compound_by_design: true}

λ REQ-FN-042(x).
  ∀ `take_last(count, source)`: accepts a count followed by exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, or DropWhile producer)
  ∧ ∀ count: signed or unsigned integer type other than Boolean or character types, whose nonnegative type range fits `std::size_t` ∧ nonpositive counts normalize to zero before unsigned conversion ∧ positive counts are preserved without wrapping or truncation
  ∧ ∀ result: bounded owning `Vector` with the source element type and compile-time capacity equal to the source's observable-count bound (`Collection`'s `Capacity` ∨ `Producer`'s configured observation cap), saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE` ∧ runtime count does not change the result type or capacity
  ∧ ∀ observation window: original source traversal bounded by `source.count()` and result capacity, plus actual iterator exhaustion ∧ unbounded producers contribute the configured observation-cap window
  ∧ ∀ result elements: up to `min(normalized count, observable window length)` elements from the end of that original window, as presented by source iteration ∧ zero or negative count yields no elements ∧ a count at least the window length yields the complete window ∧ oversized counts do not fail
  ∧ ∀ zero count ∨ negative count ∨ zero result capacity ∨ actual empty traversal: return an empty typed Vector without beginning traversal or invoking producer callbacks
  ∧ ∀ nonempty result: traverse the original window once ∧ never require a second producer observation or cache ∧ never advance beyond the actual endpoint or window bound
  ∧ ∀ producer: callback timing follows its existing traversal contract ∧ Repeatedly invokes its callback once per visited value ∧ Iterate invokes its step only between visited values ∧ callback state stored by value is preserved in the source, while referenced or static callback state remains shared
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ result: independently owning bounded suffix with no nested result, absence sentinel, status wrapper, preflight predicate, or transducer-only arity
  ∧ ∀ MapEntry input ∨ external C++ range ∨ non-cljonic source ∨ invalid count type ∨ wrong arity: rejected at compile time with a targeted diagnostic naming `take_last` and its supported count/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: the stakeholder approved the binding `take_last(count, source)` contract on 2026-11-19 as the suffix counterpart to bounded take/drop behavior, with count-first safe count admission, source-bound owning-Vector capacity, no prepass or callback-free early empty, and producer observation limited to the original configured window
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-19, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-043(x).
  ∀ `drop_last(count, source)`: accepts a count followed by exactly one cljonic source ∧ `drop_last(source)` accepts exactly one cljonic source and is equivalent to `drop_last(1, source)`
  ∧ ∀ count: signed or unsigned integer type other than Boolean or character types, whose nonnegative type range fits `std::size_t` ∧ nonpositive counts normalize to zero before unsigned conversion ∧ positive counts are preserved without wrapping or truncation
  ∧ ∀ source: a Vector, Map, Set, Queue, or String collection, or an admitted producer including Range, Repeat, Cycle, Iterate, Repeatedly, TakeProducer, DropProducer, TakeWhile, or DropWhile
  ∧ ∀ result: finite owning `DropLastProducer` with the source element type ∧ owns copies of the source and normalized count ∧ neither construction, nor source-only overload normalization, traverses the source or invokes source or callback work
  ∧ ∀ observation window: original source traversal bounded by `source.count()` and the configured producer or collection observation bound, plus actual iterator exhaustion ∧ unbounded producers contribute the configured observation-cap window
  ∧ ∀ result elements: all elements from that original window except the final `min(normalized count, observable window length)` elements, as presented by source iteration ∧ nonpositive or zero count retains the complete window ∧ a count at least the window length yields no elements
  ∧ ∀ count ∨ count(source_only): exact `count(result)` is the number of retained elements in an independent bounded observation of the original window ∧ it does not materialize or cache the suffix or result
  ∧ ∀ traversal: independently repeated traversals may repeat source and pure callback work ∧ neither a ring buffer nor source, result, callback, or cross-traversal caching is allowed
  ∧ ∀ producer: callback timing follows the existing traversal contract ∧ Repeatedly may recompute pure callback work ∧ Iterate advances only by existing visitation rules ∧ callback state stored by value is preserved in the source, while referenced or static callback state remains shared
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ result: no nested result, absence sentinel, status wrapper, eager collection, or transducer-only arity
  ∧ ∀ MapEntry input ∨ external C++ range ∨ non-cljonic source ∨ invalid count type ∨ wrong arity: rejected at compile time with a targeted diagnostic naming `drop_last` and its supported count/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: the stakeholder approved the lazy `DropLastProducer` upsert of `drop_last(count, source)` and the Clojure-style `drop_last(source)` source-only default-one overload, preserving count-first compatibility while replacing eager bounded-prefix materialization
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-17, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-044(x).
  ∀ `butlast(source)`: accepts exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, or DropWhile producer)
  ∧ ∀ source: rejected at compile time when it is MapEntry, an external C++ range, or another non-cljonic source
  ∧ ∀ result: finite owning `DropLastProducer<int, Source>` of the source element type, configured to remove exactly one final element; the former eager `Vector` result is retired
  ∧ ∀ construction: copies the source and count value one without traversal or callback invocation
  ∧ ∀ result elements: all elements from the original bounded observation window except its final element, as presented by source iteration
  ∧ ∀ count(result): exact retained-element count from an independent bounded observation of the original window, without materializing or caching the result or suffix
  ∧ ∀ traversal: independent traversals may repeat pure source and callback work ∧ no ring buffer or result/source/callback/cross-traversal cache is allowed
  ∧ ∀ source: actual exhaustion and configured observation cap bound traversal ∧ empty sources yield an empty producer
  ∧ ∀ producer: callback timing follows its existing traversal contract ∧ Repeatedly may recompute pure callback work ∧ Iterate advances only by existing visitation rules ∧ callback state stored by value is preserved in the owned source, while referenced or static callback state remains shared
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ result: no nested result, absence sentinel, status wrapper, or preflight
  ∧ ∀ wrong arity ∨ invalid source: rejected at compile time with a targeted diagnostic naming `butlast` and its supported source domain
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: `butlast` replaces its former eager Vector result with the lazy `DropLastProducer<int, Source>` result, removing exactly the final element of the source's original bounded observation window
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-17, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-045(x).
  ∀ `take_nth(n, source)`: accepts a stride followed by exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, or DropWhile producer)
  ∧ ∀ stride: signed or unsigned integer type other than Boolean or character types, whose nonnegative type range fits `std::size_t` ∧ nonpositive strides normalize to zero before unsigned conversion
  ∧ ∀ result: finite owning `TakeNthProducer` with the source element type ∧ construction copies the stride and source without traversal or callback invocation ∧ runtime stride does not change the element type or lazy producer identity
  ∧ ∀ observation window: original source traversal bounded by `source.count()` and the collection maximum, plus actual iterator exhaustion ∧ unbounded producers contribute the configured observation-cap window
  ∧ ∀ result elements: the elements at zero-based offsets `0, n, 2n, ...` in the original window, as presented by source iteration ∧ stride `n == 1` returns the complete window
  ∧ ∀ nonpositive stride ∨ actual empty traversal: return an empty producer without beginning traversal or invoking producer callbacks
  ∧ ∀ count: nonpositive strides return zero ∧ otherwise return `ceil(observed_count / stride)`, capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ nonempty result: lazy traversal selects offsets by a single traversal index ∧ never advance beyond the actual endpoint or observation bound
  ∧ ∀ producer: callback timing follows its existing traversal contract ∧ Repeatedly invokes its callback once per visited value ∧ Iterate invokes its step only between visited values ∧ callback state stored by value is preserved in the source, while referenced or static callback state remains shared
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ MapEntry input ∨ external C++ range ∨ non-cljonic source ∨ invalid stride type ∨ wrong arity: rejected at compile time with a targeted diagnostic naming `take_nth` and its supported stride/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves the source value ∧ `NoRttiConstraint`
  rationale: the stakeholder approved `take_nth(n, source)` as the count-first strided member of the bounded collection-shaping family, selecting the first observed element and every following `n`th offset while lazily preserving the original observation window
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-16, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-046(x).
  ∀ `last(source)`: accepts exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, a `MapEntry` value, or a Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, or DropWhile producer, including nested adapters and Cycles over admitted sources)
  ∧ ∀ `Vector` ∧ `String`: `last` returns the logical element at the final index without removal
  ∧ ∀ `Queue`: `last` returns the final element in the Queue's FIFO traversal order without removal
  ∧ ∀ `Set`: `last` MAY return one stored element as presented by the implementation's `LogicalTraversalOrder` ∧ ∀ caller: ¬∃ reliance on which element is returned because the `Set`'s `LogicalTraversalOrder` is semantically unordered
  ∧ ∀ nonempty_map: `last` returns one value-semantic `MapEntry` value from the `Map`'s `LogicalTraversalOrder` ∧ ∀ caller: ¬∃ reliance on which entry is returned because the `Map`'s `LogicalTraversalOrder` is semantically unordered
  ∧ ∀ map_entry_value: `last` returns its value
  ∧ ∀ composition: `last(first(map))` returns the value
  ∧ ∀ empty_sequenceable_collection: `last` returns the input's `DefaultElement`
  ∧ ∀ producer: `last` admits `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, and `DropWhile` and returns an owning copy of the final element in the producer's observable logical traversal
  ∧ ∀ producer element type: preserves that type ∧ a yielded `MapEntry` is returned whole rather than projected to its value ∧ ¬∃ additional element equality, ordering, or producer default-construction or assignment requirement
  ∧ ∀ empty producer observation: returns the element type's `DefaultElement`, including when the bounded adapter window yields no element or a Cycle's source traversal is empty
  ∧ ∀ producer at observation cap zero: returns `DefaultElement` without starting source traversal or invoking source or predicate callbacks
  ∧ ∀ producer observation: respects the original capped source window, any smaller source window, and actual traversal exhaustion ∧ skipping never replenishes that budget
  ∧ ∀ producer last access: evaluates the entire observable window exactly once, tracking the final observed element ∧ ¬∃ preliminary exact-count traversal, materialization, cached result, or second producer observation ∧ never advances beyond the actual endpoint or window bound
  ∧ ∀ `TakeWhile` last access: evaluates its predicate in order, stopping at the first false candidate or window exhaustion, and returns the final candidate for which the predicate was true
  ∧ ∀ `DropWhile` last access: scans the entire matching prefix within the original window and returns the final observed element of the remaining window
  ∧ ∀ `Cycle` last access: traverses its configured observation window from the Cycle's current logical starting position under the existing restart policy ∧ ¬∃ source exact-count prepass or window restart beyond that policy
  ∧ ∀ producer: callback timing follows its existing traversal contract ∧ Repeatedly invokes its callback once per visited value ∧ Iterate invokes its step only between visited values ∧ callback state stored by value is preserved in the source, while referenced or static callback state remains shared
  ∧ ∀ repeated `last` calls: starts a fresh traversal under the source's existing traversal-copy rules ∧ ¬∃ cross-call cache ∧ preserves stored value-held state ∧ effects through references or static storage remain shared only as permitted by the underlying callback/source contract
  ∧ ∀ result: independently owning single value with no nested result, absence sentinel, status wrapper, preflight predicate, or transducer-only arity
  ∧ ∀ `last`: preserves the input ∧ `constexpr` ∧ `noexcept` ∧ non-mutating ∧ non-allocating ∧ `NoRttiConstraint`
  ∧ ∀ unsupported_input, including external ranges, containers, arrays, and scalars, ∨ wrong arity: fails compilation with one targeted diagnostic naming `last` and its supported collection, `MapEntry`, and producer domains
  ∧ ∀ lifecycle: the contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: the stakeholder approved `last(source)` as the single-element counterpart of `butlast` and `take_last(1, source)` within the bounded collection-shaping family, promoting the deferred map/entry access drafts (`REQ-FN-002A`–`002B`) into this binding contract while `key` and `val` remain deferred
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-20, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-047(x).
  ∀ `dedupe(source)`: accepts exactly one cljonic source (a Vector, Map, Set, Queue, or String collection, or a Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, or Dedupe producer)
  ∧ ∀ source: MapEntry, external C++ range, container, array, and other non-cljonic sources are rejected at compile time
  ∧ ∀ result: an explicit named `Dedupe` owning producer with no bounded owning collection result and no result-capacity template parameter
  ∧ ∀ `Dedupe`: owns its source copy and yields source elements in original traversal order while removing only consecutive equal elements
  ∧ ∀ source element: satisfies `StableEqualityComparable` ∧ `NothrowStableEqualityComparable` ∧ the no-throwing element-storage contract
  ∧ ∀ admitted element: may be a scalar, scoped enumeration, collection, producer with stable parameters, `MapEntry`, `Variant`, or opaque user-defined class whose own non-throwing `operator==` supplies stable equality
  ∧ ∀ composite element: recursive admission applies only when every stored component the library can analyze satisfies stable equality; raw floating-point elements, callable elements, and storable-but-not-comparable elements are rejected
  ∧ ∀ construction: copies the source by value, performs no source traversal, equality check, or materialization, and stores no borrowed source or materialized cache
  ∧ ∀ traversal: each independent traversal begins from the source's existing traversal position and copy rules ∧ consecutive equality comparisons are performed at output boundaries ∧ equality does not introduce hidden mutable state or alter the source
  ∧ ∀ count ∧ is_empty: follow fresh bounded traversals of the producer and return exact observable output cardinality and whether that cardinality is zero
  ∧ ∀ complete conversion: uses `into` with an admitted bounded destination ∧ `fits_into` reports whether the complete result fits under the existing preflight rules
  ∧ ∀ unbounded_source: remains subject to the library's configured observable traversal cap and returns at most that many source observations in one Dedupe traversal
  ∧ ∀ repeated traversal: preserves stored value-held source state ∧ effects through references or static storage remain shared only as authorized by the underlying source contract
  ∧ ∀ `Map` ∧ `Set`: traversal order is semantically unordered ∧ consecutive duplicate suppression follows the source's presented logical traversal
  ∧ ∀ `Vector`: index traversal order is preserved ∧ `Queue`: FIFO traversal order is preserved ∧ `String`: characters are yielded in source order
  ∧ ∀ nested composition: admits existing producer values, including Dedupe producers, and source-taking free functions under their normal producer contracts ∧ nested Dedupe calls remove consecutive duplicates across the outer producer's complete observable traversal
  ∧ ∀ invalid call ∨ wrong arity: fails compilation with one targeted diagnostic naming `dedupe` and its supported source domain
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ non-Rtti ∧ no transducer-only arity or hidden lazy-sequence machinery
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: the stakeholder approved `dedupe(source)` on 2026-11-30 as a named explicit producer for consecutive duplicate removal, composed through existing source consumers and materialized with `into`, with no bounded owning collection result
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-30, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-048(x).
  ∀ `distinct(source)`: accepts exactly one cljonic source and returns an explicit owning `Distinct` producer
  ∧ ∀ source: admitted exactly when it is a capability-compatible `CljonicSource` with stable-equality source elements ∧ `Map`, `Set`, and `MapEntry` are operation-specific exclusions ∧ producer registration requires no `distinct` source-consumer edit
  ∧ ∀ source: external C++ range, container, array, scalar, and other non-cljonic sources are rejected at compile time
  ∧ ∀ result: an explicit named `Distinct` owning producer with no bounded owning collection result and no result-capacity template parameter
  ∧ ∀ `Distinct`: owns a copy of the source and yields source elements once according to stable equality with every earlier yielded element
  ∧ ∀ source element: satisfies `StableEqualityComparable` ∧ `NothrowStableEqualityComparable` ∧ the no-throwing element-storage contract
  ∧ ∀ admitted element: may be a scalar, scoped enumeration, collection, producer with stable parameters, `MapEntry`, `Variant`, or opaque user-defined class whose own non-throwing `operator==` supplies stable equality
  ∧ ∀ opaque user-defined element: the library neither inspects nor verifies hidden member types or member equality semantics
  ∧ ∀ opaque user-defined element: the type author remains responsible for equality validity and stability, including any floating-point, wrapper, pointer, or other hidden component that could make equality unstable or semantically unsuitable
  ∧ ∀ unavailable ∨ potentially throwing user-defined equality: outside the `StableEqualityComparable` and `NothrowStableEqualityComparable` domains ∧ rejected at compile time
  ∧ ∀ composite element: recursive admission applies only when every stored component the library can analyze satisfies stable equality; raw floating-point elements, callable elements, and storable-but-not-comparable elements are rejected
  ∧ ∀ construction: copies the source by value, performs no source traversal, equality check, or materialization, and stores no borrowed source or materialized cache
  ∧ ∀ traversal: each independent traversal begins from the source's existing traversal position and copy rules ∧ for every candidate element, compares it against earlier yielded elements ∧ yields it only when no earlier yielded element is equal
  ∧ ∀ count ∧ is_empty: follow fresh bounded traversals of the producer and return exact observable output cardinality and whether that cardinality is zero
  ∧ ∀ complete conversion: uses `into` with an admitted bounded destination ∧ `fits_into` reports whether the complete result fits under the existing preflight rules
  ∧ ∀ unbounded_source: remains subject to the library's configured observable traversal cap and returns at most that many source observations in one Distinct traversal
  ∧ ∀ repeated traversal: preserves stored value-held source state ∧ effects through references or static storage remain shared only as authorized by the underlying source contract
  ∧ ∀ `Vector`: index traversal order is preserved ∧ `Queue`: FIFO traversal order is preserved ∧ `String`: characters are yielded in source order
  ∧ ∀ nested composition: every accepted source type may be the top-level type ∧ Dedupe and Distinct producers may be nested in valid combinations under source-taking producer operations
  ∧ ∀ invalid call ∨ wrong arity: fails compilation with one targeted diagnostic naming `distinct` and its supported source domain
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ non-Rtti ∧ no transducer-only arity or hidden lazy-sequence machinery
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: the stakeholder approved `distinct(source)` as a named explicit producer that removes every repeated value across capability-compatible cljonic sources, with no bounded owning collection return contract and no producer-kind source-consumer edit
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-23, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-049(x).
  ∀ `ffirst(argument)`: accepts exactly one argument admitted by the `first` free-function API ∧ returns `first(first(argument))`
  ∧ ∀ argument admitted by `first`: `ffirst` is defined only when the value returned by `first(argument)` is also admitted by the `first` free-function API
  ∧ ∀ admitted argument: each nested `first` traversal is bounded by its existing first-access observation policy ∧ evaluates only what is needed to obtain its first observable value or establish its absence
  ∧ ∀ intermediate value returned by the outer `first`: when admitted by `first`, the result is that value's first result under `REQ-FN-002A1`
  ∧ ∀ absent value at either nested `first` operation: follows the underlying `first` contract's typed `DefaultElement` behavior ∧ adds no result wrapper or nested materialization
  ∧ ∀ `Map` ∨ `Set` supplied as the argument to either nested `first` call: follows the existing unordered `LogicalTraversalOrder` policy ∧ no choice of first element is semantically significant
  ∧ ∀ repeated traversal: preserves the argument and any nested source value-held state ∧ callback-backed effects remain governed by the underlying `first` contract
  ∧ ∀ `ffirst`: is constexpr when the nested `first` operations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ argument not admitted by `first` ∨ intermediate value not admitted by `first`: fails compilation with one targeted diagnostic naming `ffirst` and its supported nested domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `ffirst(argument)` composes two calls to the `first` free-function API; each call therefore uses that API's admission, traversal, and typed-absence behavior, without introducing a materialized nested result
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-04, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-050(x).
  ∀ `has_ffirst(argument)`: accepts exactly one argument admitted by the `first` free-function API ∧ returns true iff the argument has a first observable value and that value has a first observable value under `first`
  ∧ ∀ argument admitted by `first`: `has_ffirst` is defined only when the first observable value, if present, is itself admitted by the `first` free-function API
  ∧ ∀ absent first observable value at either step: returns false; typed defaults returned by `first` do not count as observable values for this preflight
  ∧ ∀ collection or producer argument: determines outer presence and obtains its first value from one first-access observation, without separately observing the argument again
  ∧ ∀ inner collection or producer value: determines inner presence under the existing first-access observation policy
  ∧ ∀ producer observation: respects the existing observation limit and callback behavior of `first` and `has_first` ∧ invokes no callback when the observation limit is zero ∧ performs no exact-count traversal or materialization
  ∧ ∀ `MapEntry` argument: outer presence is true because `first(MapEntry)` returns its key ∧ inner presence is determined from that key when it is admitted by `first`
  ∧ ∀ `Map` ∨ `Set` at either step: follows the existing unordered `LogicalTraversalOrder` policy ∧ no choice of first element is semantically significant
  ∧ ∀ operation: preserves argument and nested value-owned state ∧ constexpr when underlying observations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ argument not admitted by `first` ∨ outer first value not admitted by `first`: fails compilation with one targeted diagnostic naming `has_ffirst` and its supported nested domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `has_ffirst` preflights whether both nested first-access steps observe a value, while honoring producer callback behavior and avoiding a repeated outer observation
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-04, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-051(x).
  ∀ `find(map, key)`: accepts exactly one `Map<K, V, N>` followed by one key admitted by the Map's existing key-lookup contract
  ∧ ∀ present key: returns an owning value-semantic `MapEntry<K, V>` containing the matching key and its associated value
  ∧ ∀ absent key: returns the default value of `MapEntry<K, V>` ∧ `contains(map, key)` remains the authoritative way to distinguish absence from a present entry whose fields equal their default values
  ∧ ∀ lookup: uses the Map's existing stable key-equality and safe key-admission rules ∧ requires no equality capability for mapped values ∧ performs no mutation, insertion, allocation, throw, or change of traversal state
  ∧ ∀ result: requires the default `MapEntry<K, V>` and owning entry construction to satisfy the existing MapEntry and no-throw element-construction requirements
  ∧ ∀ wrong arity ∨ non-Map input ∨ key outside the supported lookup domain: fails compilation with one targeted diagnostic naming `find` and its supported Map/key domain
  ∧ ∀ `find`: preserves the input ∧ is `constexpr` ∧ non-throwing ∧ non-allocating ∧ non-mutating
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: the approved `find(map, key)` operation returns the matching map entry, while an absent key yields the default MapEntry; `contains` distinguishes absence from a present default-valued entry
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-06, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-052(x).
  ∀ `flatten(source)`: accepts exactly one source ∧ returns an owning finite Flatten Producer that incrementally emits all admitted leaf values
  ∧ ∀ Flatten Producer tail: is admitted by `next`, `rest`, `has_next`, and `has_rest` under the existing producer-tail forwarding contract
  ∧ ∀ `next(flattened)` ∨ `rest(flattened)`: removes the first observable flattened leaf and preserves the Flatten Producer type and source ownership
  ∧ ∀ `has_next(flattened)` ∨ `has_rest(flattened)`: reports whether the corresponding Flatten tail has an observable leaf
  ∧ ∀ top-level source: admitted exactly when it is a capability-compatible `CljonicSource` ∧ `Map`, `Set`, and `MapEntry` are operation-specific exclusions ∧ producer registration requires no `flatten` source-consumer edit
  ∧ ∀ nested source: admitted only when it is a capability-compatible nested `CljonicSource` or scalar leaf under the same `Map`, `Set`, and `MapEntry` exclusions ∧ `String` contributes `char` leaves ∧ scalar values other than a nested `String` are atomic leaf values
  ∧ ∀ traversal: recursively follows admitted nested sequences in depth-first left-to-right order ∧ emits each leaf once ∧ preserves `Vector` order, `Queue` FIFO order, `String` character order, and each admitted Producer's defined observation semantics
  ∧ ∀ `String`: is a sequence of `char` values at top level and in any nesting position ∧ no nested traversal of an individual `char` occurs
  ∧ ∀ `Map` ∨ `Set` ∨ `MapEntry` ∨ external range ∨ external container ∨ array ∨ unsupported nested type: rejected at compile time
  ∧ ∀ scalar leaf: valid in a nested position only when it contributes to one common result element type ∧ a scalar is never a valid top-level source
  ∧ ∀ leaf types: all emitted values share one deterministically deduced common leaf type ∧ differing types may convert only through the existing cljonic conversion rules ∧ no new implicit promotion, unification, or type-erasure rule is introduced
  ∧ ∀ invalid common leaf type: fails compilation with one targeted diagnostic naming `flatten` and the rejected leaf type combination
  ∧ ∀ wrong arity: fails compilation with one targeted diagnostic naming `flatten` and the one-source arity
  ∧ ∀ maximum output count: statically deduces the recursive maximum leaf count from nested collection capacities and Producer bounds ∧ accounts for `String` character capacity ∧ does not count scalar top-level or unsupported values
  ∧ ∀ deduced maximum output count: is a producer observation bound, not an allocation size ∧ must not exceed the established cljonic compile-time maximum collection capacity ∧ if exceeded: fails compilation with one targeted diagnostic naming `flatten` rather than silently truncating or clamping
  ∧ ∀ caller: supplies no output capacity parameter on the normal interface ∧ no dynamic storage, heap allocation, intermediate collection materialization, eager flattening, or dynamically growing traversal state is introduced
  ∧ ∀ Flatten Producer: owns its source or otherwise follows existing owning-Producer conventions ∧ does not depend on an externally referenced source lifetime ∧ exposes the deduced common leaf type and maximum output count through existing Producer conventions
  ∧ ∀ independent traversal: follows existing Producer reuse and consumption semantics ∧ may be composed with existing producer operations and consumed by existing materialization operations such as `into`
  ∧ ∀ `flatten`: is constexpr when its admitted sources and Producer implementation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI ∧ introduces no separate producer protocol or hidden lazy-sequence machinery
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `flatten(source)` adapts Clojure's recursive flattening behavior to cljonic's bounded, statically typed, owning Producer model: admitted sequences are traversed deeply and in source order, without dynamic storage or an owning materialized result, while existing Producer composition and materialization remain available; capability-compatible source admission replaces the operation's former supported-producer kind list
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-23, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-053(x).
  ∀ `fnext(argument)`: accepts exactly one argument ∧ returns `first(next(argument))`
  ∧ ∀ argument: is admitted by `next` under the existing collection and producer tail contracts ∧ the returned tail is admitted by `first` under the existing first-access contract
  ∧ ∀ collection argument: `next` preserves the collection kind and logical tail order ∧ `first` returns the tail's first observable element or the tail element type's `DefaultElement`
  ∧ ∀ producer argument: constructs the existing owned tail result ∧ `first` observes only what it needs under the producer's configured observation policy
  ∧ ∀ `Vector` ∧ `Queue` ∧ `String`: preserves the existing source order ∧ `Map` ∧ `Set`: follows the existing unordered `LogicalTraversalOrder` policy ∧ no choice of tail element is semantically significant
  ∧ ∀ tail absence: follows the underlying `first(next(argument))` composition's typed `DefaultElement` behavior ∧ adds no result wrapper or nested materialization
  ∧ ∀ repeated traversal: preserves stored source and callback state ∧ callback and traversal effects follow the existing `next` and `first` contracts
  ∧ ∀ `fnext`: is constexpr when the nested `next` and `first` operations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ argument unsupported by `next` ∨ returned tail unsupported by `first`: fails compilation with one targeted diagnostic naming `fnext` and its supported collection and producer domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `fnext(argument)` is the composition `first(next(argument))`, using the existing tail and first-access contracts without introducing a separate result or traversal model
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-09, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-054(x).
  ∀ `has_fnext(argument)`: accepts exactly one argument admitted by `next` under the existing collection and producer tail contracts
  ∧ ∀ result: returns true iff `fnext(argument)` has an observable result ∧ typed absence or a tail's typed `DefaultElement` does not count as an observed value
  ∧ ∀ collection argument: returns false for an empty or singleton logical collection ∧ returns true for a collection with at least two logical elements
  ∧ ∀ producer argument: constructs or derives the existing `next` tail under its configured observation policy ∧ determines presence without an exact-count prepass or complete materialization
  ∧ ∀ repeated traversal: preserves stored source and callback state ∧ callback and traversal effects follow the existing `next` and `first` contracts
  ∧ ∀ `Map` ∧ `Set`: logical tail membership follows the existing unordered `LogicalTraversalOrder` policy ∧ no choice of tail element is semantically significant
  ∧ ∀ `has_fnext`: is constexpr when the nested `next` and first-observation operations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ argument unsupported by `next`: fails compilation with one targeted diagnostic naming `has_fnext` and its supported collection and producer domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `has_fnext(argument)` preflights whether `fnext(argument)` has an observable second-element position, using existing tail presence and absence behavior without introducing a separate tail or result model
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-09, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-055(x).
  ∀ `frequencies(source)`: accepts exactly one cljonic source and returns an owning `Map<Element, std::size_t, Capacity>` containing one entry per distinct observed source element
  ∧ ∀ source: admitted exactly when it satisfies `CljonicSource`, and no producer kind whitelist narrows that domain
  ∧ ∀ result entry: the key is the source element value and the mapped value is the exact count of occurrences observed for that element
  ∧ ∀ result capacity: is the source's observable-count bound — a collection contributes its `Capacity`, a producer contributes its configured observation bound, and any result bound is saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ source element: satisfies `StableEqualityComparable`, `NothrowStableEqualityComparable`, and the no-throwing element-storage contract, so it may be used as a Map key
  ∧ ∀ source traversal: visits each source value once per logical occurrence in source observation order and increments that element's result count ∧ a distinct source element contributes exactly one Map entry
  ∧ ∀ result count: is exact for the source's complete observable traversal ∧ never exceeds `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE` and requires no additional count overflow representation
  ∧ ∀ empty source ∨ zero result capacity: returns an empty typed Map without source traversal or callback invocation
  ∧ ∀ `Map` ∨ `Set` source: logical traversal order is semantically unordered ∧ the resulting Map's entry order carries no semantic significance
  ∧ ∀ `String` source: characters are distinct Map keys and each value is the character's occurrence count
  ∧ ∀ `MapEntry`, external C++ range or container, array, scalar, floating-point source element, callable source element, opaque element with unavailable or potentially throwing equality, or any unsupported source: rejected at compile time
  ∧ ∀ operation: copies and preserves source values ∧ copies producer state under existing producer traversal rules ∧ is constexpr when supported by the source and Map implementation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source or element type: fails compilation with one targeted diagnostic naming `frequencies` and its supported source and key domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure `frequencies(coll)` maps distinct elements to occurrence counts; cljonic adapts this to a bounded owning Map with source-derived capacity, stable Map-key equality, and existing collection and producer traversal semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-056(x).
  ∀ `group_by(callback, source)`: accepts exactly two arguments ∧ the callback is the first argument ∧ the source is the second argument
  ∧ ∀ callback: is invoked once for each logically observed source element ∧ returns the key for that element ∧ is pure ∧ non-allocating ∧ non-throwing
  ∧ ∀ source: admitted exactly when it is a capability-compatible `CljonicSource` ∧ callback-key and source-element capabilities are satisfied ∧ producer registration requires no `group_by` source-consumer edit
  ∧ ∀ result: is an owning bounded `Map<Key, Vector<Element, GroupCapacity>, MapCapacity>` containing one entry per distinct callback key
  ∧ ∀ result entry: maps each callback key to an owning Vector of the corresponding source elements in logical source observation order
  ∧ ∀ MapCapacity: is the source's observable-count bound ∧ is saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ GroupCapacity: for a group is the source's observable-count bound ∧ is saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ callback key: statically deduces one common key type ∧ satisfies `StableEqualityComparable`, `NothrowStableEqualityComparable`, and the no-throwing element-storage contract
  ∧ ∀ source element: satisfies the no-throwing element-storage contract ∧ may be placed in the result Vector
  ∧ ∀ source traversal: visits each source value once per logical occurrence ∧ invokes the callback once for that observation ∧ preserves corresponding-element order within every group
  ∧ ∀ empty source ∨ zero result capacity: returns an empty typed Map without source traversal or callback invocation
  ∧ ∀ `Map` ∨ `Set` source: logical traversal order is semantically unordered ∧ callback-key grouping is exact ∧ the resulting Map entry order carries no semantic significance
  ∧ ∀ `String` source: source elements are characters ∧ callback results partition the character observations in character order
  ∧ ∀ external C++ range or container, array, scalar, `MapEntry`, unsupported source or callback type, floating-point callback key, callable callback key, or opaque callback key with unavailable or potentially throwing equality: rejected at compile time
  ∧ ∀ operation: copies and preserves source values ∧ copies producer state under existing producer traversal rules ∧ is constexpr when supported by callback, source, Map, and Vector implementations ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source, callback, key, or element type: fails compilation with one targeted diagnostic naming `group_by` and its supported callback, source, key, and element domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure `group-by(f, coll)` maps callback keys to Vectors of corresponding elements in observation order; cljonic adapts this to a bounded owning Map of bounded owning Vectors, stable Map-key equality, source-derived capacities, and existing collection and producer traversal semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-057(x).
  ∀ `some(predicate, source)`: accepts exactly two arguments ∧ the predicate is the first argument ∧ the source is the second argument
  ∧ ∀ predicate: is invoked once per observed source element until the first logical-true result ∧ is pure ∧ non-allocating ∧ non-throwing
  ∧ ∀ source: is admitted under the repository `CljonicSource` capability/domain ∧ operation-specific predicate and result capabilities remain separate from source registration
  ∧ ∀ registered producer: remains admitted unless the resulting source element, callback, predicate result, logical-truth result, or no-throwing/storage capability is separately unsupported
  ∧ ∀ predicate result: is storable in cljonic bounded storage ∧ has a documented cljonic logical-truth rule ∧ a callback result is logical true exactly when it is neither `false` nor cljonic `nil`/typed absence under the admitted result domain
  ∧ ∀ match: returns the first predicate result whose logical-truth rule is true, preserving a default-valued result as a present match without converting or reinterpreting it
  ∧ ∀ no match ∨ empty source ∨ wrong logical-truth result: returns the admitted predicate-result type's typed default
  ∧ ∀ source traversal: stops immediately after the first logical-true predicate result ∧ performs no exact-count prepass ∧ preserves source values and producer state under existing traversal rules
  ∧ ∀ `Map` ∧ `Set` source: logical traversal order is semantically unordered ∧ the first match carries no semantically significant element-order claim
  ∧ ∀ `String` source: predicate observations are characters
  ∧ ∀ operation: copies and preserves source values ∧ is constexpr when predicate, source, and result implementation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source, predicate, parameter, or result type ∨ throwing predicate: fails compilation with one targeted diagnostic naming `some` and its supported predicate, source, result, and logical-truth domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure `some(pred, coll)` returns the first logical-true predicate result or `nil`; cljonic adapts this to bounded source traversal and a typed default result while retaining the predicate result for an observable match
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-058(x).
  ∀ `has_some(predicate, source)`: accepts exactly two arguments ∧ the predicate is the first argument ∧ the source is the second argument
  ∧ ∀ predicate ∨ source: uses the same admission, callback, traversal, boundedness, and result-domain rules as `some`
  ∧ ∀ source: is admitted under the repository `CljonicSource` capability/domain ∧ registering a producer does not require a `has_some` source-kind edit
  ∧ ∀ registered producer: remains admitted unless the resulting source element, callback, predicate result, logical-truth result, or no-throwing/storage capability is separately unsupported
  ∧ ∀ predicate: is invoked once per observed source element until the first logical-true result ∧ is pure ∧ non-allocating ∧ non-throwing
  ∧ ∀ result: returns true iff `some(predicate, source)` observes a logical-true predicate result ∧ otherwise returns false
  ∧ ∀ source traversal: stops immediately after the first logical-true predicate result ∧ performs no exact-count prepass ∧ does not materialize the complete source
  ∧ ∀ repeated traversal: preserves source values and producer/callback state under existing traversal rules
  ∧ ∀ `Map` ∧ `Set` source: logical traversal order is semantically unordered ∧ the existence of a logical-true match is semantically significant, but the matching element order is not
  ∧ ∀ operation: is constexpr when predicate and source implementation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source, predicate, parameter, or result type ∨ throwing predicate: fails compilation with one targeted diagnostic naming `has_some` and its supported predicate, source, result, and logical-truth domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `has_some(predicate, source)` is the presence preflight for `some(predicate, source)`, allowing callers to distinguish a logical-true match from typed-default absence without changing `some` result semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-080(x).
  ∀ `is_every(predicate, source)`: accepts exactly two arguments ∧ the predicate is the first argument ∧ the source is the second argument
  ∧ ∀ predicate: is invoked once per observed source element until the first false result ∧ is pure ∧ non-allocating ∧ non-throwing ∧ returns exactly `bool`
  ∧ ∀ source: is admitted under the repository `CljonicSource` capability/domain ∧ operation-specific predicate and callback capabilities remain separate from source registration
  ∧ ∀ registered producer: remains admitted unless the resulting source element, callback, callback parameter, or no-throwing/storage capability is separately unsupported
  ∧ ∀ result: returns false immediately after the first callback result of `false` ∧ returns true when every callback result over the complete observed source is true
  ∧ ∀ empty source ∨ zero observed source capacity: returns true without source traversal or callback invocation
  ∧ ∀ source traversal: stops immediately after the first false callback result ∧ performs no exact-count prepass ∧ does not materialize the complete source
  ∧ ∀ `Map` ∧ `Set` source: logical traversal order is semantically unordered ∧ callback result evaluation is complete for the observed source only until the first false result
  ∧ ∀ `String` source: predicate observations are characters
  ∧ ∀ operation: copies and preserves source values ∧ is constexpr when predicate and source implementation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source, predicate, parameter, or callback-result type ∨ throwing predicate: fails compilation with one targeted diagnostic naming `is_every` and its supported predicate and source domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure `every?(pred, coll)` returns true exactly when every observed source element has a logical-true predicate result; cljonic adapts this to bounded source traversal, exact `bool` callback results, and true for an empty source
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-26, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-081A(x).
  ∀ `nth(source, index)` ∧ `nth(source, index, not_found)`: accept exactly two or three arguments respectively ∧ source is the first argument ∧ index is the second argument ∧ `not_found` is the third argument
  ∧ ∀ source: is admitted exactly when it is a capability-compatible cljonic Collection (`Vector`, `Map`, `Set`, `Queue`, or `String`) or cljonic Producer ∧ registering a new cljonic source kind requires no `nth` source-consumer edit
  ∧ ∀ index: is a signed or unsigned integral value other than Boolean or character types ∧ zero identifies the first source element ∧ negative indices identify no source element
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: Clojure nth documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-081B(x).
  ∧ ∀ valid index: returns the exact observed source element at that zero-based logical position ∧ `Map` and `Set` use their semantically unordered logical traversal ∧ `Queue` preserves FIFO order ∧ `String` yields characters
  ∧ ∀ invalid index: an index below zero or at or beyond the source's bounded observed element count is out of bounds
  ∧ ∀ compile-time-known negative or out-of-bounds index: fails compilation with a targeted diagnostic naming `nth`, the source bound or negative-index reason, and the supported two- or three-argument fallback form
  ∧ ∀ runtime index: when the index is within the source's observed bounds, returns the exact element; when it is outside those bounds, follows the two-argument or three-argument fallback behavior
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: Clojure nth documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-081C(x).
  ∧ ∀ two-argument `nth(source, index)`: returns the source element type's `DefaultElement` when the index is out of bounds ∧ performs no throwing lookup failure and adds no exception or result wrapper
  ∧ ∀ three-argument `nth(source, index, not_found)`: returns `not_found` when the index is out of bounds ∧ when the index is valid, returns the source element
  ∧ ∀ fallback: `not_found` is storable and losslessly compatible with the source element result type under the repository conversion policy ∧ incompatible fallback types are rejected at compile time
  ∧ ∀ source and fallback ownership: `nth` copies or references source state only as required by the existing source traversal contract ∧ the result is a value and is non-mutating ∧ no complete source cache or ring buffer is retained
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: Clojure nth documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-081D(x).
  ∧ ∀ bounded producer traversal: observes only enough of the original bounded window to establish the result or determine that the index is out of bounds ∧ an exact count is not required for valid-index lookup
  ∧ ∀ repeated traversal: assumes pure source and callback state ∧ may repeat producer callback work consistently with existing source traversal behavior
  ∧ ∀ operation: is constexpr when source, element, fallback, and lookup implementations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source ∨ invalid index type ∨ incompatible fallback ∨ external range, container, `MapEntry`, array, or scalar source: fails compilation with one targeted diagnostic naming `nth` and the supported source, index, and fallback domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure `nth` distinguishes valid indexed lookup from out-of-bounds lookup and optionally supplies a fallback; cljonic retains the fallback shape while preserving repository safety by using `DefaultElement` for the two-argument form instead of exceptions
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: Clojure nth documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-081E(x).
  ∀ `nth(std::tuple<Ts...>, index)` ∧ `nth(std::tuple<Ts...>, index, not_found)`: accepts exactly two or three arguments respectively ∧ `std::tuple` is the source-shaped first argument ∧ index is the second argument ∧ `not_found` is the third argument
  ∧ ∀ tuple domain: admission is scoped to `std::tuple<Ts...>` only ∧ no `std::pair`, `MapEntry`, standard-library array, arbitrary tuple-like type, external range, or container is admitted by this overload
  ∧ ∀ index: uses the existing `nth` index policy ∧ signed or unsigned integral value other than Boolean or character types ∧ zero identifies tuple member zero ∧ negative indices and indices at or beyond `sizeof...(Ts)` are invalid
  ∧ ∀ tuple member type: is normalized to `std::remove_cvref_t<T>` before result and storage admission ∧ reference members are copied into the Variant result and are never returned as references ∧ `const`, volatile, and reference qualifications do not create distinct result alternatives
  ∧ ∀ repeated member type: tuple result alternatives are the first-occurrence-preserving deduplicated sequence of normalized member types ∧ repeated alternatives are never declared twice in `cljonic::Variant`
  ∧ ∀ result type: is `cljonic::Variant<U₁, …, Uₙ>` where each `Uᵢ` is a first-occurrence normalized tuple member type ∧ every `Uᵢ` satisfies `REQ-CAP-011` `NothrowVariantAlternative` storage admission
  ∧ ∀ valid index: fixed-size tuple lookup selects tuple member position `I` ∧ returns the exact copied normalized member value in the deduplicated alternative for `std::tuple_element_t<I, tuple>` ∧ no tuple type, member value, or tuple state is mutated
  ∧ ∀ alternative index: is the index of the normalized type in the deduplicated result Alternative pack ∧ it is not defined to represent the original tuple position when member types repeat; source tuple position is used only to select and construct the matching alternative
  ∧ ∀ compile-time index: known negative index, known index at or beyond tuple size, and tuple shapes unsupported by the result contract fail compilation with a targeted diagnostic naming `nth`, tuple bounds, the normalized Variant domain, and the supported two- or three-argument form
  ∧ ∀ runtime index: when the normalized runtime index is within tuple size, returns the selected member as its normalized type ∧ otherwise follows the two-argument or three-argument fallback behavior
  ∧ ∀ `std::tuple<>`: is rejected because it cannot produce a nonempty Variant result ∧ no empty tuple overload or empty-Variant result is admitted
  ∧ ∀ two-argument tuple form: for an out-of-bounds index returns `cljonic::Variant<U₁, …, Uₙ>{}` using the existing Variant default construction policy, whose first deduplicated alternative is active and contains `U₁{}`
  ∧ ∀ three-argument tuple form: for an out-of-bounds index returns a Variant holding `not_found` only when `not_found` safely converts to exactly one deduplicated result alternative under `REQ-CONV-001` ∧ the selected alternative receives the supplied value by the repository's safe-conversion policy; otherwise compilation fails with one targeted diagnostic
  ∧ ∀ fallback: is storable in the selected normalized Variant alternative ∧ exact type or a permitted value-preserving conversion may be used only when it identifies exactly one result alternative ∧ cross-domain, lossy, ambiguous, or incompatible fallback conversion is rejected
  ∧ ∀ tuple lookup: is fixed-size positional access with no source traversal, exact-count prepass, producer callback, observation window, cache, ring buffer, heap allocation, RTTI, or element mutation
  ∧ ∀ operation: is constexpr when tuple storage and every normalized member/supporting Variant operation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ no `std::variant` valueless state escapes into the cljonic result
  ∧ ∀ wrong arity ∨ unsupported tuple member ∨ unsupported tuple shape: fails compilation with a targeted diagnostic naming `nth`, `std::tuple`, its supported index policy, normalized member storage, and Variant fallback rules
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication, implementation, test, generated-header, or downstream-specification claim follows from contract approval
  rationale: runtime tuple indexing requires one heterogeneous return type, while `cljonic::Variant` cannot declare or construct repeated alternatives by type alone; deduplicating normalized tuple member types preserves existing Variant construction and gives tuple-position lookup a separate position-aware dispatch policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: nth-tuple-reqs.md, compound_by_design: true}

λ REQ-FN-081F(x).
  ∀ `nth(std::pair<T1,T2>, index)` ∧ `nth(std::pair<T1,T2>, index, not_found)`: accepts exactly two or three arguments respectively ∧ `std::pair<T1,T2>` is the source-shaped first argument ∧ index is the second argument ∧ `not_found` is the third argument
  ∧ ∀ pair domain: admission is scoped to `std::pair<T1,T2>` only ∧ no `std::tuple`, `MapEntry`, standard-library array, arbitrary tuple-like type, external range, or container is admitted by this overload
  ∧ ∀ index: uses the existing `nth` index policy ∧ signed or unsigned integral value other than Boolean or character types ∧ zero identifies the pair's first member and one identifies the pair's second member ∧ negative indices and indices at or beyond two are invalid
  ∧ ∀ pair member type: is normalized to `std::remove_cvref_t<T>` before result and storage admission ∧ reference members are copied into the Variant result and are never returned as references ∧ `const`, volatile, and reference qualifications do not create distinct result alternatives
  ∧ ∀ repeated pair member type: the pair result alternatives are the first-occurrence-preserving deduplicated sequence of the two normalized member types ∧ when `T1` and `T2` normalize to the same type, the result declares only one alternative and `nth` identifies the same normalized type for either valid pair position
  ∧ ∀ result type: is `cljonic::Variant<U₁>` when the pair member types repeat ∧ otherwise is `cljonic::Variant<U₁,U₂>` in first-occurrence member order ∧ every `Uᵢ` satisfies `REQ-CAP-011` `NothrowVariantAlternative` storage admission
  ∧ ∀ valid index: fixed-size pair lookup selects tuple-position zero or one ∧ returns the exact copied normalized member value in the deduplicated alternative for that pair member ∧ no pair type, member value, or pair state is mutated
  ∧ ∀ alternative index: is the index of the normalized type in the deduplicated result Alternative pack ∧ it is not defined to represent the original pair position when pair member types repeat; source pair position is used only to select and construct the matching alternative
  ∧ ∀ compile-time index: known negative index, known index at or beyond two, and pair shapes unsupported by the result contract fail compilation with a targeted diagnostic naming `nth`, pair bounds, the normalized Variant domain, and the supported two- or three-argument form
  ∧ ∀ runtime index: when the normalized runtime index is zero or one, returns the selected pair member as its normalized type ∧ otherwise follows the two-argument or three-argument fallback behavior
  ∧ ∀ two-argument pair form: for an out-of-bounds index returns `cljonic::Variant<U₁, …, Uₙ>{}` using the existing Variant default construction policy, whose first deduplicated alternative is active and contains `U₁{}`
  ∧ ∀ three-argument pair form: for an out-of-bounds index returns a Variant holding `not_found` only when `not_found` safely converts to exactly one deduplicated result alternative under `REQ-CONV-001` ∧ the selected alternative receives the supplied value by the repository's safe-conversion policy; otherwise compilation fails with one targeted diagnostic
  ∧ ∀ fallback: is storable in the selected normalized Variant alternative ∧ exact type or a permitted value-preserving conversion may be used only when it identifies exactly one result alternative ∧ cross-domain, lossy, ambiguous, or incompatible fallback conversion is rejected
  ∧ ∀ pair lookup: is fixed-size positional access with no source traversal, exact-count prepass, producer callback, observation window, cache, ring buffer, heap allocation, RTTI, or element mutation
  ∧ ∀ operation: is constexpr when pair storage and every normalized member/supporting Variant operation support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ no `std::variant` valueless state escapes into the cljonic result
  ∧ ∀ fixed-position API: `first(pair)` and `second(pair)` remain governed by `REQ-FN-074` and are distinct from runtime-indexed `nth(pair,index)` ∧ neither fixed-position projection is broadened or redefined by this requirement
  ∧ ∀ source-based nth: the existing `REQ-FN-081A` through `REQ-FN-081D` source domain remains unchanged ∧ `std::pair` is not admitted as a cljonic source or added to any other sequence/source API
  ∧ ∀ wrong arity ∨ unsupported pair member ∨ unsupported pair shape: fails compilation with a targeted diagnostic naming `nth`, `std::pair`, its supported index policy, normalized member storage, and Variant fallback rules
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication, implementation, test, generated-header, or downstream-specification claim follows from contract approval
  rationale: runtime pair indexing requires one heterogeneous fixed-size result type, while `cljonic::Variant` cannot declare repeated alternatives by type alone; deduplicating normalized pair member types preserves existing Variant construction and gives pair-position lookup a separate position-aware dispatch policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: nth-tuple-reqs.md, compound_by_design: true}

λ REQ-FN-082(x).
  ∀ `try_nth(source, index)`: accepts exactly one source and one index ∧ the source and index are admitted exactly when `nth(source, index)` admits that source and index under `REQ-FN-081A`, `REQ-FN-081E`, and `REQ-FN-081F`
  ∧ ∀ admitted source or tuple/pair: result is `TryResult<T>` for the exact candidate result type of the corresponding `nth` operation ∧ source-based lookup returns the observed source element type T ∧ tuple lookup returns `TryResult<cljonic::Variant<U₁, …, Uₙ>>` ∧ pair lookup returns `TryResult<cljonic::Variant<U₁, …, Uₙ>>`
  ∧ ∀ valid index: returns the exact observed nth candidate with presence true ∧ tuple/pair lookup selects the source member position and constructs the normalized deduplicated Variant alternative under `REQ-FN-081E` or `REQ-FN-081F`
  ∧ ∀ invalid index: returns `T{}` with presence false for source-based lookup ∧ returns a default-constructed corresponding `Variant<U₁, …, Uₙ>{}` with presence false for tuple/pair lookup
  ∧ ∀ candidate: a present value equal to `T{}` remains present ∧ absence is represented only by the explicit presence flag and never inferred from candidate equality
  ∧ ∀ convenience correspondence: `try_nth(source, index)` preserves the candidate, traversal, bounded observation, ownership, and non-mutation behavior of `nth(source, index)` ∧ it does not add or change the three-argument `nth(source, index, not_found)` fallback form
  ∧ ∀ extraction: absent and present results follow `REQ-ERR-011` `deref` and `present` semantics ∧ `deref(try_nth(...))` returns the corresponding absent candidate `T{}` or tuple/pair Variant default ∧ no implicit conversion from `TryResult<T>` to T is introduced
  ∧ ∀ preflight: no `has_nth` or other synthetic preflight is required ∧ presence is determined directly by the same authoritative lookup logic and is not based on stale or repeated preflight calculation
  ∧ ∀ storage and fallback: candidate T and tuple/pair Variant alternatives satisfy existing collection, owning-value, no-throw, and normalized member-storage requirements ∧ no fallback argument is accepted by `try_nth` itself
  ∧ ∀ operation: is constexpr and noexcept when its admitted source, index, candidate, lookup, and storage implementation permit ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ unsupported source ∨ invalid index type ∨ external range, container, `MapEntry`, array, or scalar source ∨ unsupported tuple/pair shape: fails compilation with one targeted diagnostic naming `try_nth`, the supported source/index tuple/pair domains, and correspondence to `nth`
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval, verification, publication, generated-header propagation, and downstream behavioral-specification approval remain explicit and separate ∧ no implementation or publication claim follows from contract approval
  rationale: `try_nth` preserves meaningful indexed absence across cljonic sources and existing runtime tuple/pair nth lookup by carrying the candidate and explicit presence together, without replacing nth fallback or inventing a separate preflight
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: try-free-function-api-surface.md and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-083(x).
  ∀ `try_peek(collection)`: accept exactly one admitted `Vector<T, N>` or `Queue<T, N>` collection ∧ preserve the exact `peek(collection)` candidate and result value type
  ∧ ∀ nonempty `Vector<T, N>`: return `TryResult<T>` containing the last logical element with presence true
  ∧ ∀ nonempty `Queue<T, N>`: return `TryResult<T>` containing the front logical element with presence true
  ∧ ∀ empty or zero-capacity admitted collection: return `TryResult<T>{T{}, false}` ∧ no value equal to `T{}` establishes presence
  ∧ ∀ extraction: present and absent results follow `REQ-ERR-011` `deref` and `present` semantics ∧ no implicit conversion from `TryResult<T>` to T is introduced
  ∧ ∀ operation: constexpr ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ preserve input ∧ no RTTI
  ∧ ∀ scalar, producer, Map, Set, MapEntry, String, external range/container, array, wrong-arity, or unsupported collection call: fail compilation with one targeted diagnostic naming `try_peek`, `Vector`, `Queue`, and the one-argument domain
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval, verification, publication, generated-header propagation, and downstream behavioral-specification approval remain explicit and separate
  rationale: `try_peek` complements the existing sentinel-based `peek` contract by carrying the accessible element and explicit presence together, while preserving the collection-specific stack/queue end and empty-boundary policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: origin_artifact, origin_artifact: try-free-function-api-surface.md and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-084(x).
  ∀ `try_*` free-function API: has exactly one corresponding public presence API named `has_*` or `is_*`
  ∧ ∀ correspondence: the presence API accepts the same admitted operation domain and returns exact Boolean presence
  ∧ ∀ existing predicates: uses `contains`, `has_first`, `has_ffirst`, `has_fnext`, `has_some`, or another already-authoritative presence API instead of inventing divergent lookup logic
  ∧ ∀ source operation: repeated source observations are not introduced for presence where the operation can determine presence from one authoritative observation
  ∧ ∀ try operation: may share internal presence logic, but is not required to call the presence API and must preserve the candidate and explicit presence semantics
  ∧ ∀ wrong domain, key, index, arity, or unsupported shape: fails compilation with a targeted diagnostic naming the presence API and its supported domain
  ∧ ∀ operation: constexpr ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no RTTI
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-27, rationale_source: coworker_analysis, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-059(x).
  ∀ higher-order free function whose parameter accepts a callback: a callable cljonic `Vector`, `Map`, `Set`, or `String` collection MAY satisfy that callback parameter
  ∧ ∀ callable collection: uses its existing `CallableLookup` invocation result and requires no collection-specific callback implementation in the consuming API
  ∧ ∀ `Vector` callable: accepts a normalized integer index and an optional value fallback under the existing vector lookup contract
  ∧ ∀ `Map` callable: accepts a map key and an optional value fallback under the existing map lookup contract
  ∧ ∀ `Set` callable: accepts a value and an optional fallback under the existing set lookup contract
  ∧ ∀ `String` callable: accepts a normalized integer index and an optional character fallback under the existing String lookup contract
  ∧ ∀ callback invocation: must satisfy the consuming API's exact parameter-conversion, copy, invocation, result, purity, non-throwing, and non-allocation rules
  ∧ ∀ callback parameter type: when statically inspectable, must accept the concrete callback argument through the existing safe implicit-conversion policy
  ∧ ∀ callback result: must satisfy the consuming API's exact result rule, including exact `bool` for Boolean predicates, a storable key for key-producing callbacks, and storable logical-truth or no-result semantics for search callbacks
  ∧ ∀ collection fallback: is an ordinary lookup fallback, never implicit callback state, result caching, transducer retention, or callback effect
  ∧ ∀ applicable callback: collection lookup may be used by `map`, `reduce`, `filter`, `filterv`, `take_while`, `drop_while`, `iterate`, `group_by`, `some`, `has_some`, and other higher-order APIs whose invocation contract matches the collection's lookup signature
  ∧ ∀ `repeatedly`: cannot ordinarily accept a collection callable because zero-argument callback invocation has no collection lookup argument
  ∧ ∀ callback mismatch: unsupported arity, unsafe argument conversion, throwing invocation or copy, unsuitable result, or unmatched return domain rejects compilation with the consuming API's targeted diagnostic
  ∧ ∀ operation: remains constexpr when the collection lookup and consuming API support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating with respect to the stored collection and source ∧ ¬∃ RTTI
  ∧ ∀ lifecycle: this rule governs callback admission across implemented and planned higher-order free functions ∧ it does not add collection-specific behavior to an API whose callback contract is incompatible
  rationale: callable collections already provide Clojure-compatible lookup behavior as ordinary C++ callables; reusable callback admission lets any higher-order API consume that behavior whenever its invocation and result contracts match, while preserving each API's own traversal and result semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-11, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-060(x).
  ∀ approved presence-carrying free-function family: add `try_*` as an explicit alternative to an existing convenience operation only when binding requirements define a meaningful absence or missing-value state
  ∧ ∀ `try_*`: returns `TryResult<T>` under `REQ-ERR-011` ∧ the exact candidate type, operation domain, result shape, and absent-state rule are part of the operation-specific requirement
  ∧ ∀ operation: `try_*` must not invent domains, conversion policies, parameter lifetimes, fallback semantics, or failure semantics differing from its existing convenience and approved preflight surfaces
  ∧ ∀ lookup, traversal, conversion, parsing, calculation, or construction operation: source-based admission applies only when source-based admission belongs to that operation's existing contract
  ∧ ∀ accepted result: preserve presence and the owning or copy semantics of the existing operation ∧ a present candidate equal to `T{}` remains present
  ∧ ∀ absent result: return explicit presence false ∧ one-argument `deref` and two-argument fallback extraction follow `REQ-ERR-011`
  ∧ ∀ preflight: an exact existing preflight may share implementation logic with `try_*`, but the presence result must be derived coherently and must not call a preflight and then guess or repeat the candidate calculation
  ∧ ∀ `try_*` composition: inspect presence explicitly, stop or omit absent values only under the concrete approved contract, preserve present values, and introduce no implicit unwrapping or materialization
  ∧ ∀ excluded operation: boolean predicates, collection-shaping operations whose empty result is complete, always-valid operations, feasibility-only operations, operations with no meaningful missing state, and operations requiring richer failure remain outside `try_*` unless separately approved
  ∧ ∀ wrong arity ∨ unsupported domain ∨ incompatible fallback: fails compilation with one targeted diagnostic naming the operation and its supported domains
  ∧ ∀ operation: is constexpr and noexcept when its admitted candidate, source, lookup, storage, and existing operation permit ∧ non-allocating ∧ non-mutating ∧ non-throwing ∧ ¬∃ RTTI
  ∧ ∀ lifecycle: this rule governs binding behavior for approved concrete presence-carrying operations ∧ it grants no implementation approval, implementation-ready status, or publication claim
  rationale: `try_*` provides an explicit presence-carrying alternative for operations with meaningful absence while preserving the repository's existing operation domains and result-status model
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-11, rationale_source: origin_artifact, origin_artifact: try-free-function-api-surface.md, compound_by_design: true}

λ REQ-FN-061(x).
  ∀ `try_find(map, key)`: accepts exactly one `Map<K, V, N>` followed by one key admitted by the Map's existing lookup contract
  ∧ ∀ result: returns `TryResult<MapEntry<K, V>>` ∧ a present key contains an owning value-semantic `MapEntry<K, V>` holding the matching key and associated value
  ∧ ∀ absent key: returns an absent result carrying the default `MapEntry<K, V>` candidate ∧ presence remains false even if the candidate fields equal their default values
  ∧ ∀ present entry: remains present even when the entry or either field equals its declared default value
  ∧ ∀ preflight: `contains(map, key)` remains the authoritative standalone lookup-presence predicate ∧ `try_find` and `contains` share the same key admission, stable equality, and presence result
  ∧ ∀ convenience correspondence: `find(map, key)` returns the candidate entry from the same lookup ∧ `deref(try_find(map, key))` and `find(map, key)` agree on the candidate value, but presence does not come from candidate equality
  ∧ ∀ fallback correspondence: `deref(try_find(map, key), fallback)` applies exactly one safe implicit conversion of `fallback` to `MapEntry<K, V>` ∧ an absent entry returns the converted fallback; a present entry returns its stored entry
  ∧ ∀ lookup: uses the existing stable Map key equality and safe key-admission rules ∧ requires no equality capability for mapped values ∧ performs no mutation, insertion, allocation, throw, or change of traversal state
  ∧ ∀ result storage: requires the default `MapEntry<K, V>`, owning entry construction, fallback conversion, and candidate storage to satisfy existing no-throwing MapEntry and element-storage requirements
  ∧ ∀ wrong arity ∨ non-Map input ∨ key outside the supported lookup domain ∨ incompatible fallback: fails compilation with one targeted diagnostic naming `try_find`, `find`, or `contains` and the supported Map/key/fallback domains
  ∧ ∀ `try_find`: preserves the input ∧ is constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `try_find(map, key)` is the presence-carrying proof surface for `find(map, key)`, preserving the existing Map lookup and `contains` preflight without inferring presence from a default-valued MapEntry
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-11, rationale_source: origin_artifact, origin_artifact: try-free-function-api-surface.md, compound_by_design: true}

λ REQ-FN-062(x).
  ∀ `try_get(collection, key)`: accepts the same Map, Set, Vector, or String lookup domain and safe key/index admission as `get`
  ∧ ∀ result: returns `TryResult<T>` for the collection's lookup result type
  ∧ ∀ present key/value: returns the matching lookup result with presence true
  ∧ ∀ absent key/index: returns `T{}` with presence false
  ∧ ∀ lookup: shares `contains` presence and performs no mutation, allocation, exception, or RTTI
  ∧ ∀ wrong domain, key, index, arity, or fallback: rejects at compile time with an operation-targeted diagnostic
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-063(x).
  ∀ `try_get_in(root, path)`: accepts the same root and Vector path domain as `get_in`
  ∧ ∀ result: returns `TryResult<T>` for the exact nested lookup result type
  ∧ ∀ complete present path: returns the nested value with presence true
  ∧ ∀ missing key, invalid index, or incomplete path: returns `T{}` with presence false
  ∧ ∀ nested lookup: stops at first absence and preserves the root and path
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-064(x).
  ∀ `try_first(source)`: accepts exactly the same collection, producer, or MapEntry domain as `first`
  ∧ ∀ observable first value: returns it with presence true
  ∧ ∀ empty collection, exhausted observation, or absent producer first: returns `T{}` with presence false
  ∧ ∀ result: corresponds to `first(source)` and a present default-valued candidate remains present
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-065(x).
  ∀ `try_last(source)`: accepts exactly the same collection, producer, or MapEntry domain as `last`
  ∧ ∀ observable last value: returns it with presence true
  ∧ ∀ empty collection, exhausted observation, or absent producer last: returns `T{}` with presence false
  ∧ ∀ result: corresponds to `last(source)` and a present default-valued candidate remains present
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-066(x).
  ∀ `try_ffirst(source)`: accepts exactly the same nested domain as `ffirst`
  ∧ ∀ both successive first observations present: returns the nested result with presence true
  ∧ ∀ either observation absent: returns `T{}` with presence false
  ∧ ∀ result: corresponds to `ffirst(source)` and shares `has_ffirst` presence
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-067(x).
  ∀ `try_fnext(source)`: accepts exactly the same collection or producer domain as `fnext`
  ∧ ∀ observable tail-first value: returns it with presence true
  ∧ ∀ empty or singleton collection, exhausted tail, or absent producer tail: returns `T{}` with presence false
  ∧ ∀ result: corresponds to `fnext(source)` and shares `has_fnext` presence
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-068(x).
  ∀ `try_some(predicate, source)`: accepts exactly the same predicate and source domain as `some`
  ∧ ∀ source: is admitted under the repository `CljonicSource` capability/domain ∧ registering a producer does not require a `try_some` source-kind edit
  ∧ ∀ first logically true predicate result: returns that result with presence true
  ∧ ∀ no logically true result or empty source: returns `T{}` with presence false
  ∧ ∀ result: corresponds to `some(predicate, source)` and shares `has_some` first-match presence
  ∧ ∀ predicate callback state and source traversal follow `some` and `has_some`
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-14, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-069(x).
  ∀ `interleave`: returns a cljonic Producer ∧ accepts zero or more cljonic Collection or Producer sources
  ∧ ∀ `interleave()`: returns an empty Producer
  ∧ ∀ unary `interleave(source)`: returns a Producer that observes and preserves the source's elements in source-observation order
  ∧ ∀ binary or variadic `interleave(source₁, …, sourceₙ)`: returns a Producer that yields successive round-robin elements from each source ∧ yields the first element of every source, then the second element of every source, and so on
  ∧ ∀ round-robin traversal: stops when the shortest source is exhausted ∧ does not continue with sources that are already exhausted
  ∧ ∀ source: admitted exactly when it is a cljonic Collection (`Vector`, `Map`, `Set`, `Queue`, or `String`) or cljonic Producer (`Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, or an admitted sequence Producer) ∧ external C++ ranges, containers, arrays, and unsupported source values: rejected at compile time
  ∧ ∀ `Map` or `Set` source: `LogicalTraversalOrder` remains semantically unordered ∧ round-robin result order carries no semantic significance for those sources
  ∧ ∀ returned Producer: owns copies of all admitted source values ∧ preserves all source values ∧ is non-mutating ∧ is non-throwing and non-allocating where the repository's Producer contract permits
  ∧ ∀ result: no callback or nested collection-result policy applies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-15, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-070(x).
  ∀ `interpose(separator, source)`: returns a finite cljonic Producer ∧ accepts exactly two arguments
  ∧ ∀ result: inserts one copy of `separator` between adjacent observed source elements
  ∧ ∀ result: preserves source observation order ∧ contains no separator before the first source element or after the last source element
  ∧ ∀ source: admitted exactly when it is a cljonic Collection (`Vector`, `Map`, `Set`, `Queue`, or `String`) or cljonic Producer (`Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, or an admitted sequence Producer) ∧ external C++ ranges, containers, arrays, and unsupported source values: rejected at compile time
  ∧ ∀ `separator`: is a storable no-throw element value ∧ participates in one common lossless result element type with source elements
  ∧ ∀ `Map` or `Set` source: `LogicalTraversalOrder` remains semantically unordered ∧ result order carries no semantic significance for that source
  ∧ ∀ returned Producer: owns copies of the source and separator values ∧ preserves input values ∧ is non-mutating
  ∧ ∀ returned Producer: uses no heap allocation or dynamic traversal state ∧ is non-throwing where the repository's Producer contract permits
  ∧ ∀ empty or single-element source: emits only the source elements already observed ∧ never inserts a separator
  ∧ ∀ result: no callback or nested collection-result policy applies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-15, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-071(x).
  ∀ `nthnext(source, n)`: accepts exactly one cljonic collection or producer source followed by exactly one count
  ∧ ∀ count and source: uses the same count normalization, source admission, observation window, and failure policy as `drop(n, source)`
  ∧ ∀ result: is exactly `drop(n, source)`; a finite owning `DropProducer` of the source element type, with the same lazy suffix elements, exact count, callback timing, callback-state behavior, and no result cache or ring buffer
  ∧ ∀ negative count ∨ count beyond the source observation window: returns the same result as `drop(n, source)`
  ∧ ∀ `nthrest(source, n)`: is an exact alias of `nthnext(source, n)` and produces exactly the same `DropProducer` result
  ∧ ∀ invalid count type ∨ unsupported source ∨ wrong arity ∨ `MapEntry` input ∨ external C++ range: rejected at compile time with a targeted diagnostic naming `nthnext` or `nthrest` and the supported source/count domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves source and callback state consistently with `drop(n, source)` ∧ `NoRttiConstraint`
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-17, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-072(x).
  ∀ `split_at(n, source)`: accepts exactly one count followed by exactly one cljonic collection or producer source
  ∧ ∀ count: uses the same count type, normalization, and failure policy as `take(n, source)` and `drop(n, source)`
  ∧ ∀ result: is one pair of two independently owned finite producer views ∧ the first view is exactly `take(n, source)` and the second view is exactly `drop(n, source)`
  ∧ ∀ pair: is a producer-only result, not a materialized collection or a nested materialized result
  ∧ ∀ source ownership: the two views own independent copies of the source value ∧ construction performs no source traversal or callback invocation
  ∧ ∀ observation window: both views use the same original source traversal window ∧ a finite source contributes its actual bounded traversal ∧ an unbounded source contributes its configured observation bound
  ∧ ∀ prefix view: yields the first normalized-count elements of the original window, or all available elements when the count exceeds the window
  ∧ ∀ suffix view: yields all remaining elements of the original window after the prefix count
  ∧ ∀ negative count: normalizes to zero, so the prefix view is empty and the suffix view retains the complete original window
  ∧ ∀ count beyond the source window: yields a complete prefix view and an empty suffix view
  ∧ ∀ short source: yields all available elements in the prefix view and no elements in the suffix view
  ∧ ∀ exact count: each view independently determines its exact cardinality through fresh bounded traversal of the original window ∧ count never returns a cached or upper-bound-only result
  ∧ ∀ traversal: each independent view traversal is fresh ∧ repeated pure callback work may be replayed ∧ callback state held by value is preserved in the source copy, while referenced or static callback state remains shared
  ∧ ∀ result: uses no result cache, cross-view cache, ring buffer, or storage proportional to the observation bound
  ∧ ∀ `Map` ∨ `Set` source: each view follows the existing semantically unordered `LogicalTraversalOrder` policy ∧ `Queue` preserves FIFO order ∧ `String` yields characters ∧ `Map` yields value-semantic `MapEntry` elements
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no additional equality or ordering capability is required
  ∧ ∀ wrong arity ∨ invalid count type ∨ unsupported source ∨ `MapEntry` input ∨ external C++ range: rejected at compile time with a targeted diagnostic naming `split_at` and the supported count/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ preserves source and callback state consistently with `take(n, source)` and `drop(n, source)` ∧ `NoRttiConstraint`
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure's `split-at` returns the prefix and suffix of a source; cljonic adapts that behavior to one pair of independently owned lazy producer views, preserving the repository's take/drop count, source, callback, bounded-observation, and no-cache policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-18, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, compound_by_design: true}

λ REQ-FN-073(x).
  ∀ `second(argument)`: accepts exactly one `MapEntry` or every capability-compatible `CljonicSource` argument admitted by `next`; registering a new cljonic collection or producer kind requires no `second` source-consumer edit
  ∧ ∀ map_entry_value: `second(map_entry_value)` returns its value
  ∧ ∀ collection or producer argument: the returned tail is admitted by `first` under the existing first-access contract
  ∧ ∀ collection argument: `next` preserves the collection kind and logical tail order ∧ `first` returns the tail's first observable element or the tail element type's `DefaultElement`
  ∧ ∀ producer argument: constructs the existing owned tail result ∧ `first` observes only what it needs under the producer's configured observation policy
  ∧ ∀ `Vector` ∧ `Queue` ∧ `String`: preserves the existing source order ∧ `Map` ∧ `Set`: follows the existing unordered `LogicalTraversalOrder` policy ∧ no choice of tail element is semantically significant
  ∧ ∀ tail absence: follows the underlying `first(next(argument))` composition's typed `DefaultElement` behavior ∧ adds no result wrapper or nested materialization
  ∧ ∀ repeated traversal: preserves stored source and callback state ∧ callback and traversal effects follow the existing `next` and `first` contracts
  ∧ ∀ `second`: is constexpr when its direct `MapEntry` access or nested `next` and `first` operations support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ ¬∃ RTTI
  ∧ ∀ wrong arity ∨ argument unsupported by `next` and not a `MapEntry` ∨ returned tail unsupported by `first`: fails compilation with one targeted diagnostic naming `second` and the supported collection, producer, and `MapEntry` domains
  ∧ ∀ lifecycle: this contract is binding and complete across requirements, vocabulary, architecture, specifications, tests, implementation, no-heap evidence, and generated-header convergence
  rationale: Clojure's `second(x)` is normally `first(next(x))`, while a `MapEntry` is already a two-part key/value value; cljonic returns the value directly for `MapEntry` so that `first` and `second` provide complementary key and value access, and preserves the existing tail composition for other admitted inputs
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-19, rationale_source: origin_artifact, origin_artifact: user-provided second and MapEntry behavior request, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-074(x).
  ∀ `first(std::pair<T1,T2>)` ∧ `second(std::pair<T1,T2>)`: compile-time projection of the exact stored first or second member
  ∧ ∀ `first(std::tuple<Ts...>)`: compile-time projection of tuple index zero when tuple size is at least one
  ∧ ∀ `second(std::tuple<Ts...>)`: compile-time projection of tuple index one when tuple size is at least two
  ∧ ∀ pair or tuple member: satisfies `NothrowProjectionMember` for construction, copy, move, destruction, and assignment as applicable
  ∧ ∀ supported call: constructs no heap storage and performs no heap allocation or deallocation
  ∧ ∀ return: exact unqualified stored member type by value; no stored reference, `const` qualification, conversion, boxing, or wrapper
  ∧ ∀ `constexpr` call: all pair/tuple construction and projection are constant-evaluation eligible
  ∧ ∀ `noexcept` call: guaranteed when the selected member copy construction is non-throwing
  ∧ ∀ mutable or `const` pair or tuple input: same exact-type value-semantic projection
  ∧ ∀ empty tuple with `first` or `second` ∧ tuple smaller than two elements with `second` ∧ unsupported member types: rejected at compile time
  ∧ ∀ rejection: targeted diagnostic names `first` or `second` and the supported pair/tuple projection domain
  ∧ ∀ existing unsupported-standard-container policy: no expansion beyond explicit pair/tuple admission
  ∧ ∀ pair/tuple presence: governed separately by `REQ-FN-075`; this projection requirement does not define presence behavior
  rationale: standard `std::pair` and `std::tuple` provide fixed-arity C++ tuple projection without repository-specific containers or runtime traversal
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-19, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-075(x).
  ∀ `has_first(std::pair<T1,T2>)` ∧ `has_second(std::pair<T1,T2>)`: return true when the pair shape and all pair members satisfy `NothrowProjectionMember`
  ∧ ∀ `has_first(std::tuple<Ts...>)`: return true only when the tuple has at least one element and all tuple members satisfy `NothrowProjectionMember`
  ∧ ∀ `has_second(std::tuple<Ts...>)`: return true only when the tuple has at least two elements and all tuple members satisfy `NothrowProjectionMember`
  ∧ ∀ pair or tuple value: presence is compile-time fixed-arity shape plus member admission, not runtime traversal or materialization
  ∧ ∀ mutable or `const` pair or tuple input: has_first and has_second return the same presence result
  ∧ ∀ empty tuple with has_first or has_second, tuple smaller than two elements with has_second, and unsupported member types: reject at compile time
  ∧ ∀ `has_first` existing collection, producer, and MapEntry domains: remain unchanged
  ∧ ∀ `has_second` collection argument: return whether collection.count() is at least two
  ∧ ∀ `has_second` MapEntry: return true
  ∧ ∀ `has_second` producer argument: derive the existing second/next-tail result and report whether its first observable result exists
  ∧ ∀ admitted call: `constexpr` where pair/tuple and underlying cljonic operations support constant evaluation, non-throwing, non-allocating, non-mutating, and no RTTI
  ∧ ∀ rejection: one targeted diagnostic names `has_first` or `has_second` and the supported pair/tuple or cljonic presence domain
  rationale: fixed-arity pair/tuple presence uses compile-time shape and the existing projection-member admission boundary, while collection and producer presence preserves established sequence semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-19, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-077(x).
  ∀ `partition_all(n, source)` ∧ `partition_all(n, step, source)`: accept exactly a positive chunk size, optional positive step, and exactly one cljonic source
  ∧ ∀ source: admitted exactly when it is a cljonic `Vector`, `Map`, `Set`, `Queue`, or `String` collection, or a supported cljonic producer
  ∧ ∀ standard-library range, container, `MapEntry`, array, scalar, or external source: rejected at compile time
  ∧ ∀ n ∧ step: signed or unsigned integer types other than Boolean or character types, whose nonnegative type range fits `std::size_t`
  ∧ ∀ runtime `n <= 0` ∨ runtime `step <= 0`: produce no chunks and perform no source traversal or callback invocation
  ∧ ∀ result: an owning finite `PartitionAllProducer` whose logical elements are bounded owning `Vector<SourceElement, ChunkCapacity>` chunks
  ∧ ∀ `SourceElement`: satisfy the existing no-throwing element-storage contract
  ∧ ∀ `ChunkCapacity`: be the normalized positive `n`, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ two-argument form: step equals normalized `n`
  ∧ ∀ result: include every nonempty final short chunk
  ∧ ∀ positive step greater than n: leave gaps by logical source position
  ∧ ∀ positive step less than n: permit overlapping chunks by logical source position
  ∧ ∀ construction: copy `n`, `step`, and `source` by value; invoke neither source traversal nor callbacks
  ∧ ∀ lazy chunk construction: materialize each chunk only when its logical element is observed; cache no complete partition matrix, result, or ring buffer
  ∧ ∀ traversal: independent repeated observations use fresh bounded source traversals, assume pure callbacks and source values, and may repeat callback work
  ∧ ∀ result count: independently traverse the bounded observation windows and report the exact number of emitted chunks, including the final short chunk
  ∧ ∀ `Map` ∨ `Set` source: logical traversal order is semantically unordered
  ∧ ∀ `Queue` source: preserve FIFO observation order
  ∧ ∀ `String` source: yield characters
  ∧ ∀ admitted call: constexpr when source, Vector, and PartitionAllProducer implementations support constant evaluation; non-throwing, non-allocating, non-mutating, and no RTTI
  ∧ ∀ rejection: wrong arity, invalid count type, or unsupported source fails compilation with one targeted diagnostic naming `partition_all` and the supported count and source domains
  ∧ ∀ lifecycle: this contract is binding and implementation, specification, test, publication, and generated-header approval and verification are complete
  rationale: Clojure partition-all defines lazy sequence chunks that include a final short chunk; cljonic adapts this contract to bounded owning source copies, lazy bounded chunk vectors, exact independent count, and existing cljonic source traversal policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-24, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md and Clojure partition-all documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-078(x).
  ∀ `partition_by(callback, source)`: accepts exactly two arguments ∧ callback is first ∧ source is second
  ∧ ∀ callback: is invoked for each logically observed source element during a traversal ∧ accepts the source element through the repository safe-conversion policy ∧ returns one common callback-key type ∧ is pure ∧ non-allocating ∧ non-throwing
  ∧ ∀ callback-key type: satisfies `StableEqualityComparable` and `NothrowStableEqualityComparable`, the no-throwing element-storage contract, and `NothrowElementConstruction`; floating-point, callable, and opaque/unevaluable callback keys are rejected
  ∧ ∀ source: is admitted exactly when it is a capability-compatible `CljonicSource` ∧ registering a producer requires no partition-by source-consumer edit
  ∧ ∀ standard-library range, container, `MapEntry`, array, scalar, unsupported source, throwing callback, unsafe callback argument, unsuitable callback result, or callback-key storage/equality failure: rejected at compile time
  ∧ ∀ result: is an owning finite `PartitionByProducer` whose logical elements are bounded owning `Vector<SourceElement, SourceObservationCapacity>` chunks
  ∧ ∀ `SourceObservationCapacity`: is the canonical source observation bound used for this result ∧ equals a collection's `Capacity` or a producer's configured observation bound, whichever is applicable, and is saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ partition rule: each chunk contains consecutive source observations while the callback key remains equal to the first callback key of that chunk ∧ a callback-key change starts a new chunk
  ∧ ∀ callback equality: uses stable callback-key equality ∧ consecutive equal keys remain in one chunk even when one chunk repeats the key across nonadjacent source positions elsewhere
  ∧ ∀ construction: copies callback and source by value ∧ invokes neither source traversal nor callback invocation
  ∧ ∀ lazy chunk construction: materializes one chunk only when its logical partition element is observed ∧ caches no complete partition matrix, key table, result, source window, or ring buffer
  ∧ ∀ chunk boundaries: are recomputed from source observations in each independent traversal ∧ no cross-traversal callback or key cache is retained
  ∧ ∀ traversal: independent repeated observations use fresh bounded source traversals ∧ assume pure callbacks and source values ∧ may repeat callback work
  ∧ ∀ callback timing: one callback invocation establishes the key for each source element during each chunk or exact-count traversal ∧ no callback invocation occurs during construction
  ∧ ∀ count: independently traverses the bounded observation window and reports the exact number of emitted chunks ∧ an empty source emits no chunks
  ∧ ∀ `Vector` ∧ `Queue` ∧ `String` source: preserve logical source order ∧ `String` yields characters
  ∧ ∀ `Map` ∧ `Set` source: logical traversal order is semantically unordered ∧ key-change partitions carry no semantically significant element-order claim
  ∧ ∀ nested supported producers: preserve callback, source-copy, and observation-window behavior ∧ no eager materialization or callback replay cache is introduced
  ∧ ∀ admitted call: constexpr when callback, source, key, chunk Vector, and PartitionByProducer support constant evaluation ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ no RTTI
  ∧ ∀ wrong arity ∨ unsupported callback/source/key/element domain ∨ throwing callback: fails compilation with one targeted diagnostic naming `partition_by` and the supported callback, source, key, and element domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation, specifications, ordinary and compile-failure tests, no-heap evidence, publication, and generated-header convergence require separate approval and verification
  rationale: Clojure `partition-by(f, coll)` starts a lazy partition each time the callback key changes from its previous observed value; cljonic adapts this contract to an owning finite lazy producer of bounded owning chunks, stable callback-key equality, and existing bounded source/callback traversal policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-26, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md and Clojure partition-by documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-079(x).
  ∀ `split_with(predicate, source)`: accepts exactly one predicate followed by exactly one cljonic collection or producer source
  ∧ ∀ predicate: follows the `take_while` and `drop_while` predicate admission contract in `REQ-FN-041`
  ∧ ∀ source: follows the common capability-compatible cljonic source domain of `take_while` and `drop_while`
  ∧ ∀ result: is one `std::pair` of two independently owned finite lazy producer views
  ∧ ∀ pair: the first view is exactly `take_while(predicate, source)` and the second view is exactly `drop_while(predicate, source)`
  ∧ ∀ construction: copies predicate and source independently for the two views ∧ invokes neither source traversal nor predicate invocation
  ∧ ∀ first predicate view: yields only the initial consecutive true prefix ∧ examines but excludes the first false element ∧ stops at source exhaustion or the bounded observation window
  ∧ ∀ second predicate view: skips only the initial consecutive true prefix ∧ invokes the predicate through the first false element ∧ retains the first false element and every remaining element of the original window
  ∧ ∀ boundary: the first false element is excluded by the prefix and retained only by the suffix, exactly according to the existing `take_while`/`drop_while` contracts
  ∧ ∀ observation window: both views use the same original bounded source traversal window ∧ finite sources use their actual traversal ∧ unbounded sources use their configured observation bound
  ∧ ∀ count: each pair member determines exact output cardinality through its own fresh bounded traversal ∧ count uses no cached or upper-bound-only result
  ∧ ∀ traversal: each view traverses independently ∧ repeated pure predicate/source work may be replayed ∧ callback state held by value is preserved in each copy
  ∧ ∀ result: uses no complete result cache, cross-view cache, materialized pair of collections, or ring buffer
  ∧ ∀ `Map` ∨ `Set` source: each view follows the existing semantically unordered `LogicalTraversalOrder` policy ∧ `Queue` preserves FIFO ∧ `String` yields characters
  ∧ ∀ source element: satisfies the nothrow element storage contract ∧ no added equality or ordering capability is required
  ∧ ∀ wrong arity ∨ unsupported predicate/source/effect domain ∨ unsafe predicate parameter/result: rejected at compile time with one targeted diagnostic naming `split_with` and the supported predicate/source domains
  ∧ ∀ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ non-mutating ∧ `NoRttiConstraint`
  ∧ ∀ lifecycle: this contract is binding ∧ implementation, specifications, ordinary and compile-failure tests, no-heap evidence, publication, and generated-header convergence require separate approval and verification
  rationale: Clojure `split-with(pred, coll)` returns the true-prefix and remaining suffix of a predicate boundary; cljonic adapts the result to one pair of independently owned lazy `TakeWhile` and `DropWhile` producer views over the same bounded source window
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-26, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md and Clojure split-with documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-076(x).
  ∀ `partition(n, source)`: accepts exactly a positive chunk size followed by exactly one cljonic source
  ∧ ∀ `partition(n, step, source)`: accepts exactly a positive chunk size, a positive step, and exactly one cljonic source
  ∧ ∀ `partition(n, step, pad, source)`: accepts exactly a positive chunk size, a positive step, exactly one cljonic pad source, and exactly one cljonic source
  ∀ source ∧ pad: admitted exactly when it is a cljonic `Vector`, `Map`, `Set`, `Queue`, or `String` collection, or a supported cljonic producer
  ∧ ∀ standard-library range, container, `MapEntry`, array, scalar, or external source: rejected at compile time
  ∧ ∀ n ∧ step: signed or unsigned integer types other than Boolean or character types, whose nonnegative type range fits `std::size_t`
  ∧ ∀ runtime `n <= 0` ∨ runtime `step <= 0`: produces no chunks, performs no source traversal or callback invocation, and performs no pad traversal
  ∧ ∀ result: an owning finite `PartitionProducer` whose logical elements are bounded owning `Vector<SourceElement, ChunkCapacity>` chunks
  ∧ ∀ `SourceElement`: satisfies the existing no-throwing element-storage contract
  ∧ ∀ `ChunkCapacity`: is the normalized positive `n`, saturated at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ two-argument form: step equals normalized `n`
  ∧ ∀ no-pad forms: emit only chunks containing exactly normalized `n` source elements and omit any final short chunk
  ∧ ∀ padded form: preserve source observations after each step, fill the current and only unfinished final chunk with pad elements in pad observation order, and repeat the pad observation as needed
  ∧ ∀ padded form with insufficient pad elements: emit the final chunk with the elements actually available from source and pad, and stop after it even when it is shorter than `n`
  ∧ ∀ padding source: contributes no elements unless a source tail leaves the final chunk short; pad values must be exactly or safely convertible to `SourceElement` under the existing safe-conversion policy
  ∧ ∀ chunk start: offsets by normalized `step` logical source positions rather than source chunks; positive step greater than `n` leaves gaps in the source traversal, while positive step less than `n` permits overlapping chunks
  ∧ ∀ construction: copies `n`, `step`, `pad` where present, and `source` by value; invokes neither source nor pad traversal nor callbacks
  ∧ ∀ lazy chunk construction: each chunk is materialized only when its logical partition element is observed; no complete partition matrix is cached
  ∧ ∀ traversal: independent repeated observations use fresh bounded source and pad traversal, assume pure callbacks and source/pad values, and may invoke callback/stateful producer work again
  ∧ ∀ result count: independently traverses the bounded observation windows and reports the exact number of emitted chunks, including the padded final chunk when applicable and excluding omitted short no-pad chunks
  ∧ ∀ `Map` ∨ `Set` source or pad: logical traversal order is semantically unordered; chunk membership and chunk order carry no semantic significance beyond that source/pad traversal order
  ∧ ∀ `Queue` source or pad: preserves FIFO observation order; `String` source or pad yields characters
  ∧ ∀ source element and pad: no heap allocation or `RTTI` in accepted `partition` construction and chunk observation
  ∧ ∀ rejected call: wrong arity, invalid count type, unsupported source or pad domain, unsafe pad conversion, or invalid pad element storage fails compilation with one targeted diagnostic naming `partition` and the supported count, source, pad, and element domains
  ∧ ∀ admitted call: constexpr when source, pad, Vector, and PartitionProducer implementations support constant evaluation; non-throwing; non-allocating; non-mutating; preserves all source and pad values
  ∧ ∀ lifecycle: this contract is binding and implementation, specification, test, publication, and generated-header approval and verification are complete
  rationale: Clojure defines partition as lazy sequences of fixed-size lists with optional step and padding; cljonic adapts this contract to bounded owning source/pad copies, lazy owning chunk vectors, exact independent count, safe fixed-width behavior, and existing cljonic source traversal policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-19, rationale_source: origin_artifact, origin_artifact: z-lazy-take-drop-plan.md and Clojure partition documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-085(x).
  ∀ `keep(transformer, source)`: accepts exactly one transformer followed by exactly one cljonic source
  ∧ ∀ source: a Collection or Producer in the closed cljonic source domain; external ranges, containers, and MapEntry sources are rejected
  ∧ ∀ transformer: copy-constructible without throwing; invoked only on a const source element; invocation is nothrow; returns exactly `TryResult<T>`
  ∧ ∀ `TryResult<T>`: its existing explicit presence state determines whether a transformed T is retained; `present(result)` and the `present` field share that presence decision
  ∧ ∀ T: satisfies cljonic nothrow element storage and copy construction; it may differ from the source element type and need not equal or be convertible to the source element type
  ∧ ∀ present result: retains T regardless of T's value, including T{}, zero, or false
  ∧ ∀ absent result: emits no output and traversal continues examining subsequent source elements
  ∧ ∀ result: an owning finite lazy `KeepProducer<T, Source>` that owns copies of transformer and source and performs no traversal or transformer invocation during construction
  ∧ ∀ observation: limited to the original source window, at most `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`, and actual source exhaustion; no present or absent scan crosses that window
  ∧ ∀ traversal: each independent traversal is fresh; for each observed source element it invokes transformer once, yields at most one present T, and emits present values in source traversal order
  ∧ ∀ count: independently traverses the bounded window and returns the exact present cardinality; it does not cache, materialize, or use T default value as a presence indicator
  ∧ ∀ is_empty: is exactly count(result) == 0; next/rest produce bounded tails through existing DropProducer composition
  ∧ ∀ repeated traversal: may reinvoke transformers and source callbacks; callbacks are expected to be pure
  ∧ ∀ Map/Set: LogicalTraversalOrder is semantically unordered
  ∧ ∀ rejected calls: wrong arity, unsupported source, invalid return type, throwing or unsafe transformer, nonnothrow T, or unsafe inspectable parameter conversion fail compilation with a targeted diagnostic naming keep
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: the human approved keep as an owning lazy producer with explicit TryResult presence, differing input/output types, and no heap allocation or default-value absence sentinel
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-28, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-086(x).
  ∀ `keep_indexed(transformer, source)`: accepts exactly one transformer followed by exactly one cljonic source
  ∧ ∀ source: admits the same Collection and Producer domains as `keep`; external ranges, containers, and MapEntry sources are rejected
  ∧ ∀ transformer: is copy-constructible without throwing; is invoked once per observed source element as `transformer(index, element)`; index is a zero-based `std::size_t`; element is the same const source element passed to `keep`; invocation is nothrow; returns exactly `TryResult<T>`
  ∧ ∀ index: starts at zero and increments by one for successive source elements within the original source window; repeated independent traversals restart at zero
  ∧ ∀ `TryResult<T>`: its existing explicit presence state determines whether a transformed T is retained; `present(result)` and the `present` field share that presence decision
  ∧ ∀ T: satisfies cljonic nothrow element storage and copy construction; it may differ from the source element type and need not equal or be convertible to the source element type
  ∧ ∀ present result: retains T regardless of T's value, including T{}, zero, or false
  ∧ ∀ absent result: emits no output and traversal continues examining subsequent source elements
  ∧ ∀ result: an owning finite lazy `KeepIndexedProducer<T, Source>` that owns copies of transformer and source and performs no traversal or transformer invocation during construction
  ∧ ∀ observation: follows `keep` and is limited to the original source window, at most `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`, and actual source exhaustion
  ∧ ∀ traversal: each independent traversal is fresh; for each observed source element it invokes transformer once, yields at most one present T, and emits present values in source traversal order
  ∧ ∀ count: independently traverses the bounded window and returns the exact present cardinality; it does not cache or materialize results
  ∧ ∀ is_empty: is exactly count(result) == 0
  ∧ ∀ repeated traversal: may reinvoke transformers and source callbacks; callbacks are expected to be pure
  ∧ ∀ Map/Set: LogicalTraversalOrder is semantically unordered
  ∧ ∀ rejected calls: wrong arity, unsupported source, invalid transformer signature or return type, throwing or unsafe transformer, nonnothrow T, or unsafe inspectable parameter conversion fail compilation with a targeted diagnostic naming `keep_indexed`
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: keep_indexed extends the approved keep presence and ownership contract to a zero-based traversal index while preserving the existing const source-element callback contract
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-28, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-087(x).
  ∀ `map_indexed(callback, source)`: accepts exactly one callback followed by exactly one cljonic source
  ∧ ∀ source: admits the same Collection and Producer domains as `map`; external ranges, containers, and MapEntry sources are rejected
  ∧ ∀ callback: is copy-constructible without throwing; is invoked once per observed source element as `callback(index, element)`; index is a zero-based `std::size_t`; element is the source element passed as a const reference
  ∧ ∀ callback signature: is nothrow-invocable on `std::size_t` and the const source element; inspectable parameter types accept the source element through a safe implicit conversion and accept the index as `std::size_t` or an identical/converted index type under the repository conversion policy
  ∧ ∀ callback result: has one storable result type satisfying cljonic nothrow element storage and copy construction; it may differ from the source element type
  ∧ ∀ index: starts at zero and increments by one for successive observed source elements within the original bounded source window; repeated independent traversals restart at zero
  ∧ ∀ result: an owning finite lazy `MapIndexedProducer<T, Source>` that owns copies of callback and source and performs no traversal or callback invocation during construction
  ∧ ∀ traversal: yields each callback result in source traversal order and ends at source exhaustion or the bounded observation limit
  ∧ ∀ count: independently traverses the bounded source window and returns the exact observed source cardinality; it does not cache or materialize callback results
  ∧ ∀ is_empty: is exactly count(result) == 0
  ∧ ∀ repeated traversal: may reinvoke callback and source callback/stateful producer work; callbacks are expected to be pure
  ∧ ∀ Map/Set: LogicalTraversalOrder is semantically unordered
  ∧ ∀ rejected calls: wrong arity, unsupported source, invalid callback signature or result, throwing or unsafe callback, unsafe callback parameter conversion, or nonnothrow result storage fail compilation with a targeted diagnostic naming `map_indexed`
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: Clojure's `map-indexed` lazily applies a callback to a zero-based index and each source item until the source is exhausted; cljonic adapts that behavior to bounded ownership, lazy producer traversal, exact count observation, and existing cljonic source admission
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-29, rationale_source: origin_artifact, origin_artifact: Clojure map-indexed documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-088(x).
  ∀ `concat(source₁, …, sourceₙ)`: accepts zero or more arguments and returns an owning finite lazy `ConcatProducer`
  ∧ ∀ zero arguments: returns an empty `ConcatProducer` with count zero and no source traversal or callback invocation
  ∧ ∀ unary `concat(source)`: preserves and observes the source elements in source observation order
  ∧ ∀ binary or variadic `concat(source₁, …, sourceₙ)`: yields every element of each source in argument order ∧ completes each source before beginning the next source
  ∧ ∀ source: admits a cljonic Collection (`Vector`, `Map`, `Set`, `Queue`, or `String`) or cljonic Producer (`Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, or an admitted sequence Producer) ∧ external C++ ranges, containers, arrays, scalars, and unsupported source values are rejected at compile time
  ∧ ∀ result element type: is one common storable no-throw element type shared by all source element types under the repository lossless arithmetic and value-preserving conversion policy
  ∧ ∀ unsafe, narrowing, domain-crossing, or otherwise nonstorable mixed element types: are rejected at compile time with targeted diagnostics naming `concat`
  ∧ ∀ returned producer: owns copies of every admitted source ∧ preserves every source value ∧ is non-mutating and non-allocating
  ∧ ∀ construction: performs no source traversal and invokes no producer callback
  ∧ ∀ traversal: observes each owned source from its existing bounded traversal window, actual exhaustion, and configured observation cap ∧ yields elements sequentially and never advances beyond the source endpoint
  ∧ ∀ count: independently traverses the bounded source observations and returns their exact total element cardinality, capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ repeated traversal: begins fresh traversal for every source and may recompute callback-backed producer work; callbacks are expected to be pure and stored value-held state remains preserved
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered ∧ concatenated result order carries no semantic significance for that source
  ∧ ∀ rejected calls: wrong source domain, unsafe mixed element types, or nonnothrow element storage fail compilation with a targeted diagnostic naming `concat` and the supported source domain
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: Clojure's `concat` lazily concatenates supplied collections in argument order; cljonic adapts it to zero or more owned bounded cljonic sources, sequential lazy traversal, exact count observation, and existing source and mixed-element admission policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-29, rationale_source: origin_artifact, origin_artifact: Clojure concat documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-089(x).
  ∀ `mapcat(callback, source₁, …, sourceₙ)`: accepts exactly one callback followed by one or more admitted cljonic sources
  ∧ ∀ source: admits the same Collection and Producer domains as `map`; external ranges, containers, arrays, scalars, and MapEntry values are rejected
  ∧ ∀ callback: is copy-constructible without throwing; is invoked with one corresponding element from each source per step; parameter conversion follows the `map` callback policy; a throwing callback or unsafe callback parameter conversion is rejected at compile time
  ∧ ∀ callback result: is an owning finite cljonic Collection or admitted sequence Producer from the repository source domain; external ranges, containers, arrays, scalars, unsupported result values, throwing result construction, or nonnothrow result storage are rejected at compile time
  ∧ ∀ callback result elements: share one storable lossless common element type under the repository mixed-element conversion policy, or reject the call at compile time with a targeted diagnostic naming `mapcat`
  ∧ ∀ result: an owning finite lazy `MapcatProducer<T, Callback, Sources>` that owns copies of callback and every source and performs no callback invocation or source traversal during construction
  ∧ ∀ traversal: advances sources in lockstep; invokes callback once per corresponding element group; terminates at the first exhausted source; yields every element of each callback result completely before beginning the next callback result
  ∧ ∀ callback result ownership: every callback result is copied or owned by the active traversal without mutating its original value or retaining shared mutable callback state
  ∧ ∀ callback result traversal: observes the callback result's existing bounded traversal window, actual exhaustion, and configured observation cap; callback results are never treated as eager materialized collections merely to implement `mapcat`
  ∧ ∀ count: independently traverses the bounded source observations and each callback result window, and returns the exact total emitted cardinality capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ is_empty: is exactly count(result) == 0
  ∧ ∀ repeated traversal: may reinvoke callback and source callbacks; callbacks are expected to be pure and callback-returned collection or producer values remain independently traversable
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered; mapped callback and emitted result order carries no semantic significance for that source
  ∧ ∀ `Map` ∨ `Set` callback result: `LogicalTraversalOrder` is semantically unordered; emitted result order carries no semantic significance
  ∧ ∀ rejected calls: wrong arity, unsupported source, invalid callback signature or callback result type, throwing or unsafe callback, unsafe callback parameter conversion, unsafe mixed result element types, or nonnothrow result storage fail compilation with a targeted diagnostic naming `mapcat`
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: Clojure's `mapcat` applies a collection-returning function over corresponding source elements and concatenates the resulting collections; cljonic adapts that behavior to bounded ownership, lazy producer traversal, exact count observation, one-level callback-result traversal, existing source admission, and lossless mixed-element storage
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-30, rationale_source: origin_artifact, origin_artifact: Clojure mapcat documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-090(x).
  ∀ `mapv(callback, source₁, …, sourceₙ)`: accepts exactly one callback followed by one or more admitted cljonic sources
  ∧ ∀ source: admits the same Collection and Producer domains as `map`; external ranges, containers, arrays, scalars, and MapEntry sources are rejected
  ∧ ∀ callback: is copy-constructible without throwing; is invoked once per corresponding source-element group as `callback(element₁, …, elementₙ)`; parameter conversion follows the `map` callback policy; a throwing callback or unsafe callback parameter conversion is rejected at compile time
  ∧ ∀ callback result: has one storable result type satisfying cljonic nothrow element storage and copy construction; it may differ from the source element types
  ∧ ∀ result: eagerly returns a bounded owning `Vector` containing the callback results in source step order
  ∧ ∀ result capacity: is the minimum of the admitted sources' effective observation counts, where each Collection contributes its element count and each finite or unbounded Producer contributes its bounded observable count, with the result capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ traversal: advances sources in lockstep; invokes the callback once per corresponding element group; terminates at the first exhausted source; ignores remaining elements in all sources after termination
  ∧ ∀ no matching steps: `callback` is not invoked and the result is an empty owning `Vector` with count zero
  ∧ ∀ `Map` ∨ `Set` source: `LogicalTraversalOrder` is semantically unordered; emitted Vector order carries no semantic significance for that source
  ∧ ∀ result relationship: `mapv` does not return or expose `MapProducer`; `map(callback, sources...)` and `mapv(callback, sources...)` intentionally have lazy Producer and eager Vector result types
  ∧ ∀ rejected calls: wrong arity, unsupported source, invalid callback signature or result, throwing or unsafe callback, unsafe callback parameter conversion, or nonnothrow result storage fail compilation with a targeted diagnostic naming `mapv`
  ∧ ∀ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: Clojure's `mapv` eagerly applies a callback over corresponding elements of one or more collections and returns a Vector, stopping at the shortest source; cljonic adapts that behavior to bounded ownership, existing cljonic source admission, exact step termination, safe callback conversion, and no-throwing nothrow element storage
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-30, rationale_source: origin_artifact, origin_artifact: Clojure mapv documentation, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-091(x).
  ∀ `nfirst(argument)`: accepts exactly one argument admitted by the `first` free-function API
  ∧ ∀ result: is exactly `next(first(argument))` ∧ no separate behavioral result rule or materialized intermediate representation supersedes that composition
  ∧ ∀ argument admitted by `first`: `nfirst` is defined only when the value returned by `first(argument)` is admitted by `next`
  ∧ ∀ first_result: uses the existing `first` admission, typed absence, and observation rules without an exact-count prepass or additional outer observation
  ∧ ∀ tail_result: uses the existing `next` admission and lazy tail behavior for collections and producers admitted by `next`
  ∧ ∀ collection tail: preserves the nested collection kind and logical tail order ∧ `Vector`, `Queue`, and `String` preserve source order ∧ `Map` and `Set` follow the existing semantically unordered `LogicalTraversalOrder` policy
  ∧ ∀ producer tail: owns the nested producer's tail state under the existing `next` contract ∧ independently observable traversal preserves source and callback state consistently with `next`
  ∧ ∀ absent result: follows the underlying `next(first(argument))` composition's typed absence behavior ∧ adds no result wrapper or nested materialization
  ∧ ∀ repeated traversal: preserves the outer argument and nested source value-held state ∧ callback-backed effects follow the existing `first` and `next` contracts
  ∧ ∀ operation: is constexpr when both underlying operations support constant evaluation ∧ nonthrowing ∧ nonallocating ∧ nonmutating ∧ NoRttiConstraint
  ∧ ∀ wrong arity, argument not admitted by `first`, or first result not admitted by `next`: fails compilation with one targeted diagnostic naming `nfirst` and its supported nested domains
  ∧ ∀ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: Clojure's `nfirst(x)` is equivalent to `next(first(x))`; cljonic preserves that composition through the repository's existing bounded first-access and lazy tail contracts
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: origin_artifact, origin_artifact: Clojure nfirst documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-092(x).
  ∀ `has_nfirst(argument)`: reports whether `nfirst(argument)` has an observable result
  ∧ ∀ argument admitted by `first`: presence is the presence of `next(first(argument))` under the existing outer-first and inner-tail contracts
  ∧ ∀ outer empty collection, singleton MapEntry key that yields an empty tail, or exhausted producer tail: returns false
  ∧ ∀ present result: returns true without exact counting or nested materialization
  ∧ ∀ MapEntry: checks the key as the inner value and follows `next` plus `has_next` presence
  ∧ ∀ operation: constexpr when supported ∧ nonthrowing ∧ nonallocating ∧ nonmutating ∧ NoRttiConstraint
  ∧ ∀ wrong arity, unsupported outer domain, scalar inner collection or producer element, scalar MapEntry key, or pair/tuple first element not admitted by `next`: fails compilation with one targeted diagnostic naming `has_nfirst` and the supported nested collection, producer, MapEntry, pair, and tuple domains
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-FN-093(x).
  ∀ `try_nfirst(argument)`: returns `TryResult<T>` for the result of `nfirst(argument)`
  ∧ ∀ present result: stores the nested tail value and explicit presence true
  ∧ ∀ absent result: stores `T{}` and explicit presence false
  ∧ ∀ result: corresponds exactly to `nfirst(argument)` and shares `has_nfirst(argument)` presence
  ∧ ∀ argument domain, typed absence, boundedness, no-heap, constexpr, and diagnostic policy: exactly follows `nfirst` and `has_nfirst`
  ∧ ∀ wrong arity, unsupported outer domain, scalar inner collection or producer element, scalar MapEntry key, or pair/tuple first element not admitted by `next`: fails compilation with one targeted diagnostic naming `try_nfirst` and the supported nested collection, producer, MapEntry, pair, and tuple domains
  ∧ ∀ result: provides no implicit unwrap and requires existing `present` and `deref` presence operations
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: explicit_user_request, compound_by_design: true}

λ REQ-SEQ-022(x).
  ∀ context: the first-pass collection-shaping and traversal family includes bounded operations corresponding to `take`, `drop`, `take_while`, `drop_while`, `take_last`, `drop_last`, `take_nth`, `nth`, `nthnext`, `nthrest`, `butlast`, `last`, `map_indexed`, `concat`, `rseq`, `second`, `ffirst`, `fnext`, `has_fnext`, `nfirst`, `nnext`, `some`, `has_some`, `is_every`, `not_any`, `not_every`, `distinct`, `dedupe`, `frequencies`, `reductions`, `split_at`, `split_with`, `mapcat`, `interleave`, `interpose`, `partition`, `partition_all`, `partition_by`, `group_by`, `flatten`, `tree_seq`, `keep`, `keep_indexed`, `remove`, `replace`, `mapv`, `filter`, `filterv`, `subvec`, `find`, `reduce`, `reduce_kv`, `sort`, and `sort_by`
  ∧ ∀ listed_operation: an individually named downstream behavioral specification exists before it is treated as implementation-ready
  ∧ ∀ specification: defines the operation's public arity and argument roles, callback contract where applicable, termination rule, equality and ordering capabilities, nested-result representation, producer behavior, result capacity derivation, typed-absence behavior, failure/preflight behavior, and complete-versus-bounded-result classification
  ∧ ∀ operation_level_contract: ¬∃ inference only from this inventory
  ∧ policies:
    1. ∀ operation: preserves input values ∧ ¬∃ introduction of side effects or hidden mutable state independently of pure callbacks
    2. ∀ operation ∈ {`distinct`, `dedupe`, `frequencies`, `sort`, `sort_by`} and similar: requires the applicable `StableEqualityComparable` or `TotallyOrdered` capability for their elements/keys
    3. ∀ operation whose approved contract returns a materialized collection: produces bounded owning results when a useful finite capacity can be derived ∧ ∀ operation whose approved contract returns an explicit producer: retains that producer result and is exempt from the owning-result rule, including the finite `TakeWhile` and `DropWhile` adapters under `REQ-FN-039` and `REQ-FN-040` ∧ ∀ operation whose results are unbounded: returns an explicit producer
    4. ∀ traversal over `Map` ∧ `Set`: treats `LogicalTraversalOrder` as semantically unordered
    5. ∀ (transducer-only arities ∧ hidden lazy-sequence machinery): unsupported
    6. ∀ `dedupe`: the producer-only policy in `REQ-FN-047` supersedes the generic materialization preference ∧ ¬∃ a bounded owning collection return contract
    7. ∀ `distinct`: the producer-only policy in `REQ-FN-048` supersedes the generic materialization preference ∧ ¬∃ a bounded owning collection return contract
    8. ∀ `distinct(Map)` ∨ `distinct(Set)` ∨ `distinct(MapEntry)`: rejected at compile time by their operation-specific exclusion ∧ `Map` and `Set` are distinct by construction, and `MapEntry` is not an admitted sequence source ∧ the invalid call diagnostic names `distinct` and identifies the supported source domain
    9. ∀ `flatten`: the finite owning Producer contract in `REQ-FN-052` supersedes the generic materialization preference ∧ ¬∃ a bounded owning collection return contract ∧ Map, Set, MapEntry, external ranges and containers, arrays, unsupported nested types, and wrong arity are rejected at compile time
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-01, rationale_source: origin_artifact, compound_by_design: true}

## Traceability and Related Requirements

- **Downstream Artifact**: Free-function templates for sequence shaping, slicing, filtering, mapping, grouping, and ordering.
- **Governed REQs**: `REQ-FN-032` (binding), `REQ-FN-033` (binding, active), `REQ-FN-034` (binding), `REQ-FN-035` (binding), `REQ-FN-036` (binding eager Vector variant), `REQ-FN-037` (binding), `REQ-FN-038` (binding), `REQ-FN-039` (binding, active), `REQ-FN-040` (binding, active), `REQ-FN-041` (binding integration contract), `REQ-FN-042` (binding; implementation approval separate), `REQ-FN-043` (binding; implementation approval separate), `REQ-FN-044` (binding; implementation complete and verified), `REQ-FN-045` (binding; implementation approved), `REQ-FN-046` (binding; implementation approval separate), `REQ-FN-047` (binding; implementation approval separate), `REQ-FN-048` (binding; implementation approval separate), `REQ-FN-049` (binding; implementation approval separate), `REQ-FN-050` (binding; implementation approval separate), `REQ-FN-051` (binding; implementation approval separate), `REQ-FN-052` (binding; implementation approval separate), `REQ-FN-053` (binding; implementation approval separate), `REQ-FN-054` (binding; implementation approval separate), `REQ-FN-055` (binding; implementation approval separate), `REQ-FN-056` (binding; implementation approval separate), `REQ-FN-057` (binding; implementation approval separate), `REQ-FN-058` (binding; implementation approval separate), `REQ-FN-059` (binding), `REQ-FN-060` (binding; implementation approval separate), `REQ-FN-061` (binding; implementation approval separate), `REQ-FN-062` (binding), `REQ-FN-063` (binding), `REQ-FN-064` (binding), `REQ-FN-065` (binding), `REQ-FN-066` (binding), `REQ-FN-067` (binding), `REQ-FN-068` (binding), `REQ-FN-069` (binding; implementation approval separate), `REQ-FN-070` (binding; implementation approval separate), `REQ-FN-071` (binding; implementation complete and verified), `REQ-FN-072` (binding; implementation complete and verified), `REQ-FN-073` (binding; implementation complete and verified), `REQ-FN-074` (binding; implementation complete and verified), `REQ-FN-075` (binding; implementation complete and verified), `REQ-FN-076` (binding; implementation complete and verified), `REQ-FN-077` (binding; implementation complete and verified), `REQ-FN-078` (binding; contract complete; implementation and test approval separate), `REQ-FN-079` (binding; contract complete; implementation and test approval separate), `REQ-FN-080` (binding; contract complete; implementation and test approval separate), `REQ-FN-081A` (binding; contract complete; implementation and test approval separate), `REQ-FN-081B` (binding; contract complete; implementation and test approval separate), `REQ-FN-081C` (binding; contract complete; implementation and test approval separate), `REQ-FN-081D` (binding; contract complete; implementation and test approval separate), `REQ-FN-081E` (binding; tuple contract complete; implementation and test approval separate), `REQ-FN-081F` (binding; pair contract complete; implementation and test approval separate), `REQ-FN-082` (binding; contract complete; implementation and test approval separate), `REQ-FN-083` (binding; contract complete; implementation and test approval separate), `REQ-FN-084` (binding; implementation correspondence contract), `REQ-FN-085` (binding; implementation approved), `REQ-FN-086` (binding; contract complete; implementation and test approval separate), `REQ-FN-087` (binding; contract complete; implementation, specification, test, and publication approval separate), `REQ-FN-088` (binding; contract complete; implementation, specification, test, and publication approval separate), `REQ-FN-089` (binding; contract complete; implementation, specification, test, and publication approval separate), `REQ-FN-090` (binding; contract complete; implementation, specification, test, and publication approval separate), `REQ-FN-091` (binding; contract complete; implementation, specification, test, and publication approval separate), `REQ-FN-092` (binding; implementation, specification, test, and publication approval separate), `REQ-FN-093` (binding; implementation, specification, test, and publication approval separate), `REQ-SEQ-022`.