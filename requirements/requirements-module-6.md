# cljonic Requirements - Module 6: Numeric & Higher-Order Functions

## Purpose and Scope

This module specifies the checked fixed-width `NumericPolicy`, scalar comparison/selection, bitwise math, conversion/`Parsing` restrictions, raw floating-point policies, closure storage, and higher-order functions (`partial`, `juxt`, `fnil`, `apply`, etc.). Module 6 ensures numeric and functional computations remain deterministic, non-allocating, and compile-time checked.

## Fixed-Width NumericPolicy

λ REQ-NUM-000(x).
  ∀ raw floating-point calculation ∧ comparison: treated as potentially non-deterministic across values, compiler settings, evaluation modes, and platforms because of rounding, representation, NaN, infinity, signed zero, and other IEEE-754 effects
  ∧ ∀ raw floating-point behavior: ¬∃ use for a stable semantic contract unless an explicit `NumericPolicy` defines and tests that behavior
  rationale: rounding, representation, NaN, infinity, and signed-zero effects make raw floating-point behavior non-deterministic across platforms
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-001(x).
  ∃ permitted_path: raw floating-point types stored as scalar values, vector elements, or map values when the selected operation does not require `StableEquality` or ordering, because those storage operations do not claim a stable floating-point result or identity contract
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-NUM-002(x).
  ∀ raw floating-point type: ¬∃ acceptance as map key ∨ set element because rounding, representation, NaN, infinity, and signed-zero behavior can make equality unsuitable as a stable identity across supported environments
  rationale: floating-point equality is unsuitable as a stable identity across supported environments
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-003(x).
  ∀ `RangeElement<T>`: `T` is a signed integral type
  ∧ ∀ `range`: requires `RangeElement`
  ∧ ∀ raw floating-point bound ∨ step: rejected at compile time because rounding and evaluation differences can change termination and produced values
  rationale: rounding and evaluation differences can change termination and produced values, so range termination cannot be a stable contract over FP
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-004(x).
  ∀ operation requiring equality ∨ ordering: expresses that requirement through a named capability or equivalent compile-time constraint
  ∧ ∀ raw floating-point type: ¬∃ satisfaction of the default stable-equality or total-order capabilities because their results and comparisons may vary across supported environments
  rationale: floating-point results and comparisons may vary across supported environments, so they cannot back default equality/order capabilities
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-005(x).
  ∀ (sorting ∨ other ordered traversal) of raw floating-point values: fails at compile time because NaN, signed zero, rounding, and platform-dependent evaluation can prevent a stable total order
  ∧ ∃ permitted_path: a future explicitly configured total-order numeric wrapper provides the required capability ∧ ∀ raw `float` ∧ `double`: remain unsupported by the default policy
  rationale: NaN, signed zero, rounding, and platform-dependent evaluation prevent a stable total order for raw FP
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-006(x).
  ∀ (equality ∨ distinctness ∨ frequency counting ∨ other identity operation) over raw floating-point values: rejected unless an explicitly approved numeric policy provides the required semantics, because rounding and special-value behavior can make those results non-deterministic
  ∧ ∀ context: ¬∃ implicit epsilon comparison ∨ NaN normalization policy provided
  rationale: rounding and special-value behavior make FP identity results non-deterministic without an explicit numeric policy
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-007(x).
  ∀ collection operation that compares values: applies the same numeric capability constraints recursively to its element, key, and value types
  ∧ ∀ equality of collections containing raw floating-point values: rejected by default even when the collection itself can store those values, because nested floating-point comparisons may not be stable across supported environments
  ∧ ∀ recursion: traverses only the components the library can analyze — `Collection`, `Producer`, `MapEntry`, `cljonic::Variant` alternatives, and the scalars themselves — ∧ stops at a user-defined class boundary under `REQ-NUM-018`
  rationale: nested floating-point comparisons may not be stable across supported environments, even when storage is permitted
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-10-31, rationale_source: origin_artifact}

λ REQ-NUM-008(x).
  ∀ numeric_conversion_operation: has an explicit target type ∧ ¬∃ selection of its result type through a global configuration constant ∧ ¬∃ required external application configuration file
  ∧ ∀ named conversion: destination(`to_byte`) ≡ std::byte ∧ destination(`to_char`) ≡ char ∧ destination(`to_short`) ≡ short ∧ destination(`to_int`) ≡ int ∧ destination(`to_long`) ≡ long ∧ destination(`to_long_long`) ≡ long long
  ∧ ∀ unsigned named conversion: destination(`to_ushort`) ≡ unsigned short ∧ destination(`to_uint`) ≡ unsigned int ∧ destination(`to_ulong`) ≡ unsigned long ∧ destination(`to_ulong_long`) ≡ unsigned long long
  ∧ ∀ floating named conversion: destination(`to_float`) ≡ float ∧ destination(`to_double`) ≡ double ∧ destination(`to_long_double`) ≡ long double
  ∧ destination(`to_size`) ≡ destination(`to_count`) ≡ destination(`to_index`) ≡ std::size_t ∧ `to_count` and `to_index` are complete behavioral aliases of `to_size` ∧ their preflights match `can_to_size`
  ∧ ∀ these aliases: same source admission, policies, exactness, failures, fallback, diagnostics, and std::size_t representability check ∧ ¬∃ implied collection-specific bounds or capacity check
  ∧ ∀ generic conversion `to<T>(value)`: destination ≡ explicit T ∧ admits only source/destination combinations with defined cljonic conversion contracts ∧ ¬∃ arbitrary C++ cast facility
  ∧ generic destination `bool`, character types other than supported `char`, enum, pointer, or user-defined type: rejected at compile time ∧ typedef aliases follow their underlying type
  ∧ ∀ enum exclusion: `std::byte` is explicitly exempt under its approved byte contract ∧ ¬∃ blanket exemption for scoped enums
  ∧ admitted generic destinations include `char`, `std::byte`, and supported non-character integer and binary floating-point types subject to their operation contracts
  ∧ ∀ named conversion and generic conversion expressing the same contract: identical admission, result, and failure behavior
  ∧ ∀ typedef alias naming the same type: ¬∃ distinct conversion specialization solely because of the alias name
  ∧ ∀ conversion entry: API surface and destination approved ∧ source admission follows REQ-NUM-013 ∧ exactness and constant evaluation follow REQ-NUM-009 ∧ runtime result representation, preflight, and failure behavior follow REQ-NUM-010 and REQ-NUM-010A–010E ∧ loss policies follow REQ-NUM-012 ∧ an operation-level behavioral specification is required before implementation
  rationale: familiar native destinations and an explicit generic destination support application needs without globally configurable numeric aliases; count and index share the size destination type
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-009(x).
  ∀ numeric conversion without an explicitly selected loss policy: exact by default ∧ succeeds only when the supplied value is exactly representable in the destination ∧ ¬∃ silent truncation, rounding, wrapping, or saturation
  ∧ ∀ supported conversion and corresponding preflight: usable in constant expressions when the supplied value, selected policy, and target environment support constant evaluation
  ∧ ∀ failed conversion required to be a constant expression: compilation fails ∧ ¬∃ runtime diagnostic recording ∨ handler invocation ∨ fallback return during constant evaluation
  ∧ ∀ failed preflight in a constant expression: returns false ∧ ¬∃ `CompileTimeFailure` solely because the checked conversion would fail
  ∧ a conversion call not required to be constant-evaluated follows selected runtime mode even when its input is a literal ∧ ¬∃ guarantee of `CompileTimeFailure` merely because a value is statically knowable
  ∧ explicit conversion checks the supplied value ∧ ¬∃ requirement that every value of the source type fit the destination ∧ ordinary argument admission follows the revised type-based rule in REQ-CONV-001
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010(x).
  ∀ runtime conversion: provides an idiomatic preflight that checks whether the supplied value can be converted under the selected policy ∧ conversion returns its destination value directly rather than requiring a checked-result wrapper
  ∧ ∀ named `to_*`: provides corresponding `can_to_*` ∧ generic `to<T>`: provides `can_to<T>`
  ∧ ∀ preflight: returns true exactly when the corresponding conversion succeeds for the same source value and selected policy ∧ accepts the same source types and policies ∧ rejects unsupported source types at compile time
  ∧ ∀ preflight: false return ¬∃ recording of diagnostic ∨ invocation of failure handler ∧ non-throwing ∧ non-allocating
  ∧ preflight result applies only to the checked value and policy ∧ a subsequent change of value or policy invalidates that guarantee
  ∧ a false preflight followed by conversion of the same value and policy produces the configured normal fallback or diagnostic stop ∧ diagnostic code reflects the same failed conditions under the approved precedence
  ∧ this equivalence applies to numeric, character, byte, and count/index/size conversions ∧ ¬∃ requirement for caching or a particular implementation
  | refinements: REQ-NUM-010A–010E
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010A(x).
  ∀ application: may select normal mode instead of diagnostic mode ∧ normal-mode runtime conversion failure returns a documented destination value
  ∧ normal-mode integer destination failure: returns `std::numeric_limits<T>::max()` ∧ includes `std::size_t` for `to_count`, `to_index`, and `to_size`
  ∧ normal-mode floating destination failure: returns `std::numeric_limits<T>::max()` — the largest finite destination value
  ∧ normal-mode `std::byte` destination failure: returns a byte with all bits set ∧ normal-mode `char` destination failure: returns NUL (`'\0'`), outside cljonic's valid String-character domain
  ∧ fallback is not a universally distinguishable error code ∧ success may produce the same value ∧ callers requiring certainty use the preflight
  ∧ normal-mode fallback passed to another API is an ordinary destination value ∧ receiving API applies its own documented checks ∧ ¬∃ inference of prior conversion failure ∧ ¬∃ hidden failure flag
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010B(x).
  ∀ supported implementation: provides a selectable diagnostic mode in which a runtime conversion failure records a compact error code in a static variable ∧ stops execution without returning a conversion value
  ∧ application selects conversion mode at compile time using `CLJONIC_CONVERSION_DIAGNOSTICS` ∧ undefined macro defaults to normal mode (`0`) ∧ `1` selects diagnostic mode ∧ every other value rejected at compile time
  ∧ configuration set before including cljonic ∧ consistent across all application translation units ∧ no external configuration file required
  ∧ normal mode: ¬∃ diagnostic-state storage, handler reference, registration, or initialization ∧ `conversion_error()` returns `ConversionError::none` ∧ ¬∃ claim of zero conversion checking or executable-code overhead
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010C(x).
  ∀ diagnostic code: non-allocating ∧ suitable for inspection with a debugger or crash dump ∧ documented meaning ∧ ¬∃ runtime error-message construction requirement
  ∧ diagnostic code type: scoped enum `cljonic::core::ConversionError` with values `none`, `non_finite_input`, `invalid_character`, `unsupported_signed_zero`, `out_of_range`, `underflow_to_zero`, and `precision_loss`
  ∧ diagnostic mode: one library-managed static error code shared across the application and its translation units ∧ initially holds `ConversionError::none` before normal application execution
  ∧ successful conversions and all preflights leave the code unchanged ∧ diagnostic-mode failure sets the selected error before invoking the non-returning handler
  ∧ `cljonic::core::conversion_error()` provides non-throwing, non-allocating, read-only access to the recorded code ∧ handler can read a failure originating in any translation unit ∧ ¬∃ reset operation required
  ∧ debugger or crash-dump visibility depends on target and build configuration ∧ ¬∃ guarantee that a reset preserves diagnostic state
  ∧ diagnostic failure categories: out of range ∨ precision loss ∨ non-finite input ∨ nonzero underflow to zero ∨ invalid character ∨ unsupported signed zero
  ∧ failed preflight: ¬∃ diagnostic-state change ∧ unsupported source types and policy combinations: result in `CompileTimeFailure`, not runtime diagnostic categories
  ∧ if a failed conversion matches multiple categories: choose first applicable in order non-finite input → invalid character → unsupported signed zero → out of range → nonzero underflow to zero → precision loss
  ∧ determine failure and applicable categories under the selected policy before applying precedence ∧ precedence changes the diagnostic only, not conversion success
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010D(x).
  ∀ diagnostic-mode failure: record the error code before invoking an application-provided non-returning failure handler ∧ the handler may inspect the recorded code ∧ ¬∃ returning to the failed conversion
  ∧ ∀ failure handler: non-throwing ∧ ¬∃ dynamic allocation or deallocation
  ∧ handler non-returning, non-throwing, non-allocating behavior: application responsibility verified by review and target-specific tests ∧ cljonic declares and invokes the handler according to its contract ∧ ¬∃ claim that cljonic detects a handler returning or allocating
  ∧ returning from the declared `[[noreturn]]` handler violates its C++ contract ∧ ¬∃ recovery as an ordinary conversion failure
  ∧ diagnostic-mode application defines `[[noreturn]] void cljonic::core::conversion_failure_handler() noexcept` matching cljonic's declaration ∧ ¬∃ library-provided default handler ∧ ¬∃ runtime registration ∧ ¬∃ external configuration file required
  ∧ normal-mode application: ¬∃ requirement to define the diagnostic failure handler ∧ diagnostic build with reachable failure path and missing handler definition fails to link
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-010E(x).
  ∀ conversion mode: non-throwing ∧ non-allocating ∧ avoids performing an invalid underlying C++ conversion
  ∧ diagnostic state follows the single-threaded and caller-confinement model of REQ-PLAT-012 and REQ-PLAT-013 ∧ ¬∃ required synchronization or thread safety
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06}

