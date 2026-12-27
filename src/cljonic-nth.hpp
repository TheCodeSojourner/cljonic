#pragma once

#include <concepts>
#include <cstddef>
#include <ranges>
#include <tuple>
#include <type_traits>
#include <utility>

#include <cljonic-collection-variant.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

namespace nth_detail {

template <typename... Types>
struct type_list;

template <typename List, typename Type>
struct append_unique;

template <typename... Types, typename Type>
struct append_unique<type_list<Types...>, Type> {
    using type =
        std::conditional_t<(std::is_same_v<Type, Types> || ...), type_list<Types...>, type_list<Types..., Type>>;
};

template <typename List, typename... Types>
struct deduplicate;

template <typename List>
struct deduplicate<List> {
    using type = List;
};

template <typename List, typename Type, typename... Rest>
struct deduplicate<List, Type, Rest...> : deduplicate<typename append_unique<List, Type>::type, Rest...> {};

template <typename... Types>
using deduplicated_type_list = deduplicate<type_list<>, std::remove_cvref_t<Types>...>::type;

template <typename... Types>
struct tuple_variant_impl;

template <typename... Types>
struct tuple_variant_impl<type_list<Types...>> {
    using type = cljonic::Variant<Types...>;
};

template <typename... Types>
using tuple_variant = tuple_variant_impl<deduplicated_type_list<Types...>>::type;

template <typename Fallback, typename List>
struct safe_fallback_count_impl;

template <typename Fallback>
struct safe_fallback_count_impl<Fallback, type_list<>> : std::integral_constant<std::size_t, 0U> {};

template <typename Fallback, typename Type, typename... Types>
struct safe_fallback_count_impl<Fallback, type_list<Type, Types...>>
    : std::integral_constant<std::size_t, (concepts::SafeImplicitConversion<Type, Fallback> ? 1U : 0U) +
                                              safe_fallback_count_impl<Fallback, type_list<Types...>>::value> {};

template <typename Fallback, typename... Types>
inline constexpr std::size_t safe_fallback_count_v =
    safe_fallback_count_impl<Fallback, deduplicated_type_list<Types...>>::value;

template <typename Fallback, typename List>
struct unique_safe_fallback_alternative;

template <typename Fallback, typename Type, typename... Types>
struct unique_safe_fallback_alternative<Fallback, type_list<Type, Types...>> {
    using rest = unique_safe_fallback_alternative<Fallback, type_list<Types...>>::type;
    using type = std::conditional_t<concepts::SafeImplicitConversion<Type, Fallback>, Type, rest>;
};

template <typename Fallback>
struct unique_safe_fallback_alternative<Fallback, type_list<>> {
    using type = void;
};

template <typename Fallback, typename... Types>
using unique_safe_fallback_alternative_t =
    unique_safe_fallback_alternative<Fallback, deduplicated_type_list<Types...>>::type;

template <std::size_t Index, std::size_t Size, typename Tuple, typename Result>
constexpr auto tuple_at(const Tuple& tuple, const std::size_t normalized) noexcept -> Result {
    if constexpr (Index == Size) {
        return Result{}; // LCOV_EXCL_LINE defensive: tuple_lookup prechecks every normalized index
    } else if (normalized == Index) {
        using Member = std::remove_cvref_t<std::tuple_element_t<Index, Tuple>>;
        if constexpr (concepts_detail::variant_alternative_type_match<Member, Result>::value) {
            return Result{Member{std::get<Index>(tuple)}};
        } else {
            return Result{};
        }
    } else {
        return tuple_at<Index + 1, Size, Tuple, Result>(tuple, normalized);
    }
}

template <typename Tuple>
constexpr auto tuple_size_valid([[maybe_unused]] const Tuple& tuple) noexcept -> bool {
    return std::tuple_size_v<std::remove_cvref_t<Tuple>> > 0U;
}

template <typename T>
struct LookupResult {
    bool found;
    T value;
};

template <typename Index>
constexpr auto normalized_index(const Index index) noexcept -> LookupResult<std::size_t> {
    using I = std::remove_cvref_t<Index>;
    if constexpr (std::signed_integral<I>) {
        if (index < 0) {
            if consteval {
                __builtin_unreachable();
            }
            return LookupResult<std::size_t>{.found = false, .value = 0U};
        }
    }
    return LookupResult<std::size_t>{.found = true, .value = static_cast<std::size_t>(index)};
}

template <std::size_t Size>
constexpr auto compile_time_tuple_bound_check(const bool found, const std::size_t normalized) noexcept -> void {
    if consteval {
        if (!found) {
            __builtin_unreachable();
        }
        if (normalized >= Size) {
            __builtin_unreachable();
        }
    }
}

template <typename Tuple, typename Index, typename Result, std::size_t Size>
constexpr auto tuple_lookup(const Tuple& tuple, const Index index) noexcept -> Result {
    const auto normalized = normalized_index(index);
    compile_time_tuple_bound_check<Size>(normalized.found, normalized.value);
    if (!normalized.found) {
        return Result{};
    }
    if (normalized.value >= Size) {
        return Result{};
    }
    return tuple_at<0, Size, std::remove_cvref_t<Tuple>, Result>(tuple, normalized.value);
}

template <typename Tuple, typename Index, typename Result, typename Alternative, std::size_t Size>
constexpr auto tuple_lookup(const Tuple& tuple, const Index index, const Alternative& fallback) noexcept -> Result {
    const auto normalized = normalized_index(index);
    compile_time_tuple_bound_check<Size>(normalized.found, normalized.value);
    if (!normalized.found) {
        return Result{Alternative{fallback}};
    }
    if (normalized.value >= Size) {
        return Result{Alternative{fallback}};
    }
    return tuple_at<0, Size, std::remove_cvref_t<Tuple>, Result>(tuple, normalized.value);
}

template <typename Source>
using value_type = std::remove_cvref_t<std::ranges::range_value_t<const Source>>;

template <typename Source, typename Index>
concept Admissible = concepts_detail::ProducerCount<Index> && concepts::CljonicSource<Source> &&
                     concepts::NothrowCollectionElement<value_type<Source>>;

template <typename Source, typename Index, typename Fallback>
concept FallbackAdmissible =
    Admissible<Source, Index> && concepts::SafeImplicitConversion<value_type<Source>, Fallback>;

template <typename Source>
constexpr auto observe_at(const Source& source, const std::size_t normalized) noexcept
    -> LookupResult<value_type<Source>> {
    using T = value_type<Source>;
    auto current = std::ranges::begin(source);
    const auto end = std::ranges::end(source);
    for (std::size_t position = 0U; position < normalized && current != end; ++position, ++current) {
    }
    if (current == end) {                                     // LCOV_EXCL_LINE
        return LookupResult<T>{.found = false, .value = T{}}; // LCOV_EXCL_LINE
    }
    return LookupResult<T>{.found = true, .value = static_cast<T>(*current)};
}

template <typename Source>
constexpr auto at(const Source& source, const std::size_t normalized) noexcept -> LookupResult<value_type<Source>> {
    const auto count = source.count();
    if consteval {
        if (normalized >= count) {
            __builtin_unreachable();
        }
    }
    if (normalized >= count) {
        return LookupResult<value_type<Source>>{.found = false, .value = value_type<Source>{}};
    }
    return observe_at(source, normalized);
}

template <typename Source, typename Index>
constexpr auto lookup(const Source& source, const Index index) noexcept -> LookupResult<value_type<Source>> {
    const auto normalized = normalized_index(index);
    return normalized.found ? at(source, normalized.value)
                            : LookupResult<value_type<Source>>{.found = false, .value = value_type<Source>{}};
}

} // namespace nth_detail

