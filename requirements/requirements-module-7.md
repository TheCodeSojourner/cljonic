# cljonic Requirements - Module 7: Specialized Value Domains & State

## Purpose and Scope

This module specifies specialized domain conveniences built on top of lower modules: set algebra, relational operations (`index`, `project`, `rename`, `join`), text/regex functions, runtime debug formatting (`fits_print`, `print_to`), keyword enum name mapping, state primitives (`Atom<T>`), struct/interop boundaries, and the mandatory test suite verification requirements (`REQ-TEST-001`–`005`).

## Set Algebra and Relational Operations

λ REQ-FN-023(x).
  ∀ context: the first-class `Set` algebra layer in `cljonic::lib_set` includes binary `set_union`, `set_intersection`, and `set_difference` operations over compatible `Set<T, N>` and `Set<T, M>` inputs, returning owning `Set<T, max(N, M)>` values, plus `is_subset` and `is_superset` predicates returning `bool`
  ∧ ∀ derived result capacity: a compile-time value ∧ remains within `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` ∧ ∀ statically invalid derived capacity: fails at compile time
  ∧ ∀ set_algebra: requires the `StableEquality` capability applicable to set membership ∧ preserves the semantic unorderedness of set traversal ∧ leaves all input sets unchanged
  ∧ ∀ context: `fits_set_algebra(left, right)` is the non-throwing, non-allocating complete-result preflight for the result-producing set algebra operations
  ∧ ∀ (`set_intersection` ∧ `set_difference`): produce complete results within the derived capacity
  ∧ ∀ `set_union` with more distinct values than the derived capacity: returns a deterministic bounded prefix containing the first `max(N, M)` distinct values encountered by its defined operand traversal ∧ `fits_set_algebra` returns `false` ∧ the returned set remains semantically unordered ∧ ¬∃ storage of completeness state in it
  ∧ ∀ defined operand traversal for this purpose: left operand traversal followed by right operand traversal, with duplicate values skipped on first encounter ∧ the deterministic prefix rule does not create a semantic ordering guarantee for sets
  {source: stakeholder_decided, decided_by: original_spec_author, compound_by_design: true}

λ REQ-FN-024(x).
  ∀ relational map/set operation ∈ {`index`, `project`, `rename`, `join`}: provided in `cljonic::lib_set` ∧ conforms to the approved relation model in `REQ-FN-030`
  ∧ ∀ correspondence to Clojure namespace symbols: ¬∃ weakening of the bounded, owning, no-allocation, static-capability, duplicate, traversal, capacity, preflight, or failure requirements of that model
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-028(x).
  ∀ context: the `cljonic::lib_set` convenience family includes `select`, `map_invert`, and `rename_keys`
  ∧ ∀ `select(predicate, set)`: returns an owning `Set` with the same element type and capacity as its input, containing exactly the input values for which the pure, non-allocating predicate returns true
  ∧ ∀ `map_invert(map)` on an input `Map<K, V, N>`: returns an owning `Map<V, K, N>` ∧ requires stable equality for `V` ∧ associates each source value with its source key
  ∧ ∀ `rename_keys(map, key_map)`: returns an owning map with the source map's capacity ∧ replaces each source key found in the bounded `key_map` with its mapped key ∧ preserves source keys not found in `key_map` through the documented key conversion capability
  ∧ ∀ three_operations: preserve their inputs ∧ require no dynamic allocation or exceptions
  ∧ ∀ `rename_keys`: remains distinct from the relational operation `rename`
  {source: stakeholder_decided, decided_by: original_spec_author, compound_by_design: true}

λ REQ-FN-030(x).
  ∀ approved relational operation: provided in `cljonic::lib_set` ∧ uses cljonic data structures directly — a relation is represented as an owning bounded `Set<Row, N>` value ∧ a row is represented as an owning bounded `Map<Key, Value, M>` value ∧ ¬∃ requirement of a C++ struct row representation
  ∧ ∀ (`index` ∧ `project` ∧ `rename` ∧ `join`): free functions ∧ their row, relation, map, set, sequence, value, selector, and combiner requirements expressed through named C++ concepts or equivalent compile-time constraints
  ∧ ∀ `index`: uses the source relation's bounded row capacity as the compile-time upper bound for its result map capacity ∧ the runtime number of distinct key values MAY be smaller ∧ ¬∃ determination of the result type by it ∧ each grouped result set uses the source relation's row capacity ∧ ∀ statically invalid derived capacity: fails at compile time
  ∧ ∀ `join`: uses the caller-supplied destination capacity for the output relation ∧ every intermediate bounded result has a capacity derived from the corresponding source or destination bound ∧ complete-result preflight accounts for all such bounds
  ∧ per-operation semantics:
    - ∀ `project(relation, fields)`: returns an owning `Set` of rows containing only the requested keys present in each input row
    - ∀ `rename(relation, field_map)`: returns an owning `Set` of rows with keys replaced according to the bounded field map
    - ∀ `index(relation, key)`: returns an owning `Map` from each present key value to an owning `Set` of matching source rows
    - ∀ `join(left, right, left_key, right_key, destination)`: compares values obtained from static key selectors ∧ merges matching map rows into the caller-supplied owning bounded relation destination ∧ `fits_join` is the non-throwing, non-allocating preflight for complete join materialization
  {source: stakeholder_decided, decided_by: original_spec_author, compound_by_design: true}

