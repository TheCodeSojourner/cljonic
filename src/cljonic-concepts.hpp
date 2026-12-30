#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <ranges>
#include <span>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

#include <cljonic-core-collection-maximum-element-count.hpp>

/** \page implicit-conversions Safe implicit conversions
 * Use the type an operation asks for whenever possible. For a collection, check its element, key, or value type; for a
 * producer, check its documented value and count types. These rules apply when creating values, looking them up,
 * providing fallbacks, updating or removing them, and checking whether an operation can succeed.
 *
 * \section conversion-automatic When numbers convert automatically
 *
 * You can pass a different numeric type within the same numeric domain when the conversion preserves every possible
 * value of that type, not just the value you happen to pass:
 * - A \c short can become a \c long \c long without losing its value.
 * - A \c float can become a \c double without losing precision. Integer and floating-point types are separate domains:
 * conversions between them are rejected in both directions, even when a particular value is representable.
 *
 * A conversion that could lose information is rejected at compile time, even for a literal that fits. For example,
 * passing an \c int to an operation expecting \c short is rejected even when the argument is \c 1. Floating-point
 * numbers do not automatically become integers.
 *
 * \section conversion-explicit What to do when a call is rejected
 *
 * First check that you chose the intended types. If you need to convert a value, check that it fits the destination
 * and that any loss of precision or fractional part is acceptable, then convert it explicitly before the call. **Do
 * not add a cast just to silence an error: a cast can discard information, and cljonic cannot recover or check what
 * was lost before the call.**
 *
 * Use the requested type for booleans, characters, enums, pointers, and user-defined values; they do not automatically
 * convert to other types. For example, use \c true rather than \c 1 for a boolean, and a character such as \c 'a'
 * rather than its integer character code.
 *
 * \section conversion-operation Check the operation's own rules
 *
 * Safe numeric conversion is not permission to mix types everywhere. If an operation requires matching types or a
 * particular cljonic type, supply exactly that. Do not expect it to wrap a value in another type, accept a different
 * callback type, or compare otherwise unsupported types for equality.
 *
 * Some operations explicitly accept additional types and check their values before converting them. Follow that
 * operation's documentation; do not assume the same exception applies to other calls.
 *
 * When importing a standard-library range or view, make sure the values it yields can safely become the destination
 * elements. Iterating the range must not throw. If you use a transform view, make its transformation non-throwing too;
 * use \c noexcept when the transformation genuinely cannot throw.
 */