λ REQ-NUM-011(x).
  ∀ potentially lossy conversion from a runtime floating-point value to an integer: ¬∃ performance by an implicitly narrowing overload because rounding and representation differences can change the converted result ∧ requires an explicitly checked or explicitly lossy conversion operation named to make the policy visible at the call site
  rationale: the policy must be visible at the call site because rounding and representation differences can change the converted result
  {source: stakeholder_decided, decided_by: original_spec_author, rationale_source: origin_artifact}

λ REQ-NUM-012(x).
  | scope:
    S and T denote the actual source and destination C++ types; s is the supplied source value.
    Integer excludes bool and all character types under REQ-NUM-013. Floating means a supported floating type under the environment rules below.
    Source/destination admission follows REQ-NUM-008 and REQ-NUM-013 independently of policy selection. The matrix applies only to admitted numeric pairs. Each permitted policy and result remains subject to every applicable value check below.
  | policy_matrix:

    | Source → destination | Exact default | Truncate | Nearest |
    | --- | --- | --- | --- |
    | Integer → integer | Value lies within destination range | Rejected | Rejected |
    | Integer → floating | Value is exactly representable | Rejected | Allowed |
    | Floating → integer | Value is finite, integral, and within destination range | Allowed | Rejected |
    | Different floating types | Value is exactly representable | Rejected | Allowed |
    | Same actual C++ type | Exact only; applicable validity checks remain | Rejected | Rejected |

    Same-type admission uses actual C++ type identity, not alias spelling or matching representations. Same-type floating conversions retain non-finite and signed-zero checks.
  | policy_interface:
    Omission selects exact. Explicit policy selection uses an argument after the value; matching preflight accepts the same policy argument.
    Policies are distinct, scoped compile-time tag objects: cljonic::core::conversion::truncate and cljonic::core::conversion::nearest. Unsupported source/destination/policy combinations are rejected at compile time, never silently ignored.
    An internal enum may support the tags. Neither a public runtime enum policy argument nor a separately named function for each policy is required.
  | integer_and_truncation_boundaries:
    Integer → integer succeeds exactly when the value fits the destination. Negative integer input to an unsigned destination, including std::size_t, fails as out_of_range before conversion; it never wraps modulo the destination range.
    For floating → integer, classify non-finite input before evaluating integrality, range, or truncation:
      exact → check finiteness, absence of a fractional part, and mathematical destination range before casting
      truncate → for finite input, truncate toward zero and check the mathematical truncated integer against destination range before casting; return it if it fits, otherwise fail as out_of_range
    Truncation can succeed when the original value lies outside integer range: -0.5 converts to unsigned zero. Never use an invalid cast as a safety test, wrap, or saturate.
  | floating_range_and_rounding:
    For either exact or nearest with a floating destination:
      finite input magnitude > destination's largest finite value → fail as out_of_range before rounding, even if unrestricted rounding would select that maximum
      exact → require exact representability
      nearest → select the nearest representable value, permitting precision loss; halfway ties select the even least-significant significand digit independently of ambient rounding mode
    The largest finite value may be a successful result when the source lies within destination range and the selected policy produces it, subject to all other checks. Infinity is never a successful result; clamping cannot replace overflow failure.
  | subnormal_and_underflow:
    For finite input within floating destination range, exact admits exactly representable subnormals; nearest admits a nonzero subnormal result.
    nearest ∧ nonzero source rounds to zero → fail as underflow_to_zero, for either sign
    Use the destination's actual representable values when it lacks subnormals; do not assume universal subnormal support.
  | nonfinite_and_zero:
    NaN and positive or negative infinity → fail as non_finite_input under every admitted numeric policy, including same-type conversion
    Use floating classification, not equality with NaN, before evaluating integrality, range, truncation, or rounding. Rejecting these values does not reject their source type or prohibit non-conversion storage or use.
    For floating zero → floating:
      destination supports signed zero → preserve the source zero's sign
      destination lacks signed zero ∧ source is positive zero → return positive zero
      destination lacks signed zero ∧ source is negative zero → fail as unsupported_signed_zero
    Both signs of floating zero convert exactly to integer zero. Integer zero converts to positive floating zero under every admitted policy.
  | failure_and_preflight:
    Failed value checks give false preflight and conversion failure under REQ-NUM-009 and REQ-NUM-010/010A–010E. Diagnostic classification and overlapping-failure precedence follow REQ-NUM-010C.
    Runtime mode behavior and required-constant-evaluation failure remain governed by those clauses. A normal-mode fallback is a failure result, not successful saturation.
  | supported_environments:
    Support float, double, and long double with binary radix where the environment satisfies these contracts. Generic conversion may additionally support compiler binary floating types with defined and satisfied contracts.
    Compiler options and runtime settings must not silently violate ties-to-even independent of ambient rounding mode, applicable subnormal and signed-zero rules, or non-finite detection where supported.
    Statically detectable unsupported floating types are rejected at compile time. Undetectable environmental restrictions are documented as unsupported configurations outside the contract. Non-binary formats remain unapproved.
  | boundaries:
    Range rules use representable values, not exponent-field comparisons alone. Wrapping, saturation, and other loss policies remain unapproved. Implementation requires an operation-level behavioral specification.
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06, compound_by_design: true}