## Text, Regex, and Parsing Domain

λ REQ-FN-002J(x).
  ∀ runtime `Parsing`: provides `can_parse_int` and `parse_int` for the supported fixed-width integer target, `can_parse_float` and `parse_float` for the supported floating-point target, and `can_parse_bool` and `parse_bool` for documented boolean spellings
  ∧ ∀ these parsing functions: provided in `cljonic::lib_string` ∧ ¬∃ provision in `cljonic::core`
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-05}

λ REQ-FN-015(x).
  ∀ single-match regex function corresponding to (`re_find` ∨ `re_matches`): returns an owning `String` ∧ returns the empty `String` when no match exists
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-016(x).
  ∀ single-match regex function: provides corresponding non-throwing, non-allocating preflight predicates `has_re_find` and `has_re_matches` that determine whether a match exists
  ∧ ∀ these preflight predicates: provided in `cljonic::core` ∧ ¬∃ provision in `cljonic::lib_string`
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-05}

λ REQ-FN-017(x).
  ∀ compile_time regex construction: uses the root `cljonic::Regex<N>` type with braced literal syntax such as `cljonic::Regex{"^[A-Z]+$"}`
  ∧ ∀ `N`: the bounded pattern-storage capacity ∧ the pattern fits within `N` bytes excluding its terminator ∧ the pattern is parsed and validated during constant evaluation
  ∧ ∃ permitted_path: an omitted `N` inferred from the literal's content length
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-018(x).
  ∀ runtime regex construction: provided through `cljonic::core::re_pattern` using `String<N>` input ∧ returns a documented tagged checked construction result with a success state containing a `Regex<N>` whose pattern capacity equals the input `String<N>` content capacity and a failure state for an invalid pattern
  ∧ ∀ result: uses fixed `BoundedStorage` ∧ requires no dynamic allocation or exceptions
  ∧ ∀ invalid runtime pattern: produces the failure state rather than a `Regex<N>` claiming to contain a valid pattern
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-019(x).
  ∀ Clojure core regex function ∈ {`re_find`, `re_seq`, `re_matches`, `re_pattern`, `re_matcher`, `re_groups`}: provided in `cljonic::core` with hyphens translated to underscores
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-020(x).
  ∀ regex capture result: owning bounded value ∧ ∀ multi-group match: exposes its full match and captures through a bounded `Vector` of owning `String` values
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-022(x).
  ∀ context: the first-class `String` convenience layer in `cljonic::lib_string` includes ASCII-preserving or ASCII-transforming operations corresponding to `is_blank`, `capitalize`, `ends_with`, `escape`, `includes`, `index_of`, `last_index_of`, `lower_case`, `re_quote_replacement`, `reverse`, `starts_with`, `trim`, `trim_newline`, `triml`, `trimr`, and `upper_case`
  ∧ ∀ operation corresponding to (`join` ∨ `replace` ∨ `replace_first` ∨ `split` ∨ `split_lines`): also supported as a `String` convenience operation when its destination `String` or `Collection` capacities are explicit and its complete-result preflight behavior is documented
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-031(x).
  ∀ supported ∨ subsequently approved `clojure.string` operation: provided in `cljonic::lib_string` ∧ the bounded text model governs it
  ∧ ∀ text_value: owning `String<N>` containing only bytes in the range `0x01` through `0x7F`
  ∧ ∀ text_operation: ASCII-deterministic ∧ ¬∃ (allocation ∨ throw) ∧ ¬∃ dependence on (locale ∨ Unicode normalization ∨ external string lifetime ∨ hidden caches ∨ runtime reflection)
  {source: stakeholder_decided, decided_by: original_spec_author, compound_by_design: true}

## Bounded Debug Formatting & `KeywordEnumNameMapping`

