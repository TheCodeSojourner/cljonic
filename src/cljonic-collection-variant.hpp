#pragma once

#include <cljonic-concepts.hpp>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <variant>

namespace cljonic {

namespace variant_detail {

// The converting constructor selects exactly one alternative by decayed type;
// zero or multiple matches leave the constructor non-viable, so an ambiguous or
// foreign argument is rejected at compile time rather than converting.
template <typename T, typename... Alternatives>
inline constexpr std::size_t matching_alternative_count_v =
    (std::size_t{0} + ... + (std::same_as<T, Alternatives> ? std::size_t{1} : std::size_t{0}));

// Alternative-strict equality within a single active index. Recursion is by
// index so only same-alternative comparisons are instantiated: a two-variant
// Recursive index dispatch instantiates only same-alternative comparisons.
template <std::size_t Index = 0, typename Variant>
[[nodiscard]] constexpr auto same_index_equal(const Variant& lhs, const Variant& rhs) noexcept -> bool {
    if constexpr (Index + 1 == std::variant_size_v<Variant>) {
        // Last alternative: the caller guarantees the active index matches.
        return std::get<Index>(lhs) == std::get<Index>(rhs);
    } else {
        if (lhs.index() == Index) {
            return std::get<Index>(lhs) == std::get<Index>(rhs);
        }
        return same_index_equal<Index + 1>(lhs, rhs);
    }
}

// Alternative-strict ordering within a single active index; mirrors
// same_index_equal so only same-alternative comparisons are instantiated.
template <std::size_t Index = 0, typename Variant>
[[nodiscard]] constexpr auto same_index_less(const Variant& lhs, const Variant& rhs) noexcept -> bool {
    if constexpr (Index + 1 == std::variant_size_v<Variant>) {
        // Last alternative: the caller guarantees the active index matches.
        return std::get<Index>(lhs) < std::get<Index>(rhs);
    } else {
        if (lhs.index() == Index) {
            return std::get<Index>(lhs) < std::get<Index>(rhs);
        }
        return same_index_less<Index + 1>(lhs, rhs);
    }
}

} // namespace variant_detail

namespace concepts_detail {

/** Internal tag (REQ-DIAG-012): selects the `Variant` diagnostic
 *  specialization. A `Variant`'s alternatives are never deducible from its
 *  constructor arguments, so any deduced `Variant` is a rejected deduction. */
struct VariantDomainViolation {};

/** The `Variant` class-template gate (REQ-DIAG-012): at least one storable
 *  alternative, or the internal diagnostic tag used only to redirect a rejected
 *  deduction. */
template <typename... Alternatives>
concept VariantClassArgument =
    (sizeof...(Alternatives) >= 1 && (concepts::NothrowVariantAlternative<Alternatives> && ...)) ||
    (sizeof...(Alternatives) == 1 && (std::same_as<std::remove_cvref_t<Alternatives>, VariantDomainViolation> && ...));

} // namespace concepts_detail

/** \anchor Variant
 * A Variant is the supported composite value in the cljonic value domain. It holds exactly one of several alternatives
 * and has no empty or valueless state.
 *
 * Every alternative must satisfy the non-throwing collection-storage requirements. A Variant is therefore a storable
 * value: it can be used wherever a collection accepts a storable value, such as a map value, vector element, or queue
 * element. Its alternatives can also be storable cljonic collections and producers, including nested combinations.
 *
 * Two values compare equal only when they hold the same alternative and that alternative's values compare equal
 * (alternative-strict equality). Values holding different alternatives always compare unequal.
 *
 * Equality is provided only when every alternative is comparable without throwing; otherwise `==` is not provided and
 * the value cannot be used in an equality position. A Variant may therefore be storable without being comparable,
 * exactly like a collection of floating-point numbers. When it is comparable, a Variant takes part in cljonic
 * equality: as an `equal` or `not_equal` operand, as a map key or set element, and as a stored member of a collection
 * or producer whose own equality is used. When it is not, all of those equality positions reject it.
 *
 * Use the lowercase \c variant factory to construct a Variant with its alternative types named explicitly. The factory
 * supports default construction and construction from one exact alternative type.
 *
 * \b Examples
 *
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   // Like other C++ types, a Variant type can be named with an ordinary alias.
   using MyVariant = cljonic::Variant<int, long>;

   // Default construction holds the first alternative at its default value; the
   // first alternative here is int, whose default value is 0.
   [[maybe_unused]] constexpr auto defaulted = variant<int, long>();

   // The factory selects the alternative matching the argument's decayed type;
   // an argument matching no alternative is rejected at compile time.
   [[maybe_unused]] constexpr auto as_int = variant<int, long>(1);
   [[maybe_unused]] constexpr auto as_long = variant<int, long>(1L);

   // Copy construction preserves the active alternative and its value.
   [[maybe_unused]] constexpr auto copied = as_int;

   // A Variant nests inside another Variant and is storable as a collection
   // element or a map key.
   [[maybe_unused]] constexpr auto nested = variant<MyVariant, char>(as_int);
   [[maybe_unused]] constexpr auto as_vector_element =
       vector(variant<int, long>(1), variant<int, long>(2L));
   [[maybe_unused]] constexpr auto as_set_element =
       hash_set(variant<int, long>(1));
   [[maybe_unused]] constexpr auto as_map_key = map_entry(as_int, 1);
   [[maybe_unused]] constexpr auto as_collection_alternative =
       variant<Vector<int, 2>, char>(vector(1, 2));
   [[maybe_unused]] constexpr auto as_producer_alternative =
       variant<Repeat<Vector<int, 2>>, char>(repeat(1, vector(1, 2)));

   const int runtime_value = 5;
   const auto runtime_variant = variant<int, long>(runtime_value);
   return equal(runtime_variant, variant<int, long>(runtime_value)) ? 0 : 1;
 }
 ~~~~~
 */
template <typename... Alternatives>
    requires concepts_detail::VariantClassArgument<Alternatives...>
class Variant {
  public:
    static constexpr std::size_t alternative_count = sizeof...(Alternatives);