λ REQ-NUM-013(x).
  | local_definitions:
    s ≡ original source value ∧ S ≡ actual source type ∧ T ≡ destination type
    I ≡ supported built-in integer types excluding bool and all character types
    F ≡ supported floating types under REQ-NUM-012 ∧ N ≡ I ∪ F
    C ≡ char ∧ B ≡ std::byte
    code(s) ≡ native numeric value for S = C, preserving the platform's plain-char signedness, or unsigned byte value for S = B; neither denotes a parsed decimal digit
    Type admission and value validation are separate. A matrix entry admits a source type; it does not establish that every value or policy succeeds.
  | boundaries:
    ∀ conversion_operation: distinct_from(Parsing) ∧ ¬implicitly_parse(text) ∧ ¬implicitly_invoke(user_defined_conversion)
    ∧ low_level_character_conversion: independent_of(String_character_validity) ∧ admit(NUL ∧ non_ASCII_values_when_representable)
    ∧ preserve(existing_String_valid_character_range ∧ character_is_valid ∧ ordinary_implicit_character_domain_rejection)
  | source_destination_matrix:
    ∀ destination T supported by REQ-NUM-008:
      (T ∈ I → permitted_source_types = N ∪ {C})
      ∧ (T ∈ F → permitted_source_types = N)
      ∧ (T = C → permitted_source_types = I ∪ {C, B})
      ∧ (T = B → permitted_source_types = I ∪ {C, B})
    ∀ pair outside the matrix: compile_time_rejection unless a separate governing contract explicitly admits it
    ∀ numeric pair S ∈ N, T ∈ N: policy_admission_and_value_checks under REQ-NUM-012
    ∀ T ∈ {C, B}: exact_default_only ∧ compile_time_reject(truncate ∨ nearest)
    ∀ S = C, T ∈ I: exact_default_only ∧ validate(native_numeric_value_fits_destination) before_cast ∧ preserve_numeric_value ∧ reject_negative_to_unsigned_as(out_of_range) ∧ compile_time_reject(truncate ∨ nearest)
    In particular, char sources are admitted for integer destinations only, not floating destinations. std::byte sources remain limited to char and std::byte destinations. Other character types, bool, application enums, pointers, and user-defined types are rejected. The byte entries explicitly exempt std::byte from enum exclusions; they do not exempt application enums.
  | character_validation:
    ∀ s of admitted source type S, T = C:
      v ≡ s when S ∈ I; otherwise code(s)
      ∧ validate(std::numeric_limits<char>::min() ≤ v ≤ std::numeric_limits<char>::max()) before_cast
      ∧ (value_fits_char → success(char_with_native_numeric_value(v)))
      ∧ (¬value_fits_char → false_preflight ∧ configured_conversion_failure(out_of_range))
      ∧ ¬truncate ∧ ¬wrap ∧ ¬interpret_integer_as_printed_decimal_digit
    ∀ S = C: to_char(s) succeeds unchanged for every native char value, including NUL and negative values on signed-char platforms
    to_char(s) ≡ to<char>(s) under this same contract
  | byte_validation:
    ∀ s of S ∈ I, T = B:
      validate(0 ≤ s ≤ UCHAR_MAX) before_cast
      ∧ ((0 ≤ s ≤ UCHAR_MAX) → success(byte_with_value(s)))
      ∧ (¬(0 ≤ s ≤ UCHAR_MAX) → false_preflight ∧ configured_conversion_failure)
    ∀ s of S = C, T = B:
      validate(0 ≤ code(s) ≤ UCHAR_MAX) before_cast
      ∧ ((0 ≤ code(s) ≤ UCHAR_MAX) → success(byte_with_value(code(s))))
      ∧ (¬(0 ≤ code(s) ≤ UCHAR_MAX) → false_preflight ∧ configured_conversion_failure(out_of_range))
      ∧ ¬reinterpret_negative_char_as_unsigned_byte
    ∀ s of S = B, T = B: success(s_unchanged)
    ∀ byte_conversion: ¬truncate ∧ ¬wrap ∧ byte_width_follows(UCHAR_MAX) ∧ ¬assume(eight_bit_byte)
    to_byte(s) ≡ to<std::byte>(s) under this same contract
  | type_identity_and_aliases:
    ∀ typedef_alias: admission_follows(actual_underlying_type) ∧ ¬distinct_type_from_alias_spelling
    ∀ character_type_alias: same_source_admission_as_underlying_character_type
    ∀ T ∈ {signed char, unsigned char} or aliases_of_those_types: generic_destination_rejected_at_compile_time
    ∀ supported_noncharacter_integer_destination: generic_destination_admitted_under_its_contract
    Examples: std::uint8_t aliases unsigned char on many platforms and inherits its exclusion; std::int8_t similarly inherits signed char exclusion. std::uint32_t is admitted when its underlying type is a supported non-character integer type such as unsigned int. Platform-dependent alias limitations are documented.
  | shared_contracts:
    ∀ supported T: same_type_source_admitted ∧ preserve(applicable_validity_and_special_value_checks)
    ∀ S ∈ F, T ∈ {C, B}: direct_call_rejected_at_compile_time, including_integral_valued_floating_sources_or_explicit_loss_policy
    Floating-to-character/byte use requires a successful explicit numeric-to-integer conversion first, followed by conversion of that integer. It does not introduce a direct floating-source overload.
    ∀ equivalent_named_and_generic_forms: identical_source_admission ∧ ¬admit(unlisted_character_or_byte_pair)
    ∀ unsupported_source_type: compile_time_rejection, not_runtime_value_failure
    ∀ admitted_source_value_failure: behavior_under(REQ-NUM-009 ∧ REQ-NUM-010 ∧ REQ-NUM-010A–010E)
    ∀ implementation: requires(operation_level_behavioral_specification)
  rationale: low-level conversions preserve the native platform meaning of char independently of String character validity; negative char values are not silently reinterpreted as unsigned byte codes, and floating-to-character/byte conversion must expose the intermediate numeric policy and successful integer conversion
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-11, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-014(x).
  ∀ `parse_float`: documents its accepted syntax, sign, decimal, exponent, infinity, NaN, range, rounding, and accuracy behavior
  ∧ ∀ parser: ¬∃ making of raw floating-point parsing suitable for stable equality, ordering, or identity contracts without the explicit numeric policy required elsewhere
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-NUM-015(x).
  ∀ fixed_width_arithmetic: checked behavior by default
  ∧ ∀ runtime arithmetic operation: provides corresponding preflight predicates such as `can_add`, `can_sub`, and `can_mult` ∧ when the predicate is false, the operation returns its documented default ∧ leaves its inputs unchanged
  ∧ ∀ compile_time_known arithmetic overflow: rejected during constant evaluation
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-NUM-015A(x).
  ∀ checked_arithmetic_operation: admits (supported_integer ∧ supported_integer) ∨ (supported_floating ∧ supported_floating)
  ∧ ∀ checked_arithmetic_operation: rejects (integer ∧ floating) ∨ (floating ∧ integer) ∨ unsupported_numeric_type ∨ Boolean ∨ character ∨ byte ∨ enum ∨ pointer ∨ user_defined_type at compile time
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015B(x).
  ∀ admitted integer ∨ floating-point arithmetic operands: conversion to an arithmetic working type is permitted only when it preserves the operand's exact mathematical value
  ∧ ∀ otherwise_lossy_conversion: rejected at compile time when detectable from the operand types ∨ reported as an unsuccessful operation when dependent on operand values
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015C(x).
  ∀ checked_arithmetic_operation: rejects any result that would overflow ∨ underflow its result type
  ∧ ∀ such failure: rejected during constant evaluation when compile-time known ∨ leaves the operands unchanged and follows the operation's documented runtime preflight and default-result contract when determined at runtime
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015D(x).
  ∀ checked_arithmetic_operation with integer operands of one identical supported type: result_type ≡ operand_type
  ∧ ∀ checked_arithmetic_operation with supported integer operands of different types: result_type ≡ the smallest supported built-in integer type whose complete value domain contains the complete value domains of both operand types
  ∧ ∀ such mixed-type operation: the selected result type is determined at compile time solely from the operand types ∧ no value-dependent result type is selected
  ∧ ∀ mixed integer pair with no supported lossless common type: rejected at compile time
  ∧ ∀ mixed integer operation: neither operand is implicitly converted through a lossy common-type selection ∨ C++ usual arithmetic conversion
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015E(x).
  ∀ checked_division with a divisor known to be zero during constant evaluation: rejected during compilation
  ∧ ∀ checked_division with a runtime divisor equal to zero: returns result_type{} ∧ leaves its operands unchanged
  ∧ ∀ corresponding_division_preflight: returns false for a zero runtime divisor
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015F(x).
  ∀ `div` ∨ `quot`: integer quotient ≡ exact quotient truncated toward zero
  ∧ ∀ `rem`: integer remainder has the dividend's sign ∧ dividend ≡ (`quot` × divisor) + remainder
  ∧ ∀ `mod`: integer modulus uses the quotient rounded toward negative infinity ∧ modulus has the divisor's sign ∧ dividend ≡ (floor_quotient × divisor) + modulus
  ∧ ∀ minimum signed integer dividend divided by negative one: checked overflow failure
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015G(x).
  ∀ checked_floating_arithmetic_operation: admits operands of one identical supported binary floating-point type ∧ result_type ≡ operand_type
  ∧ ∀ floating operands of different types: rejected at compile time
  ∧ ∀ admitted finite normal ∨ representable_subnormal operand: ordinary finite binary floating arithmetic permitted, including the inherent rounding of the operation
  ∧ ∀ result whose exact mathematical magnitude exceeds the result type's finite range: checked overflow failure
  ∧ ∀ nonzero exact mathematical result that rounds to zero: checked underflow failure
  ∧ ∀ NaN ∨ positive_infinity ∨ negative_infinity operand or result: checked failure
  ∧ ∀ signed_zero result where the floating type supports signed zero: preserves its arithmetic sign
  ∧ ∀ checked_floating_division with zero divisor: follows REQ-NUM-015E
  ∧ ¬∃ requirement that ordinary arithmetic results be exactly representable beyond the source- and destination-type no-loss-conversion constraint
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015H(x).
  ∀ runtime arithmetic operation with a defined checked_failure condition: provides the corresponding preflight ∧ accepted types and values are evaluated under the same contract
  ∧ checked_preflight_domain: `can_add` for every admitted `add` arity ∨ `can_sub` for every admitted `sub` arity ∨ `can_mult` for every admitted `mult` arity ∨ `can_div` for every admitted `div` arity ∨ `can_quot` for `quot` ∨ `can_rem` for `rem` ∨ `can_mod` for `mod` ∨ `can_inc` for `inc` ∨ `can_dec` for `dec` ∨ `can_negate` for `negate` ∨ `can_bit_shift_left` for `bit_shift_left` ∨ `can_bit_shift_right` for `bit_shift_right` ∨ `can_unsigned_bit_shift_right` for `unsigned_bit_shift_right`
  ∧ ∀ listed preflight: side-effect-free ∧ returns true exactly when its corresponding operation can produce its result without checked failure
  ∧ ∀ `compare` ∨ `min` ∨ `max` ∨ `min_key` ∨ `max_key` ∨ `is_zero` ∨ `is_positive` ∨ `is_negative` ∨ `is_even` ∨ `is_odd` ∨ `bit_not` ∨ `bit_and` ∨ `bit_or` ∨ `bit_xor` ∨ `bit_and_not` ∨ `bit_clear` ∨ `bit_set` ∨ `bit_flip` ∨ `bit_test`: ¬∃ corresponding runtime preflight required because admitted operands have no remaining operation-specific checked failure
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-17, compound_by_design: true}