/** \anchor Nth
 * The \b nth free function returns the element at a zero-based index in a cljonic collection or producer.
 *
 * The two-argument form returns the element type's default value for a negative or out-of-bounds index. The
 * three-argument form returns a supplied fallback. Compile-time-known invalid indexes produce a targeted diagnostic.
 * Map and Set traversal order is semantically unordered; Queue preserves FIFO order and String yields characters.
 * `std::tuple` and `std::pair` also support runtime zero-based indexing, returning a `Variant` over their normalized,
 * deduplicated member types. Empty tuples and out-of-range fixed-arity lookups are rejected or use Variant fallback
 * rules. Fixed-position `first` and `second` projection remains distinct.
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(10, 20, 30);
  constexpr auto text = string("ab");
  constexpr auto tuple_values =
      juxt([](int) noexcept -> int { return 42; },
           [](int) noexcept -> long { return 99L; })(0);
  static_assert(equal(nth(values, 1), 20));
  static_assert(equal(nth(text, 0), 'a'));
  static_assert(equal(get<0>(nth(tuple_values, 0)), 42));
  static_assert(equal(get<1>(nth(tuple_values, 1)), 99L));
  static_assert(present(try_nth(values, 1)));
  static_assert(!present(try_nth(values, 9)));
  static_assert(equal(deref(try_nth(values, 1)), 20));
  static_assert(equal(deref(try_nth(values, 9)), 0));

  const auto runtime_index = 2;
  const auto tuple_missing_index = 9;
  const auto runtime_source = range(10, 13);
  const auto runtime_result = nth(runtime_source, runtime_index);
  const auto fallback_result = nth(runtime_source, 9, -1);
  const auto tuple_fallback = nth(tuple_values, tuple_missing_index, 7L);
  return equal(runtime_result, 12) && equal(fallback_result, -1) &&
                 equal(get<1>(tuple_fallback), 7L)
             ? 0
             : 1;
}
~~~~~
 */