λ REQ-PLAT-033(x).
  ∀ context: cljonic provides bounded human-readable debug formatting for supported built-in values through an explicit fixed-capacity destination without (dynamic allocation ∨ iostreams ∨ exceptions ∨ RTTI)
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-034(x).
  ∀ formatting of supported built-in collections: ∧ preferred — uses readable Clojure-like delimiters where practical ∧ treated as debug output rather than stable serialization
  rationale: debug formatting is not a stable serialization contract, so readability trumps exactness
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-PLAT-035(x).
  ∀ application-defined enum key: formatted using its underlying numeric values by default
  ∧ ∃ permitted_path: an explicitly supplied `KeywordEnumNameMap` provides bounded human-readable debug names for selected enum values
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-038(x).
  ∀ `KeywordEnumNameEntry`: represents one application-defined enum value and one bounded ASCII display name for debug formatting
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-039(x).
  ∀ `KeywordEnumNameMap<Enum, EntryCount, NameCapacity>`: associates one scoped application enum type with a bounded collection of `KeywordEnumNameEntry` values and one bounded ASCII display name for the enum type
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-040(x).
  ∀ context: `make_keyword_enum_name_map` provides a convenience construction path for `KeywordEnumNameMap`
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-041(x).
  ∀ supplied `KeywordEnumNameMap` containing a display name for an enum value: debug formatting emits that name with a leading `:`
  ∧ ∀ case where no entry exists: formatting emits `EnumTypeName(value)` or the underlying numeric value
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-042(x).
  ∀ `KeywordEnumNameContext`: capable of bundling zero or more `KeywordEnumNameMap` values without (dynamic storage ∨ type erasure)
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-002K(x).
  ∀ `fits_print(destination, value, keyword_enum_name_maps...)`: reports whether the complete debug representation fits ∧ ∀ `print_to(destination, value, keyword_enum_name_maps...)`: returns the destination collection type directly
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-002O(x).
  ∃ permitted_path: `KeywordEnumNameContext` bundles zero or more `KeywordEnumNameMap` values for reuse with `fits_print` and `print_to`
  {source: stakeholder_decided, decided_by: original_spec_author}

## State Reference (`Atom<T>`) & Additional Core Conveniences

λ REQ-VAL-022(x).
  ∀ bounded single-threaded `Atom<T>`: supported as an explicit mutable reference to one cljonic value
  ∧ ∀ atom: uses automatic or static storage ∧ ¬∃ (provision of thread-safety ∨ concurrent mutation) ∧ preserves the stored value's ordinary value semantics
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-002I(x).
  ∀ `deref`: reads the current value of an `Atom<T>` ∧ ∀ `reset`: replaces it with a value assignable to `T` ∧ ∀ `swap`: synchronously invokes its update function with the current `T` value and replaces the atom with a result assignable to `T`
  ∧ ∀ `swap`: evaluated exactly once per call without (retry ∨ compare-and-set semantics)
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-002I1(x).
  ∀ `atom(value)`: returns an owning `Atom<T>` initialized with exactly one `T`-compatible value ∧ the stored value uses the same bounded, non-throwing storage semantics as `T`
  ∧ ∀ zero or multiple factory arguments ∨ throwing-copy or otherwise inadmissible storage: rejected at compile time
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-30}