λ REQ-NUM-015I(x).
  ∀ `add`: provides the Clojure-compatible arities `add<T>()`, unary `add(x)`, binary `add(x, y)`, and variadic `add(x, y, & more)`
  ∧ ∀ `add<T>()`: requires explicit supported numeric result type `T` ∧ returns `T{}`
  ∧ ∀ unary `add(x)`: returns `x` unchanged ∧ admits only supported numeric operands under REQ-NUM-015A
  ∧ ∀ binary ∨ variadic `add`: folds operands from left to right under the existing checked arithmetic result-type and failure contract
  ∧ ∀ variadic `add`: selects one static lossless common result type from the complete operand type list ∧ performs no value-dependent result-type selection ∧ rejects the call when no supported lossless common integer type or identical supported floating type exists
  ∧ ∀ binary ∨ variadic runtime checked_failure: leaves all operands unchanged ∧ returns the result type's value-initialized fallback
  ∧ ∀ binary ∨ variadic compile-time-known checked_failure: rejected during constant evaluation
  ∧ ∀ `can_add`: has the same operand domain and arity as `add` ∧ is side-effect-free ∧ is true exactly when `add` can produce its result without checked failure
  rationale: Clojure's `+` identity, unary forwarding, and left-to-right variadic sum are represented by explicit C++ arities while preserving cljonic's lossless checked arithmetic policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-18, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-015J(x).
  ∀ `sub`: provides the Clojure-compatible unary, binary, and variadic arities `sub(x)`, `sub(x, y)`, and `sub(x, y, & more)`
  ∧ ∀ unary `sub(x)`: returns the checked negation of `x`
  ∧ ∀ binary `sub(x, y)`: returns `x - y`
  ∧ ∀ variadic `sub(x, y, & more)`: subtracts each later operand from the accumulator from left to right
  ∧ ∀ `sub()`: rejected at compile time ∧ ¬∃ zero-argument subtraction identity
  ∧ ∀ unary ∨ binary ∨ variadic `sub`: admits operands only under the existing checked arithmetic operand domain ∧ selects one static lossless common result type for the complete operand type list ∧ performs no value-dependent result-type selection
  ∧ ∀ unary ∨ binary ∨ variadic runtime checked_failure: leaves all operands unchanged ∧ returns the result type's value-initialized fallback
  ∧ ∀ unary ∨ binary ∨ variadic compile-time-known checked_failure: rejected during constant evaluation
  ∧ ∀ `can_sub`: has the same unary, binary, and variadic operand domain and arity as `sub` ∧ is side-effect-free ∧ is true exactly when `sub` can produce its result without checked failure
  rationale: Clojure's `-` unary negation and left-to-right variadic subtraction are represented explicitly while preserving cljonic's lossless checked arithmetic policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-18, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-015K(x).
  ∀ `mult`: provides the Clojure-compatible arities `mult<T>()`, unary `mult(x)`, binary `mult(x, y)`, and variadic `mult(x, y, & more)`
  ∧ ∀ `mult<T>()`: requires explicit supported numeric result type `T` ∧ returns `T{1}`
  ∧ ∀ unary `mult(x)`: returns `x` unchanged ∧ admits only supported numeric operands under REQ-NUM-015A
  ∧ ∀ binary ∨ variadic `mult`: multiplies operands from left to right under the existing checked arithmetic result-type and failure contract
  ∧ ∀ binary ∨ variadic `mult`: selects one static lossless common result type for the complete operand type list ∧ performs no value-dependent result-type selection ∧ rejects the call when no supported lossless common integer type or identical supported floating type exists
  ∧ ∀ binary ∨ variadic runtime checked_failure: leaves all operands unchanged ∧ returns the result type's value-initialized fallback
  ∧ ∀ binary ∨ variadic compile-time-known checked_failure: rejected during constant evaluation
  ∧ ∀ `can_mult`: has the same operand domain and arity as `mult` ∧ is side-effect-free ∧ is true exactly when `mult` can produce its result without checked failure
  rationale: Clojure's `*` identity, unary forwarding, and left-to-right variadic product are represented explicitly while preserving cljonic's lossless checked arithmetic policy
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-18, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-015L(x).
  ∀ `div`: provides unary, binary, and variadic arities `div(x)`, `div(x, y)`, and `div(x, y, & more)`
  ∧ ∀ unary `div(x)`: admitted only for one supported binary floating-point type ∧ returns `1 / x` under REQ-NUM-015G ∧ integer unary `div(x)` is rejected at compile time
  ∧ ∀ binary ∨ variadic `div`: divides operands from left to right under the existing checked arithmetic result-type and failure contract
  ∧ ∀ binary ∨ variadic `div`: selects one static lossless common result type for the complete operand type list ∧ performs no value-dependent result-type selection
  ∧ ∀ existing integer `div`: retains its approved fixed-width integer quotient semantics and static lossless integer result type ∧ rejects a mixed integer/floating or unsupported operand pair at compile time
  ∧ ∀ binary ∨ variadic runtime checked_failure: leaves all operands unchanged ∧ returns the result type's value-initialized fallback
  ∧ ∀ unary ∨ binary ∨ variadic compile-time-known checked_failure: rejected during constant evaluation
  ∧ ∀ runtime zero divisor: binary ∨ variadic `div` returns the result type's value-initialized fallback ∧ matching preflight returns false
  ∧ ∀ `div()`: rejected at compile time ∧ ¬∃ zero-argument division identity
  ∧ ∀ `can_div`: has the same unary, binary, and variadic operand domain and arity as `div` ∧ is side-effect-free ∧ is true exactly when `div` can produce its result without checked failure
  rationale: Clojure's unary reciprocal and left-to-right variadic division are represented without rational-type expansion; integer unary division is excluded because cljonic has fixed-width integer quotient semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-18, rationale_source: origin_artifact, compound_by_design: true}