/** \anchor TryNth
 * The \b try_nth free function carries the candidate from \ref Nth "nth" and explicit presence together.
 *
 * A valid index produces the exact candidate with presence true. An invalid index produces the candidate default value
 * with presence false. `std::tuple` and `std::pair` candidates use the same normalized `Variant` result as `nth`;
 * present default-valued candidates remain present.
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(10, 20, 30);
  static_assert(present(try_nth(values, 1)));
  static_assert(equal(deref(try_nth(values, 1)), 20));
  static_assert(!present(try_nth(values, 9)));
  static_assert(equal(deref(try_nth(values, 9)), 0));

  const auto runtime_index = 1;
  const auto tuple_values = juxt([](int) noexcept -> int { return 42; },
                                 [](int) noexcept -> long { return 99L; })(0);
  const auto tuple_result = try_nth(tuple_values, runtime_index);
  return present(tuple_result) && holds<1>(deref(tuple_result)) &&
                 equal(get<1>(deref(tuple_result)), 99L)
             ? 0
             : 1;
}
~~~~~
 */
template <typename... Types, typename Index>
    requires(sizeof...(Types) >= 1) && (... && concepts::NothrowVariantAlternative<std::remove_cvref_t<Types>>) &&
            concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto nth(const std::tuple<Types...>& tuple, const Index index) noexcept
    -> nth_detail::tuple_variant<Types...> {
    using Result = nth_detail::tuple_variant<Types...>;
    return nth_detail::tuple_lookup<decltype(tuple), Index, Result, sizeof...(Types)>(tuple, index);
}

template <typename FirstType, typename SecondType, typename Index>
    requires concepts::NothrowVariantAlternative<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowVariantAlternative<std::remove_cvref_t<SecondType>> &&
             concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto nth(const std::pair<FirstType, SecondType>& pair, const Index index) noexcept
    -> nth_detail::tuple_variant<FirstType, SecondType> {
    using Result = nth_detail::tuple_variant<FirstType, SecondType>;
    return nth_detail::tuple_lookup<decltype(pair), Index, Result, 2U>(pair, index);
}