namespace cljonic {

// Private compile-time metadata used by the public concepts below. Collection
// implementations specialize these traits to opt into the closed nominal
// collection domain; extent helpers validate bounded source types without
// inspecting runtime data.
namespace concepts_detail {

// A small closed-world tag lets concepts distinguish collection families
// without exposing implementation-specific type traits as public API.
enum class collection_kind { none, vector, map, set, queue, string };

// A template-dependent false value for instantiation-dependent static_assert
// diagnostics (REQ-DIAG-009): the assertion is ill-formed only where the
// enclosing template is instantiated, so uninstantiated diagnostic overloads
// never fire.
template <typename...>
inline constexpr bool dependent_false = false;

template <typename T>
inline constexpr bool is_cljonic_map_entry_v = false;

// Static parameter-type extraction for the callables the higher-order free
// functions can inspect: a function pointer, or a class type with one
// non-template operator(). A generic callable or a templated operator() is not
// inspectable and reports known=false.
template <typename P>
struct CallableSignatureParameters {
    static constexpr bool known = false;
    using type = std::tuple<>;
};

template <typename R, typename C, typename... Args>
struct CallableSignatureParameters<R (C::*)(Args...) const noexcept> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename R, typename C, typename... Args>
struct CallableSignatureParameters<R (C::*)(Args...) const> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename R, typename C, typename... Args>
struct CallableSignatureParameters<R (C::*)(Args...) noexcept> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename R, typename C, typename... Args>
struct CallableSignatureParameters<R (C::*)(Args...)> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename R, typename... Args>
struct CallableSignatureParameters<R (*)(Args...) noexcept> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename R, typename... Args>
struct CallableSignatureParameters<R (*)(Args...)> {
    static constexpr bool known = true;
    using type = std::tuple<Args...>;
};

template <typename F>
struct CallableParameters : CallableSignatureParameters<F> {};

template <typename F>
    requires requires { &F::operator(); }
struct CallableParameters<F> : CallableSignatureParameters<decltype(&F::operator())> {};

template <typename F>
using CallableParameterTypes = CallableParameters<std::decay_t<F>>::type;

template <typename T>
concept CharacterType =
    std::same_as<T, char> || std::same_as<T, signed char> || std::same_as<T, unsigned char> ||
    std::same_as<T, wchar_t> || std::same_as<T, char8_t> || std::same_as<T, char16_t> || std::same_as<T, char32_t>;

template <typename To, typename From>
inline constexpr bool value_preserving_arithmetic = false;

template <typename To, typename From>
    requires(std::is_arithmetic_v<To> && std::is_arithmetic_v<From>)
inline constexpr bool value_preserving_arithmetic<To, From> =
    !std::same_as<To, bool> && !std::same_as<From, bool> && !CharacterType<To> && !CharacterType<From> &&
    std::is_integral_v<To> == std::is_integral_v<From> &&
    std::numeric_limits<To>::radix == std::numeric_limits<From>::radix &&
    std::numeric_limits<To>::digits >= std::numeric_limits<From>::digits &&
    (std::is_floating_point_v<To> || (std::is_integral_v<From> && (std::is_signed_v<To> || !std::is_signed_v<From>))) &&
    (!std::is_floating_point_v<To> ||
     (std::numeric_limits<To>::max_exponent >=
      (std::is_integral_v<From> ? std::numeric_limits<From>::digits : std::numeric_limits<From>::max_exponent))) &&
    (!std::is_floating_point_v<From> ||
     (std::is_floating_point_v<To> &&
      std::numeric_limits<To>::min_exponent <= std::numeric_limits<From>::min_exponent &&
      (!std::numeric_limits<From>::has_infinity || std::numeric_limits<To>::has_infinity) &&
      (!std::numeric_limits<From>::has_quiet_NaN || std::numeric_limits<To>::has_quiet_NaN) &&
      (!std::numeric_limits<From>::has_signaling_NaN || std::numeric_limits<To>::has_signaling_NaN) &&
      std::numeric_limits<To>::has_denorm >= std::numeric_limits<From>::has_denorm));

template <typename Source>
concept NothrowRangeTraversal =
    requires(Source& source, std::ranges::iterator_t<Source> iterator, std::ranges::sentinel_t<Source> sentinel) {
        { std::ranges::begin(source) } noexcept;
        { std::ranges::end(source) } noexcept;
        { *iterator } noexcept;
        { ++iterator } noexcept;
        { iterator != sentinel } noexcept -> std::same_as<bool>;
        { iterator == sentinel } noexcept -> std::same_as<bool>;
    };

template <typename Source>
struct nothrow_range_traversal : std::bool_constant<NothrowRangeTraversal<Source>> {};

// Standard views do not propagate noexcept on every traversal operation;
// their base traversal, iterator copies, and callbacks determine safety.
template <typename Range>
struct nothrow_range_traversal<std::ranges::ref_view<Range>> : nothrow_range_traversal<Range> {};

template <typename Range>
struct nothrow_range_traversal<const std::ranges::ref_view<Range>> : nothrow_range_traversal<Range> {};

template <typename Base, typename Function>
struct nothrow_range_traversal<std::ranges::transform_view<Base, Function>>
    : std::bool_constant<nothrow_range_traversal<Base>::value &&
                         std::is_nothrow_copy_constructible_v<std::ranges::iterator_t<Base>> &&
                         std::is_nothrow_copy_constructible_v<std::ranges::sentinel_t<Base>> &&
                         std::is_nothrow_move_constructible_v<std::ranges::iterator_t<Base>> &&
                         std::is_nothrow_move_constructible_v<std::ranges::sentinel_t<Base>> &&
                         std::is_nothrow_invocable_v<Function&, std::ranges::range_reference_t<Base>>> {};

template <typename Base, typename Function>
    requires std::ranges::input_range<const Base>
struct nothrow_range_traversal<const std::ranges::transform_view<Base, Function>>
    : std::bool_constant<nothrow_range_traversal<const Base>::value &&
                         std::is_nothrow_copy_constructible_v<std::ranges::iterator_t<const Base>> &&
                         std::is_nothrow_copy_constructible_v<std::ranges::sentinel_t<const Base>> &&
                         std::is_nothrow_move_constructible_v<std::ranges::iterator_t<const Base>> &&
                         std::is_nothrow_move_constructible_v<std::ranges::sentinel_t<const Base>> &&
                         std::is_nothrow_invocable_v<const Function&, std::ranges::range_reference_t<const Base>>> {};

template <typename T>
concept IntegerIndexType =
    std::integral<std::remove_cvref_t<T>> && (!std::same_as<std::remove_cvref_t<T>, bool>) &&
    (!std::same_as<std::remove_cvref_t<T>, char>) && (!std::same_as<std::remove_cvref_t<T>, signed char>) &&
    (!std::same_as<std::remove_cvref_t<T>, unsigned char>) && (!std::same_as<std::remove_cvref_t<T>, wchar_t>) &&
    (!std::same_as<std::remove_cvref_t<T>, char8_t>) && (!std::same_as<std::remove_cvref_t<T>, char16_t>) &&
    (!std::same_as<std::remove_cvref_t<T>, char32_t>);

// Convert an admitted API index only when its value is representable by the
// library's normalized size_t index domain. Collection-specific bounds remain
// at each collection's call site because lookup and association have different
// valid ranges.
template <IntegerIndexType IndexType>
[[nodiscard]] constexpr auto try_normalize_index(IndexType index) noexcept -> std::optional<std::size_t> {
    if (!std::in_range<std::size_t>(index)) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(index);
}

// The unspecialized form rejects types by default. Each supported collection
// specializes this trait with its nominal identity and collection kind.
template <typename T>
struct collection_traits {
    static constexpr bool is_cljonic_collection = false;
    static constexpr collection_kind kind = collection_kind::none;
};

// Remove cv/ref qualifiers so concepts behave consistently for values,
// references, and const references.
template <typename T>
inline constexpr bool is_cljonic_collection_v = collection_traits<std::remove_cvref_t<T>>::is_cljonic_collection;

template <typename T>
inline constexpr collection_kind collection_kind_of_v = collection_traits<std::remove_cvref_t<T>>::kind;

// Extract a source's compile-time element count when one is knowable. A
// dynamic extent remains acceptable because it must be checked at runtime.
template <typename T>
struct static_extent : std::integral_constant<std::size_t, std::dynamic_extent> {};

template <typename ElementType, std::size_t Extent>
struct static_extent<std::span<ElementType, Extent>> : std::integral_constant<std::size_t, Extent> {};

template <typename ElementType, std::size_t Extent>
struct static_extent<std::array<ElementType, Extent>> : std::integral_constant<std::size_t, Extent> {};

template <typename ElementType, std::size_t Extent>
struct static_extent<ElementType[Extent]> : std::integral_constant<std::size_t, Extent> {};

template <typename T>
inline constexpr std::size_t static_extent_v = static_extent<std::remove_cvref_t<T>>::value;

// Static sources must fit their destination capacity before construction;
// dynamic sources defer that decision to the bounded copy loop.
template <typename T, std::size_t CapacityValue>
inline constexpr bool static_extent_fits_v =
    static_extent_v<T> == std::dynamic_extent || static_extent_v<T> <= CapacityValue;

// A closed-world tag distinguishing producer families, parallel to collection_kind
// but for the separate producer nominal domain (CljonicSource ≡ collection ∨ producer).
enum class producer_kind {
    none,
    range,
    repeat,
    cycle,
    iterate,
    repeatedly,
    take_while,
    drop_while,
    dedupe,
    distinct,
    flatten,
    concat,
    interleave,
    interpose,
    map,
    map_indexed,
    mapcat,
    filter,
    keep,
    keep_indexed,
    keys,
    vals,
    take_nth,
    partition,
    partition_all,
    partition_by,
    take,
    drop,
    drop_last,
};

// The unspecialized form rejects types by default. Each supported producer
// specializes this trait with its nominal identity and producer kind.
template <typename T>
struct producer_traits {
    static constexpr bool is_cljonic_producer = false;
    // Producers opt into Next/Rest/HasNext/HasRest tail admission explicitly.
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::none;
};

template <typename T>
inline constexpr bool is_cljonic_producer_v = producer_traits<std::remove_cvref_t<T>>::is_cljonic_producer;

template <typename T>
inline constexpr producer_kind producer_kind_of_v = producer_traits<std::remove_cvref_t<T>>::kind;

// Nominal admission for the cljonic composite value type cljonic::Variant
// (REQ-CAP-011). The Variant header specializes this trait; the unspecialized
// form rejects types by default, mirroring collection_traits and
// producer_traits. std::variant is NOT admitted: it is not a cljonic value type.
template <typename T>
struct cljonic_variant_traits {
    static constexpr bool is_cljonic_variant = false;
};

template <typename T>
inline constexpr bool is_cljonic_variant_v = cljonic_variant_traits<std::remove_cvref_t<T>>::is_cljonic_variant;

// The standard-library variant is NOT a cljonic value type (REQ-CAP-011): it is
// rejected as an equality operand and as a map key or set element. It may be
// used only as an internal implementation detail of cljonic::Variant.
template <typename T>
struct is_std_variant : std::false_type {};

template <typename... Alternatives>
struct is_std_variant<std::variant<Alternatives...>> : std::true_type {};

template <typename T>
inline constexpr bool is_std_variant_v = is_std_variant<std::remove_cvref_t<T>>::value;

// Recursive component analysis for composite values in the closed cljonic
// value domain (REQ-CAP-010). `contains_floating_point_v<T>` reports whether a
// floating-point type occurs as T itself or inside any stored component of a
// supported composite (cljonic::Variant alternatives, cljonic collections, and
// MapEntry). `contains_callable_v<T>` reports whether a callable type occurs as
// a component of a composite (including function pointers); callables never
// admit stable value equality.
template <typename T>
struct contains_floating_point : std::bool_constant<std::floating_point<std::remove_cvref_t<T>>> {};

template <typename T>
inline constexpr bool contains_floating_point_v = contains_floating_point<std::remove_cvref_t<T>>::value;

template <typename T>
struct contains_callable : std::false_type {};

template <typename T>
inline constexpr bool contains_callable_v = contains_callable<std::remove_cvref_t<T>>::value;

// A function pointer is callable even though it happens to define operator==;
// the callable-component rejection rule treats it as a callable for composite
// admission (REQ-CAP-010) so address-as-key semantics are never exposed.
template <typename Return, typename... Args>
struct contains_callable<Return (*)(Args...)> : std::true_type {};

template <typename Return, typename... Args>
struct contains_callable<Return (*)(Args...) noexcept> : std::true_type {};

// Non-throwing equality of a type's own comparison (REQ-FN-002G): the type's own
// operator== must be declared noexcept. This is the recursive guarantee behind
// operations declared noexcept; a cljonic::Variant declares its own noexcept
// ==, so detection succeeds through that operator.
template <typename T>
inline constexpr bool nothrow_equality_v = requires(const T& left, const T& right) {
    { left == right } noexcept -> std::convertible_to<bool>;
};

// A standard-library range or container is outside the equality domain: `equal`
// is not part of the C++ interoperability surface, so a standard range is
// rejected wherever it occurs as an operand or a stored component, at any
// depth. Cljonic collections and producers are themselves ranges, so the base
// case excludes them and each one recurses into its component types instead.
template <typename T>
struct contains_standard_range
    : std::bool_constant<std::ranges::range<T> && !is_cljonic_collection_v<T> && !is_cljonic_producer_v<T>> {};

template <typename T>
inline constexpr bool contains_standard_range_v = contains_standard_range<std::remove_cvref_t<T>>::value;

// Nominal walker-coverage gate (REQ-NUM-019). The recursive walkers above are
// enumerative, not reflective: the unspecialized form reports "no floating
// point / no callable" for every type it does not know. That default is correct
// only for types whose members are genuinely unanalyzable (a user-defined
// aggregate, REQ-NUM-018). A library-owned composite exposes its components as
// template arguments, so its omission from the walkers would silently admit a
// detectable floating-point comparison.
//
// Each library-owned composite therefore declares coverage in its own header.
// The primary template denies coverage, so an added type that opts into a
// nominal trait without opting into walker coverage is not stable-equality
// comparable.
template <typename T>
struct walker_coverage {
    static constexpr bool declared = false;
};

template <typename T>
inline constexpr bool is_cljonic_composite_v =
    is_cljonic_collection_v<T> || is_cljonic_producer_v<T> || is_cljonic_map_entry_v<T> || is_cljonic_variant_v<T>;

template <typename T>
inline constexpr bool walker_coverage_declared_v = walker_coverage<std::remove_cvref_t<T>>::declared;

// Types outside the nominal domain keep the benefit of the doubt: their members
// cannot be analyzed at all, so no coverage declaration is possible or required.
template <typename T>
inline constexpr bool walker_coverage_ok_v = !is_cljonic_composite_v<T> || walker_coverage_declared_v<T>;

} // namespace concepts_detail

namespace concepts {

// ============================================================================
// Storage & Element Capability Concepts
// ============================================================================

template <typename T>
concept SupportedIntegralScalar =
    std::integral<std::remove_cvref_t<T>> && !std::same_as<std::remove_cvref_t<T>, bool> &&
    !std::same_as<std::remove_cvref_t<T>, char> && !std::same_as<std::remove_cvref_t<T>, signed char> &&
    !std::same_as<std::remove_cvref_t<T>, unsigned char> && !std::same_as<std::remove_cvref_t<T>, wchar_t> &&
    !std::same_as<std::remove_cvref_t<T>, char8_t> && !std::same_as<std::remove_cvref_t<T>, char16_t> &&
    !std::same_as<std::remove_cvref_t<T>, char32_t>;

/** Requires that \p T has a default value and is copyable. */
template <typename T>
concept CopyableElement = std::default_initializable<T> && std::copyable<T>;

/** Requires that all collection storage lifetime and copy operations do not throw. */
template <typename T>
concept NothrowCollectionElement = CopyableElement<T> && std::destructible<T> && requires(T value, const T& other) {
    { T{} } noexcept;
    { T{other} } noexcept;
    { value = other } noexcept;
};

/** Requires nothrow copy, move, assignment, and destruction for fixed-arity pair/tuple projections.
 *  This is intentionally not collection-storage admission: projection members may be
 *  explicitly constructible producer values that have no default value. */
template <typename T>
concept NothrowProjectionMember =
    std::copy_constructible<T> && std::move_constructible<T> && std::destructible<T> &&
    std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_copy_assignable_v<T> && std::is_nothrow_move_assignable_v<T> && std::is_nothrow_destructible_v<T>;

/** Admits identical types or value-preserving arithmetic conversions within
 *  the same integer or floating-point domain. Integer/floating crossings and
 *  Boolean, character, enumeration, pointer, or user-defined domains are excluded. */
template <typename T, typename Arg>
concept SafeImplicitConversion =
    std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<Arg>> ||
    concepts_detail::value_preserving_arithmetic<std::remove_cvref_t<T>, std::remove_cvref_t<Arg>>;

/** Requires safe implicit conversion and non-throwing element construction. */
template <typename T, typename Arg>
concept NothrowElementConstruction = SafeImplicitConversion<T, Arg> && requires(Arg&& argument) {
    { T(std::forward<Arg>(argument)) } noexcept;
};

// ============================================================================
// Value Capability Concepts
// ============================================================================

/** Requires non-throwing stable value equality comparison, explicitly rejecting
 *  floating-point types to prevent NaN/precision instabilities in map keys
 *  and set elements.
 *
 *  For composite values this is recursive: every stored component must admit
 *  stable equality, callable components are always rejected, and the composite's
 *  own equality must be valid. A library-owned composite must also declare that
 *  the walkers reach its components (`walker_coverage`), so an added composite
 *  that skips the declaration fails here instead of silently admitting a
 *  detectable floating-point comparison. */
template <typename T>
concept StableEqualityComparable = std::equality_comparable<T> && concepts_detail::nothrow_equality_v<T> &&
                                   !concepts_detail::contains_floating_point_v<T> &&
                                   !concepts_detail::contains_callable_v<T> && concepts_detail::walker_coverage_ok_v<T>;

/** Requires a strict total ordering layered on stable equality. */
template <typename T>
concept TotallyOrdered = StableEqualityComparable<T> && std::totally_ordered<T>;

/** Retains the explicit non-throwing equality constraint for operations declared
 *  \c noexcept (such as \c equal and \c not_equal). Stable equality also requires
 *  a non-throwing comparison. */
template <typename T>
concept NothrowEqualityComparable = StableEqualityComparable<T> && concepts_detail::nothrow_equality_v<T>;

/** Requires stable equality combined with non-throwing collection storage and a
 *  non-throwing comparison: the admission contract shared by map keys and set
 *  elements.
 *
 *  The comparison requirement is what keeps a parameterized standard-library
 *  wrapper out of a key or element position: `std::pair`, `std::optional`,
 *  `std::tuple`, and `std::variant` do not declare their comparisons
 *  non-throwing, so a floating-point component cannot be smuggled into a map key
 *  or set element behind one, whatever the wrapper is instantiated with. */
template <typename T>
concept NothrowStableEqualityComparable =
    StableEqualityComparable<T> && NothrowCollectionElement<T> && concepts_detail::nothrow_equality_v<T>;

/** Requires a `cljonic::Variant` alternative admissible for storage:
 *  non-throwing collection storage. Floating-point and callable alternatives
 *  are permitted for storage because storage does not require equality. */
template <typename T>
concept NothrowVariantAlternative = NothrowCollectionElement<T>;

/** Requires a `cljonic::Variant` alternative admissible for equality:
 *  non-throwing storage AND a non-throwing comparison, so a `cljonic::Variant`
 *  declared `noexcept` cannot terminate through a throwing `operator==`. */
template <typename T>
concept ComparableVariantAlternative = NothrowStableEqualityComparable<T> && NothrowEqualityComparable<T>;

// ============================================================================
// Level 1: CollectionConcept (Nominal Collection Admission)
// ============================================================================

/** Requires input-range traversal from a const source expression. */
template <typename T>
concept ConstInputRange = std::ranges::input_range<const T>;

/** Requires non-throwing input-range traversal from a const source expression. */
template <typename T>
concept NothrowConstInputRange =
    ConstInputRange<T> &&
    requires(const T& source, std::ranges::iterator_t<const T> iterator, std::ranges::sentinel_t<const T> sentinel) {
        { std::ranges::begin(source) } noexcept;
        { std::ranges::end(source) } noexcept;
        { *iterator } noexcept;
        { ++iterator } noexcept;
        { iterator++ } noexcept;
        { iterator == sentinel } noexcept -> std::same_as<bool>;
    };

/** Requires non-throwing traversal and construction from the actual range reference. */
template <typename T, typename Source>
concept NothrowRangeConstruction =
    std::ranges::input_range<Source> && NothrowElementConstruction<T, std::ranges::range_reference_t<Source>> &&
    concepts_detail::nothrow_range_traversal<std::remove_reference_t<Source>>::value;

/** Gates types admitted to the closed nominal cljonic collection domain
 *  through cljonic-owned trait specialization. */
template <typename T>
concept CljonicCollection = concepts_detail::is_cljonic_collection_v<T>;

/** Gates types admitted to the separate producer nominal domain through
 *  cljonic-owned trait specialization, distinct from CljonicCollection. */
template <typename T>
concept CljonicProducer = concepts_detail::is_cljonic_producer_v<T>;

/** Nominal identity gate for \ref Range "Range" producer types. */
template <typename T>
concept CljonicRange =
    CljonicProducer<T> && (concepts_detail::producer_kind_of_v<T> == concepts_detail::producer_kind::range);

/** Nominal identity gate for \ref Repeat "Repeat" producer types. */
template <typename T>
concept CljonicRepeat =
    CljonicProducer<T> && (concepts_detail::producer_kind_of_v<T> == concepts_detail::producer_kind::repeat);

/** Nominal identity gate for \ref Cycle "Cycle" producer types. */
template <typename T>
concept CljonicCycle =
    CljonicProducer<T> && (concepts_detail::producer_kind_of_v<T> == concepts_detail::producer_kind::cycle);

/** Nominal identity gate for \ref Iterate "Iterate" producer types. */
template <typename T>
concept CljonicIterate =
    CljonicProducer<T> && (concepts_detail::producer_kind_of_v<T> == concepts_detail::producer_kind::iterate);

/** Nominal identity gate for \ref Repeatedly "Repeatedly" producer types. */
template <typename T>
concept CljonicRepeatedly =
    CljonicProducer<T> && (concepts_detail::producer_kind_of_v<T> == concepts_detail::producer_kind::repeatedly);

/** Requires a nothrow-storable element and a copyable, non-throwing const step transition from T to T. */
template <typename T, typename Step>
concept IterateStep = NothrowCollectionElement<T> && std::copy_constructible<Step> &&
                      std::is_nothrow_copy_constructible_v<Step> && requires(const Step& step, T value) {
                          { std::invoke(step, value) } noexcept -> std::same_as<T>;
                      };

/** Requires a nothrow-storable element and a copyable, non-throwing zero-argument callback producing T. */
template <typename T, typename Step>
concept RepeatedlyStep = NothrowCollectionElement<T> && std::copy_constructible<Step> &&
                         std::is_nothrow_copy_constructible_v<Step> && requires(Step& step) {
                             { std::invoke(step) } noexcept -> std::same_as<T>;
                         };

/** Admits either a stored collection or a producer to the combined source
 *  domain used by `into` materialization and its `fits_into` preflight. */
template <typename T>
concept CljonicSource = (CljonicCollection<T> || CljonicProducer<T>) && NothrowConstInputRange<T>;

/** Nominal identity gate for \ref Vector "Vector" collection types. */
template <typename T>
concept CljonicVector =
    CljonicCollection<T> && (concepts_detail::collection_kind_of_v<T> == concepts_detail::collection_kind::vector);

/** Nominal identity gate for \ref Map "Map" collection types. */
template <typename T>
concept CljonicMap =
    CljonicCollection<T> && (concepts_detail::collection_kind_of_v<T> == concepts_detail::collection_kind::map);

/** Nominal identity gate for \ref Set "Set" collection types. */
template <typename T>
concept CljonicSet =
    CljonicCollection<T> && (concepts_detail::collection_kind_of_v<T> == concepts_detail::collection_kind::set);

/** Nominal identity gate for \ref Queue "Queue" collection types. */
template <typename T>
concept CljonicQueue =
    CljonicCollection<T> && (concepts_detail::collection_kind_of_v<T> == concepts_detail::collection_kind::queue);

/** Nominal identity gate for \ref String "String" collection types. */
template <typename T>
concept CljonicString =
    CljonicCollection<T> && (concepts_detail::collection_kind_of_v<T> == concepts_detail::collection_kind::string);

// ============================================================================
// Level 2: CapabilityConcept (Structural Collection Capabilities)
// ============================================================================

/** Requires that an admitted nominal collection provides non-throwing count()
 * sequence observation, returning std::size_t. The is_empty free function is
 * derived from this count. */
template <typename C>
concept SequenceableCollection = CljonicCollection<C> && requires(const C& c) {
    { c.count() } noexcept -> std::same_as<std::size_t>;
};

/** Requires that an admitted collection provides callable indexed lookup
 *  c(index) and the contains(index) index-in-range membership test (Clojure
 *  contains? over vector/string indices). */
template <typename C>
concept IndexedCollection = CljonicCollection<C> && requires(const C& c, std::size_t i) {
    { c(i) } noexcept;
    { c.contains(i) } noexcept -> std::same_as<bool>;
};

/** Requires an admitted collection to expose a named lookup
 * domain, callable lookup, and matching membership predicate.
 *
 * The member-type reference lives in the requires-expression body, never its
 * parameter list, so the concept stays SFINAE-friendly for a type that lacks
 * `lookup_type` (REQ-DIAG-001): naming it in the parameter list makes
 * evaluation hard-error instead of yielding false, which would break
 * boundary-constrained free functions such as `get`. */
template <typename C>
concept LookupCollection = CljonicCollection<C> && requires(const C& c) {
    typename C::lookup_type;
    { c(std::declval<const typename C::lookup_type&>()) } noexcept;
    { c.contains(std::declval<const typename C::lookup_type&>()) } noexcept -> std::same_as<bool>;
};

/** Requires that an admitted collection provides immutable association and
 *  its key/value/capacity preflight operation over the complete association
 *  argument set.
 *
 *  The member-type references live in the requires-expression body, never its
 *  parameter list, so the concept stays SFINAE-friendly for a type that lacks
 *  `key_type`/`association_value_type` (REQ-DIAG-001): naming them in the
 *  parameter list makes evaluation hard-error instead of yielding false, which
 *  would break boundary-constrained free functions such as `assoc`. */
template <typename C>
concept AssociativeCollection = CljonicCollection<C> && requires(const C& c) {
    typename C::key_type;
    typename C::association_value_type;
    {
        c.can_assoc(std::declval<const typename C::key_type&>(),
                    std::declval<const typename C::association_value_type&>())
    } noexcept -> std::same_as<bool>;
    {
        c.assoc(std::declval<const typename C::key_type&>(), std::declval<const typename C::association_value_type&>())
    } noexcept -> std::same_as<C>;
};

/** Requires that an admitted collection provides immutable element insertion
 *  plus its matching capacity/element preflight operation. A `Conjable`
 *  collection is one of \ref Vector "Vector", \ref Set "Set", \ref Map "Map", \ref Queue "Queue", or \ref String "String".
 *
 *  The value-type reference lives in the requires-expression body, never its
 *  parameter list, so the concept stays SFINAE-friendly (REQ-DIAG-001). */
template <typename C>
concept ConjableCollection = CljonicCollection<C> && requires(const C& c) {
    typename C::value_type;
    { c.conj(std::declval<const typename C::value_type&>()) } noexcept -> std::same_as<C>;
    { c.can_conj(std::declval<const typename C::value_type&>()) } noexcept -> std::same_as<bool>;
};

/** Requires that an admitted producer provides non-throwing count() effective-size
 *  observation, returning std::size_t. count() for a producer is a conservative
 *  materialization maximum (saturated at the synthesis cap), not necessarily the
 *  true unsaturated span. */
template <typename C>
concept SequenceableProducer = CljonicProducer<C> && requires(const C& c) {
    { c.count() } noexcept -> std::same_as<std::size_t>;
};

/** Requires that an admitted producer provides non-throwing positional value access
 *  and a matching contains(i) predicate over the same bounded index domain.
 *
 *  A contains(i) predicate alone reports only bounded-observation availability
 *  and does not make a producer Indexed. No currently supported producer
 *  provides positional value retrieval. */
template <typename C>
concept IndexedProducer = CljonicProducer<C> && requires(const C& c, std::size_t i) {
    { c(i) } noexcept;
    { c.contains(i) } noexcept -> std::same_as<bool>;
};

/** The named element-domain rule for \ref Range "Range" (REQ-DIAG-012): a
 *  `Range` element must be a signed integral type, because a `Range` describes a
 *  signed arithmetic sequence and its span arithmetic requires a signed element
 *  type.
 *
 *  An out-of-domain element type fails this concept, so the type-level gate
 *  stays soft and SFINAE-friendly rather than becoming ill-formed. */
template <typename T>
concept RangeElement = std::signed_integral<T>;

} // namespace concepts

namespace concepts_detail {

template <typename Count>
concept ProducerCount =
    IntegerIndexType<Count> &&
    (std::numeric_limits<std::remove_cvref_t<Count>>::digits <= std::numeric_limits<std::size_t>::digits);

template <ProducerCount Count>
[[nodiscard]] constexpr auto normalize_producer_count(Count count) noexcept -> std::size_t {
    return count <= 0 ? std::size_t{0} : static_cast<std::size_t>(count);
}

template <typename Count, typename Source>
concept CountedSourceArguments = ProducerCount<Count> && concepts::CljonicSource<Source> &&
                                 concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>>;

template <typename Source>
inline constexpr std::size_t SourceResultCapacity = [] constexpr {
    if constexpr (concepts::CljonicCollection<Source>) {
        constexpr auto capacity = Source::capacity();
        return capacity < CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                   ? capacity
                   : CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
    } else {
        return CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
    }
}();

template <typename Dest>
concept CountPreflightDestination =
    concepts::CljonicVector<Dest> || concepts::CljonicQueue<Dest> || concepts::CljonicString<Dest>;

template <typename Dest, typename Value>
[[nodiscard]] constexpr auto materialization_has_capacity(const Dest& destination, const Value& value) noexcept
    -> bool {
    if constexpr (concepts::CljonicString<Dest>) {
        return destination.count() < Dest::capacity();
    } else {
        return destination.can_conj(value);
    }
}

template <typename Dest, typename Source>
concept MaterializableSource =
    (concepts::CljonicVector<Dest> || concepts::CljonicSet<Dest> || concepts::CljonicMap<Dest> ||
     concepts::CljonicQueue<Dest> || concepts::CljonicString<Dest>) &&
    concepts::CljonicSource<Source> &&
    concepts::NothrowElementConstruction<typename Dest::value_type, std::ranges::range_reference_t<const Source>>;

// Guarded admission helpers for the REQ-DIAG-009 producer-factory diagnostics.
// Each derives the element type internally, so an argument outside the producer
// domain yields `false` rather than an ill-formed substitution; the negation is
// therefore usable as a diagnostic-fallback constraint.

/** Placeholder return type for producer-factory diagnostic fallbacks
 *  (REQ-DIAG-009): a rejected call never produces a value; the fallback exists
 *  only to emit the targeted static_assert. A concrete type keeps `auto`
 *  deduction well-formed so the static_assert is the sole diagnostic. */
struct RejectedProducerFactory {};

/** Guarded `repeatedly` admission: a copyable, nothrow-copy-constructible
 *  callable whose non-throwing zero-argument invocation produces a
 *  nothrow-storable element. */
template <typename Step>
concept ValidRepeatedlyStep =
    std::copy_constructible<std::decay_t<Step>> && std::is_nothrow_copy_constructible_v<std::decay_t<Step>> &&
    requires(std::decay_t<Step>& step) {
        { std::invoke(step) } noexcept;
        requires concepts::NothrowCollectionElement<std::invoke_result_t<std::decay_t<Step>&>>;
    };

/** Guarded `cycle` admission: a cljonic source whose element type is
 *  nothrow-storable. */
template <typename Source>
concept ValidCycleSource =
    concepts::CljonicSource<Source> && concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>>;

} // namespace concepts_detail

} // namespace cljonic