λ REQ-NUM-015M(x).
  ∀ `compare(x, y)`: accepts exactly two operands ∧ returns a negative integer when `x` is less than `y`, zero when equivalent under the comparison contract, and a positive integer when `x` is greater than `y`
  ∧ ∀ caller: depends only on the sign of the result ∧ ¬∃ requirement or guarantee that the result has an exact magnitude
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ never materializes a producer
  ∧ ∀ operand pair: admitted exclusively by cljonic concepts and existing conversion policies ∧ unsupported combinations are rejected at compile time ∧ ¬∃ silently invented ordering
  ∧ ∀ scalar ordering: uses `TotalOrder` and `TotallyOrdered` wherever applicable ∧ keeps stable equality and total ordering as separate requirements
  ∧ ∀ supported integral scalar pair: follows `SafeImplicitConversion` in a lossless common comparison domain ∧ rejects integer/floating, boolean/integer, character/integer, incompatible signed/unsigned, and unsupported scalar combinations
  ∧ ∀ `bool`: supports only direct `bool`/`bool` ordering under false < true, false == false, and true > false ∧ returns -1 for false/true and 1 for true/false ∧ ¬∃ implicit bool-to-int implementation or cross-category coercion
  ∧ ∀ character: supports plain `char`/`char` ordering ∧ compares underlying platform plain-character values by unsigned byte code without widening to an integral API domain ∧ signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, aliases of other character types, character/integer pairs, and incompatible character combinations are rejected
  ∧ ∀ scoped enumeration pair: permits two values of the same enumeration type ∧ compares underlying integral values without loss ∧ rejects different enumeration types, enumeration/integer pairs, and unscoped enumerations
  ∧ ∀ scoped enumeration implementation: obtains and compares underlying integral values in constant and runtime evaluation ∧ preserves enumeration type identity ∧ ¬∃ implicit public API conversion to an integral type
  ∧ ∀ user-defined scalar pair: admitted only when both operands satisfy `StableEqualityComparable` and `TotallyOrdered`, with non-throwing equality and ordering operations ∧ type authors provide a consistent ordering relation
  ∧ ∀ supported sequential collection pair: lexicographically compares `Vector` or `Queue` logical elements, or `String` characters, stopping at the first differing element or character
  ∧ ∀ sequential exhaustion: a shorter value is less than a longer value after equal corresponding elements ∧ equal lengths and equivalent elements compare as zero ∧ storage capacity and physical storage order do not affect the result
  ∧ ∀ `Vector` ∨ `Queue` ∨ `String`: support only corresponding admitted element or character types whose cross-type pair satisfies `SafeImplicitConversion` and `TotalOrder`
  ∧ ∀ `Map` ∨ `Set` ∨ `MapEntry`: comparison is unsupported ∧ no Map/Set traversal, storage, or entry order is used as an ordering guarantee ∧ no separate MapEntry ordering contract is established
  ∧ ∀ supported producer pair: lexicographically compares bounded produced values for `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, and `DropWhile` without materialization
  ∧ ∀ producer comparison: compares logical produced values, not construction parameters ∧ stops at the first differing produced value ∧ stops with exhaustion or bounded-observation rules rather than traversing beyond `CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE`
  ∧ ∀ unbounded producer: no more than the configured observation limit is observed ∧ identical observable prefixes through that limit compare as zero ∧ ¬∃ claim of complete equality or ordering beyond the observation limit
  ∧ ∀ finite producer: exhaustion is distinguished from reaching the observation limit ∧ an exhausted producer is less than a producer with remaining observable elements after equal preceding elements
  ∧ ∀ callback-backed producer: respects callback copy, ownership, non-throwing, invocation, and bounded-traversal contracts ∧ invokes no callbacks beyond those required to establish the result ∧ caches, retains, or materializes no generated elements
  ∧ ∀ producer element: satisfies the applicable `TotalOrder` requirement ∧ callable parameters and callback objects are not compared for ordering
  ∧ ∀ cross-family sequential pair: `Vector`, `Queue`, `String`, `Range`, `Repeat`, `Cycle`, `Iterate`, `Repeatedly`, `TakeWhile`, or `DropWhile` may compare by logical produced elements without depending on concrete collection or producer type
  ∧ ∀ cross-family element pair: admitted only when both element types satisfy applicable `SafeImplicitConversion` and `TotalOrder` requirements ∧ a `String` may compare with a sequential partner whose elements are plain `char` ∧ partner plain `char` values outside the String character range compare by their platform plain-character unsigned byte codes and do not change the String operand's own valid-character domain
  ∧ ∀ `cljonic::Variant`: admitted only when every alternative satisfies `TotallyOrdered` ∧ matching alternatives use established alternative semantics ∧ different alternatives follow only cljonic's explicit established Variant ordering policy
  ∧ ∀ unsupported alternative, wrapper, pointer, raw floating-point, unscoped enumeration, standard-library container/range/view, `Map`, `Set`, `MapEntry`, `std::optional`, `std::tuple`, `std::pair`, or `std::variant`: rejected at compile time
  ∧ ∀ complete admitted ordering: satisfies reflexivity, sign antisymmetry, transitivity, and equality consistency ∧ cross-type results remain consistent with the common value domain established by `SafeImplicitConversion`
  ∧ ∀ bounded producer comparison: ordering laws apply only to the observable comparison domain ∧ ¬∃ complete-sequence claim beyond that domain
  ∧ ∀ `compare`: provides no corresponding runtime preflight because admitted operands have no remaining operation-specific checked failure
  rationale: Clojure's sign-only comparison contract is represented without unrestricted Clojure dispatch or C++ implicit conversions; cljonic admits only explicitly bounded scalar, collection, producer, and Variant domains with stable ordering
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-28, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015N(x).
  ∀ `is_zero(x)`: public free function accepts exactly one supported integral scalar operand ∧ returns true exactly when `x` equals the value-initialized zero of its type
  ∧ ∀ operation: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  ∧ ∀ (Boolean ∨ character ∨ byte ∨ enum ∨ raw floating-point ∨ pointer ∨ unsupported_numeric_type ∨ user-defined_type): rejected at compile time
  rationale: Clojure-compatible is_zero identifies the integral scalar value zero without admitting equality categories that use separate stable-identity or numeric policies
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015O(x).
  ∀ `is_positive(x)`: public free function accepts exactly one supported integral scalar operand ∧ returns true exactly when `x > 0`
  ∧ ∀ unsigned integral operand: all values satisfy `x >= 0`, so the result is true when `x` is nonzero and false when `x` is zero
  ∧ ∀ operation: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  ∧ ∀ (Boolean ∨ character ∨ byte ∨ enum ∨ raw floating-point ∨ pointer ∨ unsupported_numeric_type ∨ user-defined_type): rejected at compile time
  rationale: Clojure-compatible is_positive identifies positive integral scalar values while preserving the fixed integer domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015P(x).
  ∀ `is_negative(x)`: public free function accepts exactly one supported integral scalar operand ∧ returns true exactly when `x < 0`
  ∧ ∀ unsigned integral operand: returns false because every admitted unsigned value is nonnegative
  ∧ ∀ operation: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  ∧ ∀ (Boolean ∨ character ∨ byte ∨ enum ∨ raw floating-point ∨ pointer ∨ unsupported_numeric_type ∨ user-defined_type): rejected at compile time
  rationale: Clojure-compatible is_negative identifies negative integral scalar values while preserving the fixed integer domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015Q(x).
  ∀ `is_even(x)`: public free function accepts exactly one supported integral scalar operand ∧ returns true exactly when `x` is divisible by two
  ∧ ∀ operation: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  ∧ ∀ (Boolean ∨ character ∨ byte ∨ enum ∨ raw floating-point ∨ pointer ∨ unsupported_numeric_type ∨ user-defined_type): rejected at compile time
  rationale: Clojure-compatible is_even identifies integral parity without admitting implicit conversion or floating-point parity semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015R(x).
  ∀ `is_odd(x)`: public free function accepts exactly one supported integral scalar operand ∧ returns true exactly when `x` is not divisible by two
  ∧ ∀ operation: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  ∧ ∀ (Boolean ∨ character ∨ byte ∨ enum ∨ raw floating-point ∨ pointer ∨ unsupported_numeric_type ∨ user-defined_type): rejected at compile time
  rationale: Clojure-compatible is_odd identifies integral parity without admitting implicit conversion or floating-point parity semantics
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015S(x).
  ∀ `greater(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities ∧ returns exactly `bool`
  ∧ ∀ unary `greater(x)`: returns true
  ∧ ∀ binary `greater(x₁, x₂)`: returns true exactly when `x₁` is greater than `x₂`
  ∧ ∀ variadic `greater(x₁, …, xₙ)`: returns true exactly when every adjacent pair is strictly decreasing in the admitted order, evaluated left to right and short-circuited at the first false pair
  ∧ ∀ operand pair: uses the admitted scalar, collection, producer, String, and Variant ordering domain and cross-type conversion policy established by `REQ-NUM-015M` ∧ unsupported combinations are rejected at compile time
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ never materializes a producer ∧ provides no runtime preflight
  rationale: Clojure-compatible greater provides a boolean strict-decreasing predicate while cljonic reuses its established total-order domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015T(x).
  ∀ `greater_equal(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities ∧ returns exactly `bool`
  ∧ ∀ unary `greater_equal(x)`: returns true
  ∧ ∀ binary `greater_equal(x₁, x₂)`: returns true exactly when `x₁` is greater than or equal to `x₂`
  ∧ ∀ variadic `greater_equal(x₁, …, xₙ)`: returns true exactly when every adjacent pair is decreasing or equal in the admitted order, evaluated left to right and short-circuited at the first false pair
  ∧ ∀ operand pair: uses the admitted scalar, collection, producer, String, and Variant ordering domain and cross-type conversion policy established by `REQ-NUM-015M` ∧ unsupported combinations are rejected at compile time
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ never materializes a producer ∧ provides no runtime preflight
  rationale: Clojure-compatible greater_equal provides a boolean non-increasing predicate while cljonic reuses its established total-order domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015U(x).
  ∀ `less(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities ∧ returns exactly `bool`
  ∧ ∀ unary `less(x)`: returns true
  ∧ ∀ binary `less(x₁, x₂)`: returns true exactly when `x₁` is less than `x₂`
  ∧ ∀ variadic `less(x₁, …, xₙ)`: returns true exactly when every adjacent pair is strictly increasing in the admitted order, evaluated left to right and short-circuited at the first false pair
  ∧ ∀ operand pair: uses the admitted scalar, collection, producer, String, and Variant ordering domain and cross-type conversion policy established by `REQ-NUM-015M` ∧ unsupported combinations are rejected at compile time
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ never materializes a producer ∧ provides no runtime preflight
  rationale: Clojure-compatible less provides a boolean strict-increasing predicate while cljonic reuses its established total-order domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015V(x).
  ∀ `less_equal(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities ∧ returns exactly `bool`
  ∧ ∀ unary `less_equal(x)`: returns true
  ∧ ∀ binary `less_equal(x₁, x₂)`: returns true exactly when `x₁` is less than or equal to `x₂`
  ∧ ∀ variadic `less_equal(x₁, …, xₙ)`: returns true exactly when every adjacent pair is increasing or equal in the admitted order, evaluated left to right and short-circuited at the first false pair
  ∧ ∀ operand pair: uses the admitted scalar, collection, producer, String, and Variant ordering domain and cross-type conversion policy established by `REQ-NUM-015M` ∧ unsupported combinations are rejected at compile time
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ never materializes a producer ∧ provides no runtime preflight
  rationale: Clojure-compatible less_equal provides a boolean non-decreasing predicate while cljonic reuses its established total-order domain
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015W(x).
  ∀ `min(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities
  ∧ ∀ unary `min(x)`: returns `x` unchanged
  ∧ ∀ binary ∨ variadic `min(x₁, …, xₙ)`: returns the least operand value under the admitted integral comparison order, converted to the statically selected lossless common comparison type for the complete operand list
  ∧ ∀ operand list: contains only supported integral scalar operands ∧ excludes Boolean, character, byte, enumeration, raw floating-point, pointer, and user-defined operands ∧ each adjacent operand pair is admitted by the lossless common comparison domain and `SafeImplicitConversion` policy of `REQ-NUM-015M` ∧ incompatible pairs are rejected at compile time ∧ no value-dependent result-type selection occurs
  ∧ ∀ tied least operands: returns the earliest operand's value converted to the common comparison type
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ provides no runtime preflight
  rationale: Clojure-compatible min selects the least admitted numeric value while returning it in the statically determined common comparison type
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015X(x).
  ∀ `max(x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic arities
  ∧ ∀ unary `max(x)`: returns `x` unchanged
  ∧ ∀ binary ∨ variadic `max(x₁, …, xₙ)`: returns the greatest operand value under the admitted integral comparison order, converted to the statically selected lossless common comparison type for the complete operand list
  ∧ ∀ operand list: contains only supported integral scalar operands ∧ excludes Boolean, character, byte, enumeration, raw floating-point, pointer, and user-defined operands ∧ each adjacent operand pair is admitted by the lossless common comparison domain and `SafeImplicitConversion` policy of `REQ-NUM-015M` ∧ incompatible pairs are rejected at compile time ∧ no value-dependent result-type selection occurs
  ∧ ∀ tied greatest operands: returns the earliest operand's value converted to the common comparison type
  ∧ ∀ operation: is constexpr-capable ∧ noexcept ∧ non-mutating ∧ non-allocating ∧ never throws ∧ provides no runtime preflight
  rationale: Clojure-compatible max selects the greatest admitted numeric value while returning it in the statically determined common comparison type
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-10, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015Y(x).
  ∀ `max_key(k, x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic candidate arities
  ∧ ∀ unary `max_key(k, x)`: returns `x`
  ∧ ∀ binary ∨ variadic `max_key(k, x₁, …, xₙ)`: selects and returns the candidate for which `k(candidate)` produces the greatest key under the admitted numeric comparison order
  ∧ ∀ key function: is invoked once for each candidate as needed for comparison ∧ is copyable and invocable without throwing ∧ accepts each candidate through the existing safe implicit-conversion policy ∧ returns a key admitted by the numeric scalar pair/comparison domain established by `REQ-NUM-015M`
  ∧ ∀ key pair: uses the same integral lossless-common-comparison domain, conversion policy, and compile-time rejection policy established by `REQ-NUM-015M` ∧ incompatible key types or combinations are rejected at compile time
  ∧ ∀ candidate: is admitted when it can be returned unchanged as an exact C++ value and passed to `k` under the existing value, callback, and conversion contracts ∧ incompatible key functions or candidates are rejected at compile time
  ∧ ∀ tied greatest keys: key ties mean comparison equivalence (`compare(k(xᵢ), k(xⱼ))` returns zero) ∧ candidate values need not be equality-comparable ∧ returns the last candidate in argument order
  ∧ ∀ result: preserves the exact C++ type and value of the selected candidate ∧ does not materialize or cache the candidate sequence ∧ never throws
  ∧ ∀ operation: is constexpr-capable when `k` and its invocation support constant evaluation ∧ noexcept when `k` and candidate copying support nothrow operation ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  rationale: Clojure-compatible max-key selects the candidate with the greatest numeric key and deliberately preserves Clojure's last-candidate tie behavior
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-30, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-015Z(x).
  ∀ `min_key(k, x₁, …, xₙ)` with `n ≥ 1`: public free function accepts Clojure-style unary, binary, and variadic candidate arities
  ∧ ∀ unary `min_key(k, x)`: returns `x`
  ∧ ∀ binary ∨ variadic `min_key(k, x₁, …, xₙ)`: selects and returns the candidate for which `k(candidate)` produces the least key under the admitted numeric comparison order
  ∧ ∀ key function: is invoked once for each candidate as needed for comparison ∧ is copyable and invocable without throwing ∧ accepts each candidate through the existing safe implicit-conversion policy ∧ returns a key admitted by the numeric scalar pair/comparison domain established by `REQ-NUM-015M`
  ∧ ∀ key pair: uses the same integral lossless-common-comparison domain, conversion policy, and compile-time rejection policy established by `REQ-NUM-015M` ∧ incompatible key types or combinations are rejected at compile time
  ∧ ∀ candidate: is admitted when it can be returned unchanged as an exact C++ value and passed to `k` under the existing value, callback, and conversion contracts ∧ incompatible key functions or candidates are rejected at compile time
  ∧ ∀ tied least keys: key ties mean comparison equivalence (`compare(k(xᵢ), k(xⱼ))` returns zero) ∧ candidate values need not be equality-comparable ∧ returns the last candidate in argument order
  ∧ ∀ result: preserves the exact C++ type and value of the selected candidate ∧ does not materialize or cache the candidate sequence ∧ never throws
  ∧ ∀ operation: is constexpr-capable when `k` and its invocation support constant evaluation ∧ noexcept when `k` and candidate copying support nothrow operation ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ provides no runtime preflight
  rationale: Clojure-compatible min-key selects the candidate with the least numeric key and deliberately preserves Clojure's last-candidate tie behavior
  {source: stakeholder_decided, decided_by: human, timestamp: 2027-01-01, rationale_source: origin_artifact, origin_artifact: Clojure docs provided in this invocation, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-016(x).
  ∃ permitted_path: wrapping and saturating arithmetic provided ∧ ∀ such_operation: separately named ∧ ¬∃ implicit behavior of the default arithmetic operations
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-NUM-017(x).
  ∀ context: the first-pass numeric convenience family includes checked fixed-width arithmetic corresponding to `add`, `sub`, `mult`, `div`, `quot`, `rem`, and `mod`, with Clojure-compatible `add` arities under REQ-NUM-015I, `sub` arities under REQ-NUM-015J, `mult` arities under REQ-NUM-015K, `div` arities under REQ-NUM-015L, and matching `can_add`, `can_sub`, `can_mult`, and `can_div` preflights; scalar, collection, producer, and Variant comparison corresponding to `compare` under REQ-NUM-015M, boolean ordering corresponding to `greater`, `greater_equal`, `less`, and `less_equal` under REQ-NUM-015S–015V, plus integral scalar selection corresponding to `min` under REQ-NUM-015W and `max` under REQ-NUM-015X, `min_key` selection under REQ-NUM-015Z, and `max_key` selection under REQ-NUM-015Y; integer-step operations corresponding to `inc`, `dec`, and `negate`; constrained numeric predicates corresponding to `is_zero` under REQ-NUM-015N, `is_positive` under REQ-NUM-015O, `is_negative` under REQ-NUM-015P, `is_even` under REQ-NUM-015Q, and `is_odd` under REQ-NUM-015R; explicit conversions corresponding to `to_byte`, `to_char`, `to_count`, `to_double`, `to_float`, `to_index`, `to_int`, `to_long`, `to_long_double`, `to_long_long`, `to_short`, `to_size`, `to_uint`, `to_ulong`, `to_ulong_long`, `to_ushort`, and `to<T>` under REQ-NUM-008; and fixed-width bitwise operations `bit_not`, `bit_and`, `bit_or`, `bit_xor`, `bit_and_not`, `bit_clear`, `bit_set`, `bit_flip`, `bit_test`, `bit_shift_left`, `bit_shift_right`, and `unsigned_bit_shift_right`
  ∧ ∀ such_operation: obeys the applicable compile-time capability, representability, overflow, division-by-zero, shift-count, floating-point, and preflight requirements
  ∧ ∀ raw floating-point value: remains excluded from operations that require the stable equality, identity, or total-order capabilities defined by this document
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-06}

λ REQ-NUM-018(x).
  ∀ user-defined class type — an `AggregateLikeStruct` ∨ a non-aggregate class — that provides `operator==` — defaulted ∨ user-written — and that comparison is non-throwing: admitted to the `StableEquality` domain, whether or not it contains floating-point members
  ∧ ∀ such type: the numeric capability recursion of `REQ-NUM-007` stops at this type boundary ∧ the library performs no member-level analysis of it ∧ the library never inspects, requires, or reasons about its individual members
  ∧ ∀ equality semantics inside such a type, including floating-point, NaN, and precision behavior: the responsibility of the type's author, not of cljonic; admitting the type is an explicit transfer of that burden to the user
  ∧ ∀ user-defined class type whose equality comparison is unavailable ∨ potentially throwing: outside the `StableEquality` domain ∧ rejected at compile time when used for equality; ∀ comparison: non-throwing status may be explicitly declared ∨ implicitly deduced, but a user-written comparison without a non-throwing exception specification is potentially throwing
  ∧ ∀ such rejection: does not itself prohibit storage when the applicable independent storage contract is satisfied
  ∧ ∀ non-aggregate user-defined class: admission requires `StableEquality` and the non-throwing comparison that the map-key and set-element contract also requires; that contract additionally requires non-throwing copy construction and assignment, which `equal` does not need because it never copies an operand
  ∧ ∀ parameterized standard-library wrapper (`std::pair`, `std::optional`, `std::tuple`, `std::variant`) ∧ ∀ other wrapper whose inner types the library cannot analyze: rejected however instantiated, because a floating-point or otherwise unsupported component could otherwise be smuggled in behind the wrapper; the standard library declares none of these comparisons non-throwing, so admission by the non-throwing-comparison rule already excludes them and no separate exclusion list is needed
  ∧ ∀ context: this boundary is an admitted limitation of the type system, not a defect — C++23 provides no standard reflection, so member-level analysis of an arbitrary user-defined class is unavailable; C++26 static reflection would be required to close it
  rationale: a type that states its own equality contract is a trustworthy boundary; refusing to admit it would remove ordinary C++ value types from the collection domain without making the equality any more verifiable
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-07, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-NUM-019(x).
  ∀ floating-point equality comparison that is statically detectable at compile time: rejected at compile time ∧ never deferred to a runtime check
  ∧ ∀ raw floating-point operand of `equal` ∨ `not_equal` (any arity): rejected at compile time
  ∧ ∀ `Set` element type ∧ ∀ `Map` key type that is a raw floating-point type: rejected at compile time, because set membership and map key lookup are equality comparisons
  ∧ ∀ element, key, value, producer-parameter, or `Variant` alternative type of a `Collection`, `Producer`, `MapEntry`, or composite that is detectable as floating-point-bearing: rejected at compile time wherever that component participates in equality
  ∧ ∀ context: detectability is the criterion — every floating-point equality comparison the library can detect must be rejected ∧ ¬∃ detectable comparison that is silently admitted
  ∧ ∀ undetectable case (a floating-point member inside an opaque user-defined class, aggregate or non-aggregate): cljonic does not inspect or validate that member ∧ equality admission and semantics at that boundary are governed by `REQ-NUM-018` ∧ ¬∃ claim that the library detected the member
  ∧ ∀ storage independent of equality: storing a floating-point value where the operation never compares it (for example `Vector<double, N>` element storage or `Map<int, double, N>` value storage) remains permitted ∧ every equality operation over such a collection remains rejected at compile time
  rationale: floating-point identity is not stable across supported environments; the defensible policy is to reject every detectable instance and to state honestly where detection stops
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-07, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-002N(x).
  ∀ context: the supported free-function vocabulary includes `can_add` for every admitted `add` arity, `can_sub` for every admitted `sub` arity, `can_mult` for every admitted `mult` arity, and `can_div` for every admitted `div` arity for checked fixed-width arithmetic preflight
  ∧ ∀ corresponding arithmetic function: uses the documented checked default behavior ∧ ∀ wrapping ∨ saturating alternative: uses distinct names
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-18}

## Stored Closures and Higher-Order Function Family

λ REQ-VAL-021(x).
  ∀ stored closure whose closure type satisfies the required bounded representation, construction, copying, moving, destruction, and non-allocation capabilities: supported as a collection element and map value in the supported collection contract
  ∧ ∀ storing of a closure: ¬∃ granting of equality, ordering, map-key, set-element, or serialization capabilities
  {source: stakeholder_decided, decided_by: original_spec_author}

λ REQ-FN-025(x).
  ∀ context: the first-pass higher-order function family includes `identity`, `constantly`, `complement`, `partial`, `fnil`, `juxt`, `every_pred`, `some_fn`, and `apply`, in addition to the `comp` behavior defined by this document
  ∧ ∀ higher-order function or function adapter: expresses compatible parameter and return types through concepts or equivalent compile-time constraints ∧ returns a function when the function's contract specifies one ∧ preserves the invocation and non-allocation requirements of its captured functions and values
  ∧ ∀ (`juxt` ∧ `every_pred` ∧ `some_fn`): define their short-circuit, result-shape, and invocation-order behavior ∧ ∀ (`partial` ∧ `fnil`): define their captured-argument and default-argument behavior ∧ ∀ `apply`: defines its supported final sequence argument and capacity behavior
  ∧ ∀ such_function: remains an ordinary function operation ∧ ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  {source: stakeholder_decided, decided_by: original_spec_author, compound_by_design: true}

λ REQ-FN-025A(x).
  ∀ `identity(x)`: public free function accepts exactly one argument ∧ returns `x` unchanged while preserving its exact C++ type and value
  ∧ ∀ `identity(x)`: is constexpr ∧ noexcept ∧ non-mutating ∧ non-allocating
  ∧ ∀ (`identity()` ∨ `identity(x₁, x₂, …)`): rejected at compile time
  ∧ ∀ `identity`: remains an ordinary function operation ∧ ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching)
  rationale: Clojure's `identity` function returns its argument unchanged
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-27, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-025B(x).
  ∀ `complement(predicate)`: public higher-order function accepts exactly one predicate argument ∧ returns a function that captures or represents the predicate copy
  ∧ ∀ returned function: forwards every supplied invocation argument unchanged to the predicate ∧ returns the logical negation of the predicate invocation's bool result
  ∧ ∀ predicate invocation: uses the predicate's ordinary C++ callable result as a bool value ∧ supports predicate call signatures accepted by the library concepts
  ∧ ∀ (`complement()` ∨ `complement(predicate₁, predicate₂, …)` ∨ incompatible predicate): rejected at compile time
  ∧ ∀ `complement`: is constexpr when the predicate and invocation support constant evaluation ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior ∧ preserves the predicate's invocation behavior
  ∧ ∀ `complement`: ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  rationale: Clojure-compatible complement negates a predicate result while forwarding the predicate's invocation arguments
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-29, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-025C(x).
  ∀ `constantly(value)`: public higher-order function accepts exactly one argument ∧ captures or represents a copy of `value` for the function it returns
  ∧ ∀ invocation of the returned function: accepts zero or more supplied invocation arguments ∧ ignores every supplied argument ∧ returns a copy of the same C++ type and value as `value`
  ∧ ∀ `value`: requires nothrow copy construction ∧ rejects throwing-copy values at compile time
  ∧   ∀ `constantly(value)`: is constexpr when copy and storage support constant evaluation ∧ noexcept for copy and invocation when the stored value and returned function support nothrow copy construction and invocation ∧ non-mutating ∧ non-allocating
  ∧ ∀ (`constantly()` ∨ `constantly(value₁, value₂, …)`): rejected at compile time
  ∧ ∀ `constantly`: remains an ordinary function operation ∧ ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  rationale: Clojure-compatible constantly is a higher-order function that returns a function that returns the captured value for every invocation
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-11-30, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-025D(x).
  ∀ `every_pred(p)` ∨ `every_pred(p₁, p₂, …, pₙ)`: accepts at least one predicate ∧ captures or represents copies of every predicate when it returns a function
  ∧ ∀ returned function: accepts a common supplied invocation argument list ∧ forwards the complete argument list to each invoked predicate ∧ returns true exactly when every predicate returns a logical true bool result
  ∧ ∀ invocation: evaluates predicates from left to right ∧ short-circuits at the first predicate that returns false ∧ invokes no later predicate after that first false result
  ∧ ∀ predicate: copy-constructible without throwing ∧ invocable without throwing for the common invocation argument list ∧ returns exactly `bool`
  ∧ ∀ inspectable predicate parameter type: accepts each corresponding supplied invocation argument only through the existing safe implicit-conversion policy ∧ an uninspectable callable is admitted only when its common argument-list invocation is nothrow and returns exactly `bool`
  ∧ ∀ (`every_pred()` ∨ throwing-copy predicate ∨ incompatible invocation ∨ non-bool predicate result ∨ potentially throwing predicate invocation): rejected at compile time with a targeted diagnostic naming `every_pred`
  ∧ ∀ `every_pred`: is constexpr when the predicates and invocation support constant evaluation ∧ noexcept for admitted invocation ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior
  ∧ ∀ `every_pred`: ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  rationale: Clojure-compatible every_pred combines predicates into one function that tests all supplied arguments against every predicate, left to right, and short-circuits after the first false predicate
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-01, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-025E(x).
  ∀ `fnil(f, x₁, …, xₙ)` with `n ≥ 1`: public higher-order function captures or represents a copy of `f` and copies each replacement `x₁, …, xₙ` ∧ rejects throwing-copy functions or replacements at compile time
  ∧ ∀ `fnil(f)` ∨ replacement count exceeding the fixed parameter count of `f`: rejected at compile time
  ∧ ∀ returned callable: has the same fixed parameter count as `f`, or the same variadic callable capacity as `f`; for fixed callables, call argument count must exactly match `f`; for variadic callables, concrete variadic argument packs may be checked and invoked
  ∧ ∀ argument supplied to a patchable position `i ∈ 1…n`: replace it only when it is exactly equal to the position's C++ default value `T{}` under cljonic's `NothrowStableEqualityComparable` rules ∧ pass any non-default argument unchanged
  ∧ ∀ argument at an unpatched fixed position ∨ extra variadic argument: pass it unchanged
  ∧ ∀ replacement for a patchable parameter type `T`: admit only an exact `T` value or a value-preserving implicit conversion to `T` under cljonic's existing safe-conversion policy ∧ reject narrowing, unsafe, and incompatible conversions at compile time
  ∧ ∀ callable parameter type inspectable from a fixed or concrete generic invocation: perform parameter-count, replacement-conversion, and invocability checks at compile time ∧ admit a generic callable only when each concrete common invocation can be checked as nothrow and compatible
  ∧ ∀ concrete invocation: replace default arguments by copy before invoking `f` ∧ forward non-default arguments and unpatched arguments unchanged ∧ return the exact result of `f`
  ∧ ∀ `fnil(f, …)`: is constexpr when `f`, replacements, equality, conversion, and invocation support constant evaluation ∧ returned invocation is noexcept when `f` and concrete invocation are nothrow ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior
  ∧ ∀ (`throwing-copy f` ∨ `throwing-copy replacement` ∨ throwing or incompatible callable invocation ∨ types outside the stable-equality patch domain ∨ incompatible replacement/argument/return forwarding): rejected at compile time with a targeted diagnostic naming `fnil`
  ∧ ∀ `fnil`: ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  rationale: Clojure-compatible fnil patches default/nil argument positions while cljonic uses the typed `T{}` DefaultElement and stable, nothrow equality as the C++ absence representation
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-09, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

λ REQ-FN-025F(x).
  ∀ `juxt(f₁, …, fₙ)` with `n ≥ 1`: public higher-order function captures or represents non-throwing copies of every supplied function
  ∧ ∀ invocation of the returned function: accepts a common invocation argument list ∧ forwards the complete argument list unchanged to each function from left to right
  ∧ ∀ result: contains the exact invocation result of each function at the corresponding tuple position, in left-to-right function order
  ∧ ∀ tuple position: preserves the exact C++ result type of that function's invocation
  ∧ ∀ function: copy-constructible without throwing ∧ invocable without throwing for every common invocation argument list accepted by the returned function ∧ every invocation parameter accepts its corresponding argument through the existing safe implicit-conversion policy
  ∧ ∀ (`juxt()` ∨ throwing-copy function ∨ incompatible invocation argument list ∨ potentially throwing function invocation ∨ unsafe function-parameter conversion): rejected at compile time with a targeted diagnostic naming `juxt`
  ∧ ∀ `juxt(f₁, …, fₙ)`: is constexpr when the captured functions and invocations support constant evaluation ∧ invocation is noexcept for admitted arguments ∧ non-mutating ∧ non-allocating ∧ ordinary function behavior
  ∧ ∀ `juxt`: ¬∃ (transducer semantics ∨ runtime type dispatch ∨ hidden mutable caching ∨ implicit callback retention by collection results)
  rationale: Clojure-compatible juxt juxtaposes functions over the same argument list and returns their results in left-to-right order; a C++ tuple preserves heterogeneous result types
  {source: stakeholder_decided, decided_by: human, timestamp: 2026-12-26, rationale_source: origin_artifact, rationale_approved_by: human, compound_by_design: true}

## Traceability and Related Requirements

- **Downstream Artifact**: Numeric functions, checked arithmetic helpers, bitwise functions, `compare`, boolean ordering functions (`greater`, `greater_equal`, `less`, `less_equal`), integral scalar selection functions (`min`, `max`, `min_key`, `max_key`), and higher-order functions (`identity`, `constantly`, `complement`, `every_pred`, `partial`, `juxt`, `fnil`, `apply`).
- **Governed REQs**: `REQ-NUM-000`–`019`, `REQ-NUM-010A`–`010E`, `REQ-NUM-015A`–`015Z`, `REQ-FN-002N`, `REQ-VAL-021`, `REQ-FN-025`–`025F`.