    constexpr Variant() noexcept = default;

    template <typename T>
        requires(variant_detail::matching_alternative_count_v<std::remove_cvref_t<T>, Alternatives...> == 1)
    explicit constexpr Variant(const T& value) noexcept : storage_{value} {
    }

    /** Returns the zero-based index of the active alternative. */
    [[nodiscard]] constexpr auto index() const noexcept -> std::size_t {
        return storage_.index();
    }

    /** Reports whether the active alternative is \p T. */
    template <typename T>
    [[nodiscard]] constexpr auto holds() const noexcept -> bool {
        return std::holds_alternative<T>(storage_);
    }

    /** Reports whether active alternative index \p Index is active. */
    template <std::size_t Index>
    [[nodiscard]] constexpr auto holds() const noexcept -> bool {
        return storage_.index() == Index;
    }

    /** Returns the active value as the exact alternative type \p T. */
    template <typename T>
    [[nodiscard]] constexpr auto get() const noexcept -> T {
        return std::holds_alternative<T>(storage_) ? std::get<T>(storage_) : T{};
    }

    /** Returns the active value at compile-time alternative index \p Index. */
    template <std::size_t Index>
    [[nodiscard]] constexpr auto get() const noexcept
        -> std::variant_alternative_t<Index, std::variant<Alternatives...>> {
        using Alternative = std::variant_alternative_t<Index, std::variant<Alternatives...>>;
        return storage_.index() == Index ? std::get<Index>(storage_) : Alternative{};
    }

    /** Alternative-strict equality; provided only when every alternative is
     *  comparable without throwing. */
    [[nodiscard]] friend constexpr auto operator==(const Variant& lhs, const Variant& rhs) noexcept -> bool
        requires(concepts::ComparableVariantAlternative<Alternatives> && ...)
    {
        return (lhs.storage_.index() == rhs.storage_.index()) &&
               variant_detail::same_index_equal(lhs.storage_, rhs.storage_);
    }

    /** Alternative-strict ordering; provided only when every alternative is
     *  totally ordered. Alternatives are ordered by index first, then by value. */
    [[nodiscard]] friend constexpr auto operator<(const Variant& lhs, const Variant& rhs) noexcept -> bool
        requires(concepts::TotallyOrdered<Alternatives> && ...)
    {
        return (lhs.storage_.index() != rhs.storage_.index())
                   ? (lhs.storage_.index() < rhs.storage_.index())
                   : variant_detail::same_index_less(lhs.storage_, rhs.storage_);
    }
    [[nodiscard]] friend constexpr auto operator>(const Variant& lhs, const Variant& rhs) noexcept -> bool
        requires(concepts::TotallyOrdered<Alternatives> && ...)
    {
        return rhs < lhs;
    }

