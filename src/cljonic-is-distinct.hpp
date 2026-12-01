#pragma once

#include <cljonic-equal.hpp>

namespace cljonic::concepts_detail {

template <typename T>
concept IsDistinctDomainValue = EqualPairAdmissible<T, T> && !std::is_invocable_v<T>;

template <typename... Ts>
struct all_distinct_domain_values : std::true_type {};

template <typename First, typename... Rest>
struct all_distinct_domain_values<First, Rest...>
    : std::bool_constant<IsDistinctDomainValue<First> && all_distinct_domain_values<Rest...>::value> {};

template <typename... Ts>
inline constexpr bool all_distinct_domain_values_v = all_distinct_domain_values<Ts...>::value;

template <typename Lhs, typename Rhs>
[[nodiscard]] constexpr auto is_distinct_pair(const Lhs& lhs, const Rhs& rhs) noexcept -> bool {
    if constexpr (EqualPairAdmissible<Lhs, Rhs>) {
        return !cljonic::core::equal(lhs, rhs);
    } else {
        return true;
    }
}

template <typename Candidate, typename... Rest>
[[nodiscard]] constexpr auto distinct_from(const Candidate& candidate, const Rest&... rest) noexcept -> bool {
    return (... && is_distinct_pair(candidate, rest));
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor IsDistinct
 * The \b is_distinct free function reports whether no pair of its arguments compares equal.
 *
 * It is true for one admitted value. For two values, it uses the existing \ref Equal "equal" family and
 * safe-conversion rules. With more values, it checks every pair, including non-adjacent pairs, from left to right and
 * stops at the first equal pair.
 *
 * Supported operands use the stable-equality value domain. Heterogeneous admitted types are allowed: incompatible
 * pairs and pairs from different cljonic families are distinct. Floating-point values, standard-library ranges and
 * containers, arrays, pointers, callables, unsupported wrappers, and unavailable or throwing equality are rejected at
 * compile time. A user-defined class with non-throwing `operator==` owns the meaning of equality for its hidden
 * members.
 *
 * \b Examples
 *
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto v = vector(1, 2);
   constexpr auto r = range(1, 3);
   static_assert(is_distinct(1));
   static_assert(!is_distinct(1, 1));
   static_assert(!is_distinct(1, 2, 1));
   static_assert(!is_distinct(1, 1L));
   static_assert(is_distinct(1, v));
   static_assert(!is_distinct(v, r));

   constexpr auto nested_sets_a = vector(hash_set(1, 2), hash_set(3, 4));
   constexpr auto nested_sets_b = vector(hash_set(1, 2), hash_set(3, 5));
   constexpr auto nested_sets_c = vector(hash_set(1, 2), hash_set(3, 4));
   constexpr auto nested_strings = vector(string<3>("ab"), string<3>("cd"));
   static_assert(
       !is_distinct(nested_sets_a, nested_sets_c)); // nested Sets equal
   static_assert(
       is_distinct(nested_sets_a, nested_sets_b)); // nested Sets differ
   static_assert(!is_distinct(nested_sets_a, nested_sets_b,
                              nested_sets_c)); // non-adjacent repeat
   static_assert(is_distinct(nested_sets_a,
                             nested_strings)); // incompatible nested families

   const auto runtime_value = 1;
   const auto runtime_v = vector(runtime_value, runtime_value + 1);
   const auto runtime_nested_sets_a =
       vector(hash_set(runtime_value, runtime_value + 1), hash_set(3, 4));
   const auto runtime_nested_sets_b =
       vector(hash_set(runtime_value, runtime_value + 1), hash_set(3, 5));
   const auto runtime_nested_sets_c =
       vector(hash_set(runtime_value, runtime_value + 1), hash_set(3, 4));
   const auto runtime_strings = vector(string<3>("ab"), string<3>("cd"));
   const auto scalar_distinct =
       is_distinct(runtime_value, runtime_value + 1, runtime_v);
   const auto nested_distinct =
       !is_distinct(runtime_nested_sets_a, runtime_nested_sets_b,
                    runtime_nested_sets_c) &&
       is_distinct(runtime_nested_sets_a, runtime_strings);
   return scalar_distinct && nested_distinct ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts_detail::IsDistinctDomainValue<T>
[[nodiscard]] constexpr auto is_distinct([[maybe_unused]] const T& value) noexcept -> bool {
    return true;
}

template <typename Lhs, typename Rhs>
    requires concepts_detail::IsDistinctDomainValue<Lhs> && concepts_detail::IsDistinctDomainValue<Rhs>
[[nodiscard]] constexpr auto is_distinct(const Lhs& lhs, const Rhs& rhs) noexcept -> bool {
    return concepts_detail::is_distinct_pair(lhs, rhs);
}

template <typename First, typename Second, typename... Rest>
    requires((sizeof...(Rest) >= 1) && concepts_detail::all_distinct_domain_values_v<First, Second, Rest...>)
[[nodiscard]] constexpr auto is_distinct(const First& first, const Second& second, const Rest&... rest) noexcept
    -> bool {
    if (!concepts_detail::is_distinct_pair(first, second)) {
        return false;
    }
    if (!concepts_detail::distinct_from(first, rest...)) {
        return false;
    }
    return is_distinct(second, rest...);
}

template <typename T>
    requires(!concepts_detail::IsDistinctDomainValue<T>)
[[nodiscard]] constexpr auto is_distinct([[maybe_unused]] const T& value) -> bool {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::is_distinct: this argument is outside the cljonic stable-equality value domain.");
    return false;
}

template <typename Lhs, typename Rhs>
    requires std::is_invocable_v<Lhs> || std::is_invocable_v<Rhs>
[[nodiscard]] constexpr auto is_distinct([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs) -> bool {
    static_assert(concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::is_distinct: callable operands are outside the cljonic stable-equality value domain.");
    return false;
}

template <typename Lhs, typename Rhs>
    requires(!(concepts_detail::IsDistinctDomainValue<Lhs> && concepts_detail::IsDistinctDomainValue<Rhs>) &&
             (!concepts_detail::all_distinct_domain_values_v<Lhs, Rhs>) && !std::is_invocable_v<Lhs> &&
             !std::is_invocable_v<Rhs>)
[[nodiscard]] constexpr auto is_distinct([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs) -> bool {
    static_assert(concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::is_distinct: every argument must belong to the cljonic stable-equality value domain.");
    return false;
}

template <typename First, typename Second, typename... Rest>
    requires((sizeof...(Rest) >= 1) && !concepts_detail::all_distinct_domain_values_v<First, Second, Rest...>)
[[nodiscard]] constexpr auto is_distinct([[maybe_unused]] const First& first, [[maybe_unused]] const Second& second,
                                         [[maybe_unused]] const Rest&... rest) -> bool {
    static_assert(concepts_detail::dependent_false<First, Second>,
                  "cljonic::is_distinct: every argument must belong to the cljonic stable-equality value domain.");
    return false;
}

template <typename... Ts>
    requires(sizeof...(Ts) == 0)
[[nodiscard]] constexpr auto is_distinct() -> bool {
    static_assert(concepts_detail::dependent_false<int>, "cljonic::is_distinct: at least one argument is required.");
    return false;
}

} // namespace cljonic::core