λ REQ-FN-021(x).
  ∀ function corresponding to a Clojure nil-returning operation: uses typed cljonic absence semantics — single element or value results return their documented default value ∧ collection results return an empty bounded collection ∧ boolean predicates return `false` ∧ single-match regex functions return an empty owning `String`
  ∧ ∀ `some`: returns the first truthy predicate result or typed default ∧ ∀ `has_some`: the corresponding presence predicate
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-029(x).
  ∀ context: the additional core convenience family includes `get_in`, `assoc_in`, `update`, `update_in`, `merge`, `merge_with`, `select_keys`, `keys`, `vals`, `zipmap`, `update_keys`, `update_vals`, `vector`, `vec`, `hash_map`, `hash_set`, `swap_vals`, `reset_vals`, `str`, `pr_str`, `prn_str`, and `replicate`
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-029J(x).
  ∀ `keys(map)`: accepts exactly one `Map<K, V, Capacity>` and returns an owning finite lazy `KeysProducer<K, V, Capacity>` over copied Map keys
  ∧ result traversal: yields each key exactly once in the Map's logical traversal order ∧ has the same key order as `seq(map)`'s MapEntry key projection ∧ independent traversals observe equivalent key sequences
  ∧ Map: remains unchanged ∧ keys: are independently copied ∧ result: requires no dynamic allocation ∧ is constexpr and noexcept when Map traversal and key construction permit
  ∧ empty Map: yields no keys ∧ a zero-capacity Map: yields no keys
  ∧ wrong arity, non-Map input, Map key storage outside the existing collection element contract, or unsupported source/result type: rejected at compile time with one targeted `keys` diagnostic naming the supported Map domain
  ∧ callback, mutation, hidden-state, exception, RTTI, and external-range behavior: none ∧ no separate free-function or member ordering contract is introduced for Map traversal
  ∧ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `keys(map)` projects Clojure-compatible Map key sequence semantics onto cljonic's bounded Map traversal while preserving Map's unordered-semantic and immutable-value model
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-29, rationale_source: origin_artifact, origin_artifact: Clojure keys documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-029K(x).
  ∀ `vals(map)`: accepts exactly one `Map<K, V, Capacity>` and returns an owning finite lazy `ValsProducer<K, V, Capacity>` over copied Map values
  ∧ result traversal: yields each value exactly once in the Map's logical traversal order ∧ has the same value order as `seq(map)`'s MapEntry value projection ∧ independent traversals observe equivalent value sequences
  ∧ Map: remains unchanged ∧ values: are independently copied ∧ result: requires no dynamic allocation ∧ is constexpr and noexcept when Map traversal and value construction permit
  ∧ empty Map: yields no values ∧ a zero-capacity Map: yields no values
  ∧ wrong arity, non-Map input, Map value storage outside the existing collection element contract, or unsupported source/result type: rejected at compile time with one targeted `vals` diagnostic naming the supported Map domain
  ∧ callback, mutation, hidden-state, exception, RTTI, and external-range behavior: none ∧ no separate free-function or member ordering contract is introduced for Map traversal
  ∧ lifecycle: this contract is binding ∧ implementation approval and verification remain explicit and separate ∧ no publication or implementation claim follows from contract approval
  rationale: `vals(map)` projects Clojure-compatible Map value sequence semantics onto cljonic's bounded Map traversal while preserving Map's unordered-semantic and immutable-value model
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-29, rationale_source: origin_artifact, origin_artifact: Clojure vals documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-029M(x).
  ∀ `merge_with(callback, map₁, …, mapₙ)`: accepts one callback and zero or more admitted cljonic `Map` values
  ∧ callback: is copy-constructible without throwing ∧ is invoked only for a key present in both the accumulated result and a later Map as `callback(value_in_result, value_in_latter)` ∧ callback parameter conversion follows the repository safe implicit-conversion policy ∧ throwing callback execution or unsafe callback parameter conversion is rejected at compile time
  ∧ callback result: is storable without throwing and is safely convertible to the result Map value type ∧ callback invocation and result construction introduce no heap allocation, exception, RTTI, or hidden mutable state
  ∧ zero Map arguments: return an empty owning `Map` when explicit key and value template domains determine the result type ∧ no callback invocation occurs
  ∧ unary or variadic Map arguments: return an owning `Map` that starts from a copy of the first Map ∧ copy each key and value before merging later Maps
  ∧ key from only one accumulated or latter Map: is copied without callback invocation ∧ duplicate key: replaces the accumulated key's value with one callback result ∧ processing proceeds from left to right for later Map arguments
  ∧ result key/value domains: are losslessly common Map domains satisfying existing key and value storage, copy, and conversion policies ∧ unsafe, narrowing, domain-crossing, or unsupported Map types are rejected at compile time with a targeted diagnostic naming `merge_with`
  ∧ result capacity: is bounded by the exact accumulated distinct-key cardinality capped at `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ source Maps: remain unchanged ∧ repeated invocation: uses independent Map copies and invokes callback only for duplicates observed in the same left-to-right merge
  ∧ Map traversal: uses `LogicalTraversalOrder`; result insertion and callback observation order are semantically unordered
  ∧ rejected calls: wrong callback or Map domain, no explicit result type for a callback-only call, unsafe callback or callback result, mixed-key or mixed-value conversion outside the repository policy, or nonnothrow result storage fail compilation with a targeted diagnostic naming `merge_with`
  ∧ operation: constexpr, nonthrowing, nonallocating, nonmutating, and NoRttiConstraint
  rationale: Clojure's `merge-with` combines left-to-right Map values for duplicate keys by invoking a callback on the accumulated and latter values; cljonic adapts that behavior to bounded owning Map values, safe callback conversion, lossless storage, immutable inputs, and explicit result type domains
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: origin_artifact, origin_artifact: Clojure merge-with documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-029A(x).
  ∀ user-facing Vector creation guidance: prefers the lowercase `vector` factory at runtime and compile time ∧ the public `Vector<T, Capacity>` type and its existing constructors remain supported, including direct construction from external non-cljonic C++ ranges and views
  ∧ ∀ `vector<T>()`: returns an empty owning `Vector<T, 0>` ∧ `T` satisfies the `NothrowCollectionElement` storage contract
  ∧ ∀ `vector(first, rest...)` without an explicit element type: returns an owning `Vector<T, argument_count>` where `T` is the unqualified type of `first` ∧ `argument_count` is at least one
  ∧ ∀ `vector<T>(first, rest...)` with an explicit element type: returns an owning `Vector<T, argument_count>` ∧ `argument_count` is at least one
  ∧ ∀ `vector<T, Capacity>(args...)`: returns an owning `Vector<T, Capacity>` ∧ `0 ≤ argument_count ≤ Capacity` ∧ `Capacity` does not exceed `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`
  ∧ ∀ explicit-capacity `vector<T, Capacity>()`: returns an empty owning `Vector<T, Capacity>`, including when `Capacity` is zero
  ∧ ∀ `Capacity < argument_count` or `Capacity > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`: rejected at compile time
  ∧ ∀ argument: satisfies `NothrowElementConstruction<T, argument>` under `REQ-CONV-001`
  ∧ ∀ argument_count: does not exceed `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` ∧ a larger count is rejected at compile time
  ∧ ∀ `vector`: `constexpr` ∧ `noexcept` ∧ non-allocating ∧ preserves lvalue arguments ∧ permits moving from rvalue arguments during element construction
  ∧ ∀ untyped zero-argument `vector()`: rejected because the element type cannot be deduced
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-22, compound_by_design: true}

λ REQ-FN-029B(x).
  ∀ `assoc_in(collection, path, value)` ∧ `can_assoc_in(collection, path, value)`: support a copy-on-associate update through exact `Map` and `Vector` shapes, with one path element addressing the root and additional elements addressing nested values
  ∧ `collection`: accepted only as a root `Map` or `Vector` ∧ each intermediate value: accepted only when it is an associative `Map` or `Vector`
  ∧ `path`: exactly one `Vector<PathElement, PathCapacity>` value ∧ PathElement: exact and safe for each level's Map-key or Vector-index domain
  ∧ `value`: must safely construct in the final associative collection's stored association value type
  ∧ empty_path: rejected at compile time for both `assoc_in` and `can_assoc_in`
  ∧ compile-time invalid root, path container, path element, intermediate type, or final value: rejected with a targeted diagnostic naming `assoc_in` or `can_assoc_in`
  ∧ runtime invalid Map key, Vector index, or capacity: returns the original root unchanged for `assoc_in` ∧ returns `false` for `can_assoc_in`
  ∧ runtime negative Vector index, index beyond the append position, or append at full capacity: unchanged for `assoc_in` ∧ false for `can_assoc_in`
  ∧ existing Vector index: replaces the nested value or final element ∧ logical-count index: appends only when capacity remains
  ∧ missing Map key: creates the declared intermediate `Map` or `Vector` value for a nested update ∧ missing key at a final association uses ordinary `assoc` insertion policy
  ∧ an intermediate Map or Vector: updated by the remaining path through the same copy-on-associate and capacity rules
  ∧ cumulative preflight: `can_assoc_in` evaluates every path level and final association against the state produced by earlier successful levels ∧ returns true only when every level succeeds
  ∧ source: preserved unchanged ∧ result: a distinct bounded root value of the root collection type ∧ no mutation, heap allocation, exceptions, RTTI, or hidden state
  ∧ path: consumed as a bounded `Vector` and does not mutate or materialize the source collection
  ∧ operation: constexpr ∧ non-throwing ∧ non-allocating ∧ result capacity remains the root collection and declared nested collection capacities
  rationale: assoc_in mirrors Clojure's nested associative update while preserving cljonic's exact, bounded Map/Vector value model and assoc/can_assoc policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-25, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-FN-029I(x).
  ∀ `get_in(root, path)` ∧ `get_in(root, path, not_found)`: performs nested lookup through one bounded `Vector` path whose elements address successive levels of an exact root or nested associative shape
  ∧ root ∧ each intermediate shape: admitted only as `Map`, `Vector`, `Set`, or `String` ∧ `Map` uses exact key lookup, `Set` uses exact element lookup, `Vector` and `String` use non-Boolean, non-character integer indexes
  ∧ path: one non-materializing, unchanged `Vector<PathElement, PathCapacity>` ∧ every `PathElement`: exact or safely convertible to the corresponding level's Map-key, Set-element, Vector-index, or String-index domain
  ∧ empty path: returns the unchanged root value
  ∧ missing Map key, missing Set value, invalid Vector or String index, or any missing or invalid intermediate level: returns `not_found` when supplied ∧ otherwise returns the default lookup result for the statically determined final level
  ∧ supplied `not_found`: must safely convert to the statically determined final lookup-result type under `REQ-CONV-001`
  ∧ root type, nested value types, and path position: determine a statically known result type ∧ unsupported shape, path, key, index, fallback, `Queue`, producer, `MapEntry`, scalar, or external range: rejected at compile time with a targeted `get_in` diagnostic
  ∧ operation: constexpr ∧ noexcept ∧ non-allocating ∧ non-mutating ∧ source-preserving ∧ independent of heap state, RTTI, exceptions, and hidden mutable state
  ∧ `Set` lookup preserves its unordered value semantics ∧ Map and Set lookup do not mutate or insert values ∧ `String` index lookup preserves its valid-character and not-found policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, compound_by_design: true}

## Merge

λ REQ-FN-029L(x).
  ∀ `merge(&maps)` ∧ `merge<K, V, Capacity>(&maps)`: the free function returns an owning `Map<K, V, ResultCapacity>` containing the maps conjoined in left-to-right argument order
  ∧ `&maps`: accepts zero or more `Map<Key, Value, MapCapacity>` arguments ∧ each map: remains unchanged
  ∧ untyped form: the first map determines `K` and `V` ∧ every later map key and value: must be exactly compatible or safely convertible to `K` and `V` under `REQ-CONV-001`
  ∧ `merge<K, V, Capacity>()`: provides a typed empty form ∧ returns an empty `Map<K, V, Capacity>`
  ∧ untyped multi-map form: `ResultCapacity` equals the sum of the input map capacities ∧ `ResultCapacity` is statically bounded by `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`
  ∧ explicit form: `Capacity` equals `ResultCapacity` ∧ Capacity: is at least the sum of the input map capacities and remains within `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`
  ∧ duplicate key: replaces the earlier mapping when processing a later map ∧ the later left-to-right mapping wins
  ∧ no duplicate key or later replacement: each distinct key requires one result slot ∧ duplicate-key replacements require no additional slot
  ∧ each map: traverses through its existing logical Map order ∧ Map and Set source semantics remain semantically unordered ∧ merge: introduces no public result ordering guarantee
  ∧ sum overflow, explicit capacity below the sum, unsupported key or value, wrong arity, or untyped zero-map call: rejected at compile time with one targeted `merge` diagnostic
  ∧ operation: constexpr ∧ noexcept ∧ non-allocating ∧ non-mutating ∧ source-preserving ∧ independent of heap state, RTTI, exceptions, and hidden mutable state
  rationale: Clojure merge folds maps left to right so the last mapping for a key wins; cljonic preserves that rule while deriving enough bounded Map storage or requiring an explicit capacity, without allocating or changing the inputs
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: origin_artifact, origin_artifact: Clojure merge documentation and explicit user approval, rationale_approved_by: human, compound_by_design: true}

## String Factory

λ REQ-FN-029H(x).
  ∀ user-facing String creation guidance: prefers the lowercase `string` factory at runtime and compile time ∧ the public `String<Capacity>` type and its existing constructors remain supported, including direct construction from external non-cljonic C++ ranges and views
  ∧ ∀ `string("Hi")` without explicit capacity: returns `String<2>`, deducing capacity from the string literal's content length, excluding the automatic null terminator
  ∧ ∀ `string<Capacity>("Hi")` with an explicit capacity: returns `String<Capacity>` ∧ content longer than the capacity is rejected at compile time
  ∧ ∀ explicit-capacity `string<Capacity>()`: returns an empty `String<Capacity>`, including when `Capacity` is zero
  ∧ ∀ untyped zero-argument `string()`: rejected at compile time because no capacity can be deduced and String has no element-type parameter to supply
  ∧ ∀ `string<Capacity>(string_view_or_char_range)`: explicit-capacity text import from `std::string_view` and non-cljonic char range/view sources, following the String source-construction contracts — a dynamic-extent source copies the bounded prefix that fits the capacity, a static-extent source larger than the capacity is rejected at compile time, and invalid bytes keep the existing runtime replacement and constant-evaluation rejection behavior
  ∧ ¬∃ variadic individual-character form: String preserves its own text-import construction semantics rather than mirroring the element-wise factory overloads of other collections
  ∧ ∀ `string`: `constexpr` ∧ `noexcept` ∧ non-allocating ∧ byte-validity follows the existing String contracts (`REQ-DIAG-010`, character validity)
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-23, compound_by_design: true}

## Map Factory

λ REQ-FN-029D(x).
  ∀ user-facing Map creation guidance: prefers the lowercase `hash_map` factory at runtime and compile time ∧ the public `Map<K, V, Capacity>` type and its existing constructors remain supported, including entry construction and direct construction from external non-cljonic C++ ranges and views
  ∧ ∀ `hash_map(k1, v1, rest...)` without explicit types: arguments are alternating key/value pairs ∧ returns an owning `Map<K, V, pair_count>` where `K` and `V` are the unqualified types of the first key and first value
  ∧ ∀ `hash_map<K, V>(k1, v1, rest...)` with explicit key and value types: returns an owning `Map<K, V, pair_count>` ∧ `pair_count` is at least one
  ∧ ∀ `hash_map<K, V, Capacity>(pairs...)`: returns an owning `Map<K, V, Capacity>` ∧ `0 ≤ pair_count ≤ Capacity` ∧ `Capacity` does not exceed `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` ∧ an empty call returns an empty Map, including when `Capacity` is zero
  ∧ ∀ odd argument count, `hash_map()`, `hash_map<K, V>()`, `Capacity < pair_count`, or `pair_count` or `Capacity` above `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`: rejected at compile time
  ∧ ∀ `K` and `V`: satisfy the Map key and value element requirements ∧ ∀ key and value argument: satisfies `NothrowElementConstruction` for its declared type under `REQ-CONV-001`
  ∧ ∀ pairs: associated in argument order ∧ a later duplicate key replaces the earlier value
  ∧ ∀ `hash_map`: `constexpr` ∧ `noexcept` ∧ non-allocating
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-22, compound_by_design: true}

## MapEntry Factory

λ REQ-FN-029E(x).
  ∀ user-facing MapEntry creation guidance: prefers the lowercase `map_entry` factory at runtime and compile time ∧ the public `MapEntry<Key, Value>` type and its existing constructors remain supported
  ∧ ∀ `map_entry(key, value)` without explicit types: returns `MapEntry<K, V>` where `K` and `V` are the unqualified types of the key and value arguments
  ∧ ∀ `map_entry<K, V>(key, value)` with explicit key and value types: returns `MapEntry<K, V>`
  ∧ ∀ arity other than exactly two arguments: rejected at compile time
  ∧ ∀ `K` and `V`: satisfy the MapEntry key and value element requirements ∧ ∀ key and value argument: satisfies `NothrowElementConstruction` for its declared type under `REQ-CONV-001`
  ∧ ∀ rejected call: one targeted `static_assert` names `map_entry` and the violated rule (REQ-DIAG-002)
  ∧ ∀ `map_entry`: constructs a fixed key/value pair ∧ ¬∃ spare-capacity option ∧ ¬∃ capacity parameter
  ∧ ∀ `map_entry`: `constexpr` ∧ `noexcept` ∧ non-allocating ∧ value-semantic ∧ behaves identically to the equivalent `MapEntry` constructor
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-22, compound_by_design: true}

## Set Factory

λ REQ-FN-029F(x).
  ∀ user-facing Set creation guidance: prefers the lowercase `hash_set` factory at runtime and compile time ∧ the public `Set<T, Capacity>` type and its existing constructors remain supported, including direct construction from external non-cljonic C++ ranges and views
  ∧ ∀ `hash_set(e1, rest...)` without an explicit element type: returns an owning `Set<T, argument_count>` where `T` is the unqualified type of the first argument ∧ `argument_count` is at least one
  ∧ ∀ `hash_set<T>(e1, rest...)` with an explicit element type: returns an owning `Set<T, argument_count>` ∧ `argument_count` is at least one
  ∧ ∀ `hash_set<T, Capacity>(args...)`: returns an owning `Set<T, Capacity>` ∧ `0 ≤ argument_count ≤ Capacity` ∧ `Capacity` does not exceed `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` ∧ an empty call returns an empty Set, including when `Capacity` is zero
  ∧ ∀ untyped zero-argument `hash_set()`: rejected because the element type cannot be deduced
  ∧ ∀ `Capacity < argument_count`, `Capacity > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`, or `argument_count > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`: rejected at compile time
  ∧ ∀ `T`: satisfies the Set element requirements (`NothrowStableEqualityComparable`, ¬∃ `std::variant` element) ∧ ∀ argument: satisfies `NothrowElementConstruction` for the declared element type under `REQ-CONV-001`
  ∧ ∀ duplicate elements: deduplicate at runtime following Set construction semantics ∧ deduced capacity equals `argument_count` even when deduplication reduces the logical size, mirroring the `hash_map` pair-count rule
  ∧ ∀ constant-evaluated duplicate construction: rejected by the Set compile-time duplicate rule that the factory inherits by forwarding to Set construction
  ∧ ∀ `hash_set`: `constexpr` ∧ `noexcept` ∧ non-allocating
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-23, compound_by_design: true}

## Queue Factory

λ REQ-FN-029G(x).
  ∀ user-facing Queue creation guidance: prefers the lowercase `queue` factory at runtime and compile time ∧ the public `Queue<T, Capacity>` type and its existing constructors remain supported, including direct construction from external non-cljonic C++ ranges and views
  ∧ ∀ `queue(e1, rest...)` without an explicit element type: returns an owning `Queue<T, argument_count>` where `T` is the unqualified type of the first argument ∧ `argument_count` is at least one
  ∧ ∀ `queue<T>(e1, rest...)` with an explicit element type: returns an owning `Queue<T, argument_count>` ∧ `argument_count` is at least one
  ∧ ∀ `queue<T, Capacity>(args...)`: returns an owning `Queue<T, Capacity>` ∧ `0 ≤ argument_count ≤ Capacity` ∧ `Capacity` does not exceed `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT` ∧ an empty call returns an empty Queue, including when `Capacity` is zero
  ∧ ∀ typed empty `queue<T>()`: returns an empty `Queue<T, 0>`, following the `vector` typed empty construction principle
  ∧ ∀ untyped zero-argument `queue()`: rejected because the element type cannot be deduced
  ∧ ∀ `Capacity < argument_count`, `Capacity > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`, or `argument_count > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT`: rejected at compile time
  ∧ ∀ `T`: satisfies the Queue element requirements (`NothrowCollectionElement`) ∧ ∀ argument: satisfies `NothrowElementConstruction` for the declared element type under `REQ-CONV-001`
  ∧ ∀ arguments: associated in argument order so the first argument becomes the queue front, preserving FIFO construction semantics folded over `conj`
  ∧ ∀ sole `Collection` or `Producer` argument: accepted as one element under `EnclosureConstruction` rather than materialized
  ∧ ∀ `queue`: `constexpr` ∧ `noexcept` ∧ non-allocating
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-23, compound_by_design: true}

## User Struct & Scoped Keyword Enum Invariants

λ REQ-PLAT-024(x).
  ∀ supported collection contract: supports simple user-defined C++ structs with (public data members ∧ ¬∃ user-defined methods ∧ ¬∃ private data ∧ non-allocating value operations)
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-025(x).
  ∀ destructuring of supported tuple-like values ∧ simple `AggregateLikeStruct` values: uses ordinary C++ structured bindings or positional decomposition
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-026(x).
  ∀ map access: uses `get`, `contains`, and pre-access predicates rather than a special map-destructuring syntax
  rationale: struct-style destructuring syntax has no cljonic analog that preserves bounds-checked, default-returning map access semantics
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-PLAT-027(x).
  ∀ context: cljonic ¬∃ provision of runtime `Symbol` values or symbol-based namespace resolution
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-028(x).
  ∀ application-defined scoped enumeration type declared with `enum class` whose fixed underlying representation provides stable equality: supported as a cljonic map key and set element
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-029(x).
  ∧ preferred: application guidance recommends a globally scoped `enum class Keywords` when an application has one shared vocabulary of configuration or data keys
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-030(x).
  ∀ context: cljonic ¬∃ provision of runtime or attached metadata for collection or scalar values
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-031(x).
  ∀ context: cljonic ¬∃ provision of (a Clojure reader ∨ EDN parser ∨ reader conditionals ∨ macro system ∨ syntax-quoting system ∨ evaluator ∨ runtime namespace-resolution system)
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-PLAT-032(x).
  ∀ context: cljonic ¬∃ provision of (runtime type inspection ∨ reflection ∨ runtime class or hierarchy queries ∨ runtime dynamic dispatch)
  {source: stakeholder_decided, decided_by: original_spec_author}

## Verification Requirements

λ REQ-TEST-001(x).
  ∀ behavioral `REQ-*` clause: mapped to at least one executable unit test or compile-only test ∧ the mapping identifies the requirement designator
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-TEST-002(x).
  ∀ test that exercises a collection update operation: verifies persistent value semantics by demonstrating that the update returns an independently valid result and leaves its input collection unchanged
  ∧ ∀ collection update operation: at least one such test exists
  ∧ `CompileTimeFailure` tests, scalar-value tests, and other non-collection tests are outside this obligation
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-07}

λ REQ-TEST-003(x).
  ∀ test suite: installs allocation and deallocation traps sufficient to verify that no dynamic allocation or deallocation occurs in supported public paths, including failure paths
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-TEST-004(x).
  ∀ test suite: verifies totality and preflight agreement, including typed absence, checked conversions, capacity failures, and deterministic bounded-prefix results across supported collections and operations
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-TEST-005(x).
  ∀ test suite: compiles and executes applicable coverage in configurations with exceptions and RTTI disabled ∧ verifies the no-exception and no-RTTI constraints
  {source: stakeholder_decided, decided_by: original_spec_author}

## Traceability and Related Requirements

- **Downstream Artifact**: Relational algebra functions (`index`, `project`, `rename`, `join`), string/regex functions, `fits_print`/`print_to`, `Atom<T>`, nested `get_in` lookup, and the test suite (`REQ-TEST-*`).
- **Governed REQs**: `REQ-FN-023`, `REQ-FN-024`, `REQ-FN-028`, `REQ-FN-030`, `REQ-FN-002J`, `REQ-FN-015`, `REQ-FN-016`, `REQ-FN-017`, `REQ-FN-018`, `REQ-FN-019`, `REQ-FN-020`, `REQ-FN-022`, `REQ-FN-031`, `REQ-PLAT-033`, `REQ-PLAT-034`, `REQ-PLAT-035`, `REQ-PLAT-038`, `REQ-PLAT-039`, `REQ-PLAT-040`, `REQ-PLAT-041`, `REQ-PLAT-042`, `REQ-FN-002K`, `REQ-FN-002O`, `REQ-VAL-022`, `REQ-FN-002I`, `REQ-FN-002I1`, `REQ-FN-021`, `REQ-FN-029`, `REQ-FN-029A`, `REQ-FN-029B`, `REQ-FN-029I`, `REQ-FN-029J`, `REQ-FN-029K`, `REQ-FN-029L`, `REQ-FN-029M`, `REQ-FN-029H`, `REQ-FN-029D`, `REQ-FN-029E`, `REQ-FN-029F`, `REQ-FN-029G`, `REQ-PLAT-024`, `REQ-PLAT-025`, `REQ-PLAT-026`, `REQ-PLAT-027`, `REQ-PLAT-028`, `REQ-PLAT-029`, `REQ-PLAT-030`, `REQ-PLAT-031`, `REQ-PLAT-032`, `REQ-TEST-001`, `REQ-TEST-002`, `REQ-TEST-003`, `REQ-TEST-004`, `REQ-TEST-005`.