    [[nodiscard]] friend constexpr auto operator<=(const Variant& lhs, const Variant& rhs) noexcept -> bool
        requires(concepts::TotallyOrdered<Alternatives> && ...)
    {
        return !(rhs < lhs);
    }

    [[nodiscard]] friend constexpr auto operator>=(const Variant& lhs, const Variant& rhs) noexcept -> bool
        requires(concepts::TotallyOrdered<Alternatives> && ...)
    {
        return !(lhs < rhs);
    }

  private:
    std::variant<Alternatives...> storage_{};
};

namespace concepts_detail {

template <typename T, typename VariantType, typename = void>
struct variant_alternative_type_match : std::false_type {};

template <typename T, typename... Alternatives>
struct variant_alternative_type_match<T, Variant<Alternatives...>, void>
    : std::bool_constant<(std::same_as<std::remove_cvref_t<T>, Alternatives> || ...)> {};

} // namespace concepts_detail

} // namespace cljonic

namespace cljonic::core {

/** \anchor VariantFactory
 * Constructs a \ref Variant with its alternative types specified explicitly. The value form uses the same
 * exact-alternative selection rule as direct construction; it does not infer or expand the alternative list.
 */
template <typename... Alternatives>
[[nodiscard]] constexpr auto variant() noexcept -> Variant<Alternatives...> {
    return {};
}

template <typename... Alternatives, typename T>
    requires(variant_detail::matching_alternative_count_v<std::remove_cvref_t<T>, Alternatives...> == 1)
[[nodiscard]] constexpr auto variant(const T& value) noexcept -> Variant<Alternatives...> {
    return Variant<Alternatives...>{value};
}

/** \anchor IndexVariant
 * The \b index(variant) free function returns the zero-based index of a cljonic \ref Variant active alternative.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 #include <type_traits>
 using namespace cljonic;
 using namespace cljonic::core;

 using Number = Variant<int, long>;
 constexpr auto IntIndex = 0U;
 constexpr auto LongIndex = 1U;
 using IntAlternative = alternative<IntIndex, Number>;
 using LongAlternative = alternative<LongIndex, Number>;

 constexpr Number int_number{42};
 constexpr Number long_number{42L};

 int main() {
   static_assert(std::is_same_v<IntAlternative, int>);
   static_assert(std::is_same_v<LongAlternative, long>);
   static_assert(index(int_number) == IntIndex);
   static_assert(index(long_number) == LongIndex);
   static_assert(holds<IntIndex>(int_number));
   static_assert(holds<LongIndex>(long_number));
   static_assert(get<IntIndex>(int_number) == IntAlternative{42});
   static_assert(get<LongIndex>(long_number) == LongAlternative{42L});

   IntAlternative runtime_int_input = 7;
   LongAlternative runtime_long_input = 9L;
   const Number runtime_int_number{runtime_int_input};
   const Number runtime_long_number{runtime_long_input};
   const auto runtime_int_index = index(runtime_int_number);
   const auto runtime_long_index = index(runtime_long_number);
   const auto runtime_int_value = holds(runtime_int_index, runtime_int_number)
                                      ? get<IntIndex>(runtime_int_number)
                                      : IntAlternative{};
   const auto runtime_long_value = holds(runtime_long_index, runtime_long_number)
                                       ? get<LongIndex>(runtime_long_number)
                                       : LongAlternative{};

   return (runtime_int_index == IntIndex && runtime_long_index == LongIndex &&
           runtime_int_value == 7 && runtime_long_value == 9L)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename... Alternatives>
[[nodiscard]] constexpr auto index(const Variant<Alternatives...>& value) noexcept -> std::size_t {
    return value.index();
}

template <typename T>
constexpr auto index([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>, "cljonic::index: the argument must be a cljonic::Variant.");
}

/** \anchor HoldsVariant
 * The \b holds(variant) free-function family reports whether a cljonic \ref Variant alternative is active.
 *
 * Use \c holds<T>(variant) for an alternative selected by type, \c holds<I>(variant) for an alternative selected by a
 * compile-time index, and \c holds(i, variant) for an alternative selected by a runtime index.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto number = variant<int, long>(42L);

   static_assert(holds<long>(number));
   static_assert(!holds<int>(number));
   static_assert(holds<1>(number));

   const std::size_t runtime_index = 1U;
   const auto runtime_number = variant<int, long>(9L);
   return holds(runtime_index, runtime_number) ? 0 : 1;
 }
 ~~~~~
 */
template <typename T, typename... Alternatives>
    requires concepts_detail::variant_alternative_type_match<T, Variant<Alternatives...>>::value
[[nodiscard]] constexpr auto holds(const Variant<Alternatives...>& value) noexcept -> bool {
    return value.template holds<T>();
}

template <typename T, typename Variant>
constexpr auto holds([[maybe_unused]] const Variant& value) noexcept -> bool
    requires(!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>> ||
             !concepts_detail::variant_alternative_type_match<T, std::remove_cvref_t<Variant>>::value)
{
    if constexpr (!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>>) {
        static_assert(concepts_detail::dependent_false<Variant>,
                      "cljonic::holds: the second argument must be a cljonic::Variant.");
    } else {
        static_assert(concepts_detail::dependent_false<T, Variant>,
                      "cljonic::holds: T must name exactly one alternative of the cljonic::Variant.");
    }
    return false;
}

/** Reports whether a compile-time alternative index is active. */
template <std::size_t Index, typename... Alternatives>
    requires(Index < sizeof...(Alternatives))
[[nodiscard]] constexpr auto holds(const Variant<Alternatives...>& value) noexcept -> bool {
    return value.template holds<Index>();
}

template <std::size_t Index, typename Variant>
constexpr auto holds([[maybe_unused]] const Variant& value) noexcept -> bool
    requires(!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>>)
{
    static_assert(concepts_detail::dependent_false<Variant>,
                  "cljonic::holds: the second argument must be a cljonic::Variant.");
    return false;
}

template <std::size_t Index, typename... Alternatives>
constexpr auto holds([[maybe_unused]] const Variant<Alternatives...>& value) noexcept -> bool
    requires(Index >= sizeof...(Alternatives))
{
    static_assert(concepts_detail::dependent_false<Variant<Alternatives...>>,
                  "cljonic::holds: the compile-time alternative index is outside the cljonic::Variant.");
    return false;
}

/** Reports whether a runtime alternative index is active. */
template <typename... Alternatives>
[[nodiscard]] constexpr auto holds(std::size_t index, const Variant<Alternatives...>& value) noexcept -> bool {
    return index < sizeof...(Alternatives) && index == value.index();
}

/** \anchor GetVariant
 * The \b get(variant) free-function family accesses an active cljonic \ref Variant alternative. Use \c get<T>(variant)
 * for an alternative selected by type or \c get<I>(variant) for an alternative selected by a compile-time index.
 *
 * \c get<T>(variant) and \c get<I>(variant) return the selected alternative's default value when it is not active.
 * Supplying a fallback as the second argument returns that fallback instead. Use \ref Holds "holds" or \ref CanGet
 * "can_get" to distinguish the active alternative before access.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 using Number = Variant<int, long>;
 constexpr auto IntIndex = 0U;
 constexpr auto LongIndex = 1U;
 using IntAlternative = alternative<IntIndex, Number>;
 using LongAlternative = alternative<LongIndex, Number>;

 constexpr Number int_number{42};
 constexpr Number long_number{42L};

 int main() {
   static_assert(holds<LongAlternative>(long_number));
   static_assert(get<LongAlternative>(long_number) == LongAlternative{42L});
   static_assert(holds<LongIndex>(long_number));
   static_assert(get<LongIndex>(long_number) == LongAlternative{42L});

   static_assert(get<IntAlternative>(long_number) == IntAlternative{});
   static_assert(get<IntIndex>(long_number) == IntAlternative{});
   static_assert(get<IntAlternative>(long_number, IntAlternative{-1}) ==
                 IntAlternative{-1});
   static_assert(get<IntIndex>(long_number, IntAlternative{-1}) ==
                 IntAlternative{-1});

   const IntAlternative runtime_int_input = 7;
   const LongAlternative runtime_long_input = 9L;
   const Number runtime_int_number{runtime_int_input};
   const Number runtime_long_number{runtime_long_input};

   const auto runtime_int_value =
       get<IntIndex>(runtime_int_number, IntAlternative{-1});
   const auto runtime_long_value =
       get<LongIndex>(runtime_long_number, LongAlternative{-1L});

   return (runtime_int_value == 7 && runtime_long_value == 9L) ? 0 : 1;
 }
 ~~~~~
 */
/** Returns a Variant's active value as alternative type \p T. */
template <typename T, typename... Alternatives>
    requires concepts_detail::variant_alternative_type_match<T, Variant<Alternatives...>>::value
[[nodiscard]] constexpr auto get(const Variant<Alternatives...>& value) noexcept -> T {
    return value.template get<T>();
}

template <typename T, typename Variant>
constexpr auto get([[maybe_unused]] const Variant& value) noexcept -> void
    requires(!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>> ||
             !concepts_detail::variant_alternative_type_match<T, std::remove_cvref_t<Variant>>::value)
{
    if constexpr (!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>>) {
        static_assert(concepts_detail::dependent_false<Variant>,
                      "cljonic::get: the first argument must be a cljonic::Variant.");
    } else {
        static_assert(concepts_detail::dependent_false<T, Variant>,
                      "cljonic::get: T must name exactly one alternative of the cljonic::Variant.");
    }
}

/** Returns a Variant's active value as alternative type \p T or the supplied fallback. */
template <typename T, typename... Alternatives>
    requires concepts_detail::variant_alternative_type_match<T, Variant<Alternatives...>>::value
[[nodiscard]] constexpr auto get(const Variant<Alternatives...>& value, const T& fallback) noexcept -> T {
    return value.template holds<T>() ? value.template get<T>() : fallback;
}

/** Returns a Variant's active value at compile-time alternative index \p Index. */
template <std::size_t Index, typename... Alternatives>
    requires(Index < sizeof...(Alternatives))
[[nodiscard]] constexpr auto get(const Variant<Alternatives...>& value) noexcept
    -> std::variant_alternative_t<Index, std::variant<Alternatives...>> {
    return value.template get<Index>();
}

/** Returns a Variant's active value at compile-time index \p Index or the supplied fallback. */
template <std::size_t Index, typename... Alternatives>
    requires(Index < sizeof...(Alternatives))
[[nodiscard]] constexpr auto
get(const Variant<Alternatives...>& value,
    const std::variant_alternative_t<Index, std::variant<Alternatives...>>& fallback) noexcept
    -> std::variant_alternative_t<Index, std::variant<Alternatives...>> {
    return value.template holds<Index>() ? value.template get<Index>() : fallback;
}

template <std::size_t Index, typename... Alternatives>
constexpr auto get([[maybe_unused]] const Variant<Alternatives...>& value) noexcept -> void
    requires(Index >= sizeof...(Alternatives))
{
    static_assert(concepts_detail::dependent_false<Variant<Alternatives...>>,
                  "cljonic::get: the compile-time alternative index is outside the cljonic::Variant.");
}

template <std::size_t Index, typename T>
constexpr auto get([[maybe_unused]] const T& value) noexcept -> void
    requires(!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<T>>)
{
    static_assert(concepts_detail::dependent_false<T>, "cljonic::get: the first argument must be a cljonic::Variant.");
}

/** \anchor CanGetVariant
 * The \b can_get(variant) free-function family reports whether a cljonic \ref Variant alternative is active.
 *
 * Use \c can_get<T>(variant) for a type-selected alternative or \c can_get<I>(variant) for a
 * compile-time-index-selected alternative.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 using Number = Variant<int, long>;
 constexpr auto IntIndex = 0U;
 constexpr auto LongIndex = 1U;
 using IntAlternative = alternative<IntIndex, Number>;
 using LongAlternative = alternative<LongIndex, Number>;

 constexpr Number int_number{42};
 constexpr Number long_number{42L};

 int main() {
   static_assert(can_get<IntAlternative>(int_number));
   static_assert(can_get<IntIndex>(int_number));
   static_assert(!can_get<LongAlternative>(int_number));
   static_assert(!can_get<LongIndex>(int_number));

   static_assert(can_get<LongAlternative>(long_number));
   static_assert(can_get<LongIndex>(long_number));
   static_assert(!can_get<IntAlternative>(long_number));
   static_assert(!can_get<IntIndex>(long_number));

   const IntAlternative runtime_int_input = 7;
   const LongAlternative runtime_long_input = 9L;
   const Number runtime_int_number{runtime_int_input};
   const Number runtime_long_number{runtime_long_input};
   const auto runtime_int_index = index(runtime_int_number);
   const auto runtime_long_index = index(runtime_long_number);

   const auto int_available = can_get<IntAlternative>(runtime_int_number);
   const auto long_available = can_get<LongAlternative>(runtime_long_number);

   return (int_available && runtime_int_index == IntIndex && long_available &&
           runtime_long_index == LongIndex)
              ? 0
              : 1;
 }
 ~~~~~
 */
/** Reports whether alternative type \p T is active. */
template <typename T, typename... Alternatives>
    requires concepts_detail::variant_alternative_type_match<T, Variant<Alternatives...>>::value
[[nodiscard]] constexpr auto can_get(const Variant<Alternatives...>& value) noexcept -> bool {
    return value.template holds<T>();
}

template <typename T, typename Variant>
constexpr auto can_get([[maybe_unused]] const Variant& value) noexcept -> bool
    requires(!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>> ||
             !concepts_detail::variant_alternative_type_match<T, std::remove_cvref_t<Variant>>::value)
{
    if constexpr (!concepts_detail::is_cljonic_variant_v<std::remove_cvref_t<Variant>>) {
        static_assert(concepts_detail::dependent_false<Variant>,
                      "cljonic::can_get: the argument must be a cljonic::Variant.");
    } else {
        static_assert(concepts_detail::dependent_false<T, Variant>,
                      "cljonic::can_get: T must name exactly one alternative of the cljonic::Variant.");
    }
    return false;
}

/** Reports whether compile-time alternative index \p Index is active. */
template <std::size_t Index, typename... Alternatives>
    requires(Index < sizeof...(Alternatives))
[[nodiscard]] constexpr auto can_get(const Variant<Alternatives...>& value) noexcept -> bool {
    return value.template holds<Index>();
}

template <std::size_t Index, typename... Alternatives>
constexpr auto can_get([[maybe_unused]] const Variant<Alternatives...>& value) noexcept -> bool
    requires(Index >= sizeof...(Alternatives))
{
    static_assert(concepts_detail::dependent_false<Variant<Alternatives...>>,
                  "cljonic::can_get: the compile-time alternative index is outside the cljonic::Variant.");
    return false;
}

/** \anchor CountVariant
 * The \b count(variant) free-function family reports the number of alternatives declared by a cljonic \ref Variant
 * type. The type form \c count<T>() returns the compile-time alternative count.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   using Number = Variant<int, long>;

   constexpr auto number = variant<int, long>(42L);
   static_assert(count<Number>() == 2U);
   static_assert(index(number) == 1U);
   return count<Number>() == 2U ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
[[nodiscard]] constexpr auto count() noexcept
    requires(concepts_detail::is_cljonic_variant_v<T>)
{
    return T::alternative_count;
}

template <typename T>
constexpr auto count() noexcept
    requires(!concepts_detail::is_cljonic_variant_v<T>)
{
    static_assert(concepts_detail::dependent_false<T>, "cljonic::count: T must be a cljonic::Variant.");
}

/** \anchor AlternativeVariant
 * The \b alternative(variant) compile-time type query names the alternative type at a compile-time index in a cljonic
 * \ref Variant type.
 *
 * The index must be in range and the selected type must be a cljonic \ref Variant specialization.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 #include <type_traits>
 using namespace cljonic;
 using namespace cljonic::core;

 using Number = Variant<int, long>;
 constexpr auto IntIndex = 0U;
 constexpr auto LongIndex = 1U;
 using IntAlternative = alternative<IntIndex, Number>;
 using LongAlternative = alternative<LongIndex, Number>;

 constexpr Number int_number{42};
 constexpr Number long_number{42L};

 int main() {
   static_assert(std::is_same_v<IntAlternative, int>);
   static_assert(std::is_same_v<LongAlternative, long>);
   static_assert(index(int_number) == IntIndex);
   static_assert(index(long_number) == LongIndex);
   static_assert(holds<IntIndex>(int_number));
   static_assert(holds<LongIndex>(long_number));
   static_assert(get<IntIndex>(int_number) == IntAlternative{42});
   static_assert(get<LongIndex>(long_number) == LongAlternative{42L});

   IntAlternative runtime_int_input = 7;
   LongAlternative runtime_long_input = 9L;
   const Number runtime_int_number{runtime_int_input};
   const Number runtime_long_number{runtime_long_input};
   const auto runtime_int_index = index(runtime_int_number);
   const auto runtime_long_index = index(runtime_long_number);
   const auto runtime_int_value = holds(runtime_int_index, runtime_int_number)
                                      ? get<IntIndex>(runtime_int_number)
                                      : IntAlternative{};
   const auto runtime_long_value = holds(runtime_long_index, runtime_long_number)
                                       ? get<LongIndex>(runtime_long_number)
                                       : LongAlternative{};

   return (runtime_int_index == IntIndex && runtime_long_index == LongIndex &&
           runtime_int_value == 7 && runtime_long_value == 9L)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <std::size_t Index, typename T, typename = void>
struct alternative_impl {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::alternative: T must be a cljonic::Variant and Index must name an existing alternative.");
    using type = void;
};

template <std::size_t Index, typename... Alternatives>
struct alternative_impl<Index, Variant<Alternatives...>, std::enable_if_t<(Index < sizeof...(Alternatives))>> {
    using type = std::variant_alternative_t<Index, std::variant<Alternatives...>>;
};

template <std::size_t Index, typename T>
using alternative = alternative_impl<Index, T>::type;

} // namespace cljonic::core

namespace cljonic {

/** Diagnostic specialization (REQ-DIAG-012): selected by the redirecting
 *  deduction guide below. A `Variant`'s alternatives are never deducible from
 *  its constructor arguments, so every deduced `Variant` reaches this
 *  specialization, which turns the failed-deduction candidate list into one
 *  targeted message. */
template <>
class Variant<concepts_detail::VariantDomainViolation> {
  public:
    template <typename... Args>
    constexpr explicit Variant([[maybe_unused]] Args&&... args) noexcept {
        static_assert(concepts_detail::dependent_false<Args...>,
                      "cljonic::Variant: the alternative types cannot be deduced from this argument. Name the "
                      "alternatives explicitly, as in cljonic::Variant<int, long>{value}.");
    }
};

/** Redirecting deduction guide (REQ-DIAG-012). No admitted `Variant` deduction
 *  exists, so this guide can never affect a supported construction. */
template <typename T>
Variant(const T&) -> Variant<concepts_detail::VariantDomainViolation>;

} // namespace cljonic