template <typename... Types, typename Index, typename Fallback>
    requires(sizeof...(Types) >= 1) && (... && concepts::NothrowVariantAlternative<std::remove_cvref_t<Types>>) &&
            concepts_detail::ProducerCount<Index> && (nth_detail::safe_fallback_count_v<Fallback, Types...> == 1U)
[[nodiscard]] constexpr auto nth(const std::tuple<Types...>& tuple, const Index index,
                                 const Fallback& fallback) noexcept -> nth_detail::tuple_variant<Types...> {
    using Result = nth_detail::tuple_variant<Types...>;
    using Alternative = nth_detail::unique_safe_fallback_alternative_t<Fallback, Types...>;
    return nth_detail::tuple_lookup<decltype(tuple), Index, Result, Alternative, sizeof...(Types)>(tuple, index,
                                                                                                   fallback);
}

template <typename FirstType, typename SecondType, typename Index, typename Fallback>
    requires concepts::NothrowVariantAlternative<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowVariantAlternative<std::remove_cvref_t<SecondType>> &&
             concepts_detail::ProducerCount<Index> &&
             (nth_detail::safe_fallback_count_v<Fallback, FirstType, SecondType> == 1U)
[[nodiscard]] constexpr auto nth(const std::pair<FirstType, SecondType>& pair, const Index index,
                                 const Fallback& fallback) noexcept
    -> nth_detail::tuple_variant<FirstType, SecondType> {
    using Result = nth_detail::tuple_variant<FirstType, SecondType>;
    using Alternative = nth_detail::unique_safe_fallback_alternative_t<Fallback, FirstType, SecondType>;
    return nth_detail::tuple_lookup<decltype(pair), Index, Result, Alternative, 2U>(pair, index, fallback);
}

template <typename Source, typename Index>
    requires nth_detail::Admissible<Source, Index>
[[nodiscard]] constexpr auto nth(const Source& source, const Index index) noexcept -> nth_detail::value_type<Source> {
    const auto result = nth_detail::lookup(source, index);
    return result.found ? result.value : nth_detail::value_type<Source>{};
}

template <typename Source, typename Index, typename Fallback>
    requires nth_detail::FallbackAdmissible<Source, Index, Fallback>
[[nodiscard]] constexpr auto nth(const Source& source, const Index index, const Fallback& fallback) noexcept
    -> nth_detail::value_type<Source> {
    const auto result = nth_detail::lookup(source, index);
    return result.found ? result.value : static_cast<nth_detail::value_type<Source>>(fallback);
}

template <typename Source, typename Index>
    requires(!nth_detail::Admissible<Source, Index>)
constexpr auto nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index>,
                  "cljonic::nth: expected a cljonic source and a non-boolean, non-character integral index.");
}

template <typename Source, typename Index, typename Fallback>
    requires(!nth_detail::FallbackAdmissible<Source, Index, Fallback>)
constexpr auto nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index,
                   [[maybe_unused]] const Fallback& fallback) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index, Fallback>,
                  "cljonic::nth: the fallback must safely convert to the source element type.");
}

