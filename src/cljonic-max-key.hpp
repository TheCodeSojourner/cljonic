#pragma once

#include <cljonic-arithmetic.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-equal.hpp>

#include <functional>
#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace max_key_detail {

template <typename KeyFunction, typename Candidate>
concept MaxKeyUnary =
    requires(const KeyFunction& key, const Candidate& candidate) {
        { std::invoke(key, candidate) } noexcept;
    } &&
    concepts::SupportedIntegralScalar<std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(),
                                                                               std::declval<const Candidate&>()))>>;

template <typename KeyFunction, typename... Candidates>
concept MaxKeyCandidatePack =
    (sizeof...(Candidates) >= 1U) && (std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Candidates>> && ...) &&
    (std::is_nothrow_invocable_v<const KeyFunction&, const Candidates&> && ...) &&
    requires(const KeyFunction& key, const Candidates&... candidates) { ((void)std::invoke(key, candidates), ...); } &&
    (concepts::SupportedIntegralScalar<std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(),
                                                                                std::declval<const Candidates&>()))>> &&
     ...);

template <typename KeyFunction, typename Candidate, typename Key>
constexpr void update_max_key_selection(const KeyFunction& key, Candidate& selected, Key& selected_key,
                                        const Candidate& candidate) noexcept {
    const Key candidate_key{std::invoke(key, candidate)};
    if (candidate_key >= selected_key) {
        selected_key = candidate_key;
        selected = candidate;
    }
}

template <typename KeyFunction, typename First, typename Second>
concept MaxKeyBinary =
    MaxKeyCandidatePack<KeyFunction, First, Second> &&
    std::is_same_v<std::remove_cvref_t<First>, std::remove_cvref_t<Second>> &&
    arithmetic_detail::IntegerArithmeticPair<
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const First&>()))>,
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const Second&>()))>>;

template <typename KeyFunction, typename First, typename Second, typename Third, typename... Rest>
concept MaxKeyVariadic =
    MaxKeyCandidatePack<KeyFunction, First, Second, Third, Rest...> &&
    std::is_same_v<std::remove_cvref_t<First>, std::remove_cvref_t<Second>> &&
    std::is_same_v<std::remove_cvref_t<First>, std::remove_cvref_t<Third>> &&
    ((std::is_same_v<std::remove_cvref_t<First>, std::remove_cvref_t<Rest>>) && ...) &&
    std::is_same_v<
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const Second&>()))>,
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const First&>()))>> &&
    std::is_same_v<
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const Third&>()))>,
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const First&>()))>> &&
    ((std::is_same_v<std::remove_cvref_t<std::invoke_result_t<const KeyFunction&, const Rest&>>,
                     std::remove_cvref_t<std::invoke_result_t<const KeyFunction&, const First&>>>) &&
     ...);

} // namespace max_key_detail

/** \anchor MaxKey
 * The \b max_key free function returns the candidate with the greatest numeric key.
 *
 * Unary \c max_key(k, x) returns \c x. Binary and variadic calls invoke \c k for each candidate and return the exact
 * candidate associated with the greatest key. Comparison-equivalent keys select the last candidate.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(
       equal(max_key([](const auto value) noexcept { return value; }, 7), 7));
   static_assert(equal(
       max_key([](const auto value) noexcept { return rem(value, 5); }, 4, 9),
       9));

   const int runtime_value = 6;
   const auto result =
       max_key([](const int value) noexcept { return mult(value, 2); },
               runtime_value, 4);
   return equal(result, 6) ? 0 : 1;
 }
 ~~~~~
 */
template <typename KeyFunction, typename Candidate>
    requires max_key_detail::MaxKeyUnary<KeyFunction, Candidate>
[[nodiscard]] constexpr auto max_key(const KeyFunction& key, const Candidate& candidate) noexcept
    -> std::remove_cvref_t<Candidate> {
    (void)std::invoke(key, candidate);
    return candidate;
}

template <typename KeyFunction, typename Lhs, typename Rhs>
    requires max_key_detail::MaxKeyBinary<KeyFunction, Lhs, Rhs>
[[nodiscard]] constexpr auto max_key(const KeyFunction& key, const Lhs& lhs, const Rhs& rhs) noexcept
    -> std::remove_cvref_t<Lhs> {
    using LhsKey = std::remove_cvref_t<decltype(std::invoke(key, lhs))>;
    using RhsKey = std::remove_cvref_t<decltype(std::invoke(key, rhs))>;
    using Common = arithmetic_detail::arithmetic_pack_result_t<LhsKey, RhsKey>;
    const Common lhs_key{std::invoke(key, lhs)};
    const Common rhs_key{std::invoke(key, rhs)};
    if (rhs_key >= lhs_key) {
        return rhs;
    }
    return lhs;
}

template <typename KeyFunction, typename First, typename Second, typename Third, typename... Rest>
    requires max_key_detail::MaxKeyVariadic<KeyFunction, First, Second, Third, Rest...>
[[nodiscard]] constexpr auto max_key(const KeyFunction& key, const First& first, const Second& second,
                                     const Third& third, const Rest&... rest) noexcept -> std::remove_cvref_t<First> {
    using Key = std::remove_cvref_t<decltype(std::invoke(key, first))>;
    using Common = Key;
    Common selected_key{std::invoke(key, first)};
    std::remove_cvref_t<First> selected{first};
    max_key_detail::update_max_key_selection(key, selected, selected_key, second);
    max_key_detail::update_max_key_selection(key, selected, selected_key, third);
    (max_key_detail::update_max_key_selection(key, selected, selected_key, rest), ...);
    return selected;
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto max_key([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::max_key: requires a key function and at least one candidate.");
}

} // namespace cljonic::core