namespace cljonic::concepts_detail {

// Nominal admission for the cljonic composite value type (REQ-CAP-011).
template <typename... Alternatives>
struct cljonic_variant_traits<cljonic::Variant<Alternatives...>> {
    static constexpr bool is_cljonic_variant = true;
};

// Recursive component analysis: a cljonic::Variant is a composite, so each
// walker recurses over its alternatives, mirroring the collection and producer
// headers. std::variant is never admitted, so no standard-library specialization
// exists.
template <typename... Alternatives>
struct contains_floating_point<cljonic::Variant<Alternatives...>>
    : std::bool_constant<(contains_floating_point_v<Alternatives> || ...)> {};

template <typename... Alternatives>
struct contains_callable<cljonic::Variant<Alternatives...>>
    : std::bool_constant<(contains_callable_v<Alternatives> || ...)> {};

template <typename... Alternatives>
struct contains_standard_range<cljonic::Variant<Alternatives...>>
    : std::bool_constant<(contains_standard_range_v<Alternatives> || ...)> {};

// Nominal walker coverage (REQ-NUM-019): Variant declares that the walkers reach
// every alternative.
template <typename... Alternatives>
struct walker_coverage<cljonic::Variant<Alternatives...>> {
    static constexpr bool declared = true;
};

} // namespace cljonic::concepts_detail