/** \anchor HasNth
 * The \b has_nth free function reports whether \ref Nth "nth" can locate an admitted source position.
 *
 * It accepts cljonic sources plus `std::tuple` and `std::pair` values. Negative and out-of-range positions are absent.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 #include <tuple>
 #include <utility>
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto ranged = range(30, 36, 2);
   constexpr std::tuple tuple_values{40, 50L};
   constexpr std::pair pair_values{60, 70L};
   static_assert(has_nth(values, 1));
   static_assert(!has_nth(values, 9));
   static_assert(has_nth(ranged, 1));
   static_assert(has_nth(tuple_values, 1));
   static_assert(!has_nth(pair_values, 9));

   const auto runtime_values = vector(80, 90);
   const auto runtime_index = 1;
   const auto runtime_absent_index = 9;
   const auto runtime_collection = has_nth(runtime_values, runtime_index);
   const auto runtime_absent = has_nth(runtime_values, runtime_absent_index);
   const auto runtime_producer = range(100, 106, 3);
   return runtime_collection && !runtime_absent && has_nth(runtime_producer, 1)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename... Types, typename Index>
    requires(sizeof...(Types) >= 1U) && concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto has_nth([[maybe_unused]] const std::tuple<Types...>& tuple, const Index index) noexcept
    -> bool {
    const auto normalized = nth_detail::normalized_index(index);
    return normalized.found && normalized.value < sizeof...(Types);
}

template <typename FirstType, typename SecondType, typename Index>
    requires concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto has_nth([[maybe_unused]] const std::pair<FirstType, SecondType>& pair,
                                     const Index index) noexcept -> bool {
    const auto normalized = nth_detail::normalized_index(index);
    return normalized.found && normalized.value < 2U;
}

template <typename Source, typename Index>
    requires nth_detail::Admissible<Source, Index>
[[nodiscard]] constexpr auto has_nth(const Source& source, const Index index) noexcept -> bool {
    const auto normalized = nth_detail::normalized_index(index);
    return normalized.found && normalized.value < source.count();
}

template <typename Source, typename Index>
    requires(!nth_detail::Admissible<Source, Index>)
constexpr auto has_nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index>,
                  "cljonic::has_nth: expected a cljonic source or std::tuple/std::pair and a non-boolean, "
                  "non-character integral index.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto has_nth([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::has_nth: expected exactly a source and an integral index.");
}

template <typename... Types, typename Index>
    requires(sizeof...(Types) >= 1U) && (... && concepts::NothrowVariantAlternative<std::remove_cvref_t<Types>>) &&
            concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto try_nth(const std::tuple<Types...>& tuple, const Index index) noexcept
    -> TryResult<nth_detail::tuple_variant<Types...>> {
    using Result = nth_detail::tuple_variant<Types...>;
    const auto normalized = nth_detail::normalized_index(index);
    if (!normalized.found || normalized.value >= sizeof...(Types)) {
        return TryResult<Result>{Result{}, false};
    }
    const auto result = nth_detail::tuple_lookup<decltype(tuple), Index, Result, sizeof...(Types)>(tuple, index);
    return TryResult<Result>{result, true};
}

template <typename FirstType, typename SecondType, typename Index>
    requires concepts::NothrowVariantAlternative<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowVariantAlternative<std::remove_cvref_t<SecondType>> &&
             concepts_detail::ProducerCount<Index>
[[nodiscard]] constexpr auto try_nth(const std::pair<FirstType, SecondType>& pair, const Index index) noexcept
    -> TryResult<nth_detail::tuple_variant<FirstType, SecondType>> {
    using Result = nth_detail::tuple_variant<FirstType, SecondType>;
    const auto normalized = nth_detail::normalized_index(index);
    if (!normalized.found || normalized.value >= 2U) {
        return TryResult<Result>{Result{}, false};
    }
    const auto result = nth_detail::tuple_lookup<decltype(pair), Index, Result, 2U>(pair, index);
    return TryResult<Result>{result, true};
}

template <typename Source, typename Index>
    requires nth_detail::Admissible<Source, Index>
[[nodiscard]] constexpr auto try_nth(const Source& source, const Index index) noexcept
    -> TryResult<nth_detail::value_type<Source>> {
    using T = nth_detail::value_type<Source>;
    const auto normalized = nth_detail::normalized_index(index);
    if (!normalized.found || normalized.value >= source.count()) {
        return TryResult<T>{T{}, false};
    }
    const auto result = nth_detail::lookup(source, index);
    return TryResult<T>{result.value, result.found};
}

template <typename Source, typename Index>
    requires(!nth_detail::Admissible<Source, Index>)
constexpr auto try_nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index>,
                  "cljonic::try_nth: expected a cljonic source or std::tuple/std::pair and a non-boolean, "
                  "non-character integral index.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto try_nth([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::try_nth: expected exactly a source and an integral index.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U && sizeof...(Args) != 3U)
constexpr auto nth([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::nth: expected a cljonic source, an integral index, and an optional fallback.");
}

} // namespace cljonic::core
