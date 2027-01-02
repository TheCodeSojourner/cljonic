#pragma once

#include <cljonic-arithmetic.hpp>
#include <cljonic-concepts.hpp>

#include <functional>
#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace min_key_detail {

template <typename KeyFunction, typename Candidate>
concept MinKeyUnary =
    requires(const KeyFunction& key, const Candidate& candidate) {
        { std::invoke(key, candidate) } noexcept;
    } &&
    concepts::SupportedIntegralScalar<std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(),
                                                                               std::declval<const Candidate&>()))>>;

template <typename KeyFunction, typename... Candidates>
concept MinKeyCandidatePack =
    (sizeof...(Candidates) >= 1U) && (std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Candidates>> && ...) &&
    (std::is_nothrow_invocable_v<const KeyFunction&, const Candidates&> && ...) &&
    requires(const KeyFunction& key, const Candidates&... candidates) { ((void)std::invoke(key, candidates), ...); } &&
    (concepts::SupportedIntegralScalar<std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(),
                                                                                std::declval<const Candidates&>()))>> &&
     ...);

template <typename KeyFunction, typename Candidate, typename Key>
constexpr void update_min_key_selection(const KeyFunction& key, Candidate& selected, Key& selected_key,
                                        const Candidate& candidate) noexcept {
    const Key candidate_key{std::invoke(key, candidate)};
    if (candidate_key <= selected_key) {
        selected_key = candidate_key;
        selected = candidate;
    }
}

template <typename KeyFunction, typename First, typename Second>
concept MinKeyBinary =
    MinKeyCandidatePack<KeyFunction, First, Second> &&
    std::is_same_v<std::remove_cvref_t<First>, std::remove_cvref_t<Second>> &&
    arithmetic_detail::IntegerArithmeticPair<
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const First&>()))>,
        std::remove_cvref_t<decltype(std::invoke(std::declval<const KeyFunction&>(), std::declval<const Second&>()))>>;

template <typename KeyFunction, typename First, typename Second, typename Third, typename... Rest>
concept MinKeyVariadic =
    MinKeyCandidatePack<KeyFunction, First, Second, Third, Rest...> &&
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

} // namespace min_key_detail

/** \anchor MinKey
 * The \b min_key free function returns the candidate with the least numeric key.
 *
 * Unary \c min_key(k, x) returns \c x. Binary and variadic calls invoke \c k for each candidate and return the exact
 * candidate associated with the least key. Comparison-equivalent keys select the last candidate.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(
       equal(min_key([](const auto value) noexcept { return value; }, 7), 7));
   static_assert(equal(
       min_key([](const auto value) noexcept { return rem(value, 5); }, 4, 9),
       9));

   const int runtime_value = 6;
   const auto result =
       min_key([](const int value) noexcept { return mult(value, 2); },
               runtime_value, 4);
   return equal(result, 4) ? 0 : 1;
 }
 ~~~~~
 */
template <typename KeyFunction, typename Candidate>
    requires min_key_detail::MinKeyUnary<KeyFunction, Candidate>
[[nodiscard]] constexpr auto min_key(const KeyFunction& key, const Candidate& candidate) noexcept
    -> std::remove_cvref_t<Candidate> {
    (void)std::invoke(key, candidate);
    return candidate;
}

template <typename KeyFunction, typename Candidate>
    requires(!min_key_detail::MinKeyUnary<KeyFunction, Candidate>)
constexpr auto min_key([[maybe_unused]] const KeyFunction& key, [[maybe_unused]] const Candidate& candidate) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<KeyFunction, Candidate>,
                  "cljonic::min_key: key function must be nothrow invocable and return an admitted numeric key for one "
                  "candidate.");
}

template <typename KeyFunction, typename Lhs, typename Rhs>
    requires min_key_detail::MinKeyBinary<KeyFunction, Lhs, Rhs>
[[nodiscard]] constexpr auto min_key(const KeyFunction& key, const Lhs& lhs, const Rhs& rhs) noexcept
    -> std::remove_cvref_t<Lhs> {
    using LhsKey = std::remove_cvref_t<decltype(std::invoke(key, lhs))>;
    using RhsKey = std::remove_cvref_t<decltype(std::invoke(key, rhs))>;
    using Common = arithmetic_detail::arithmetic_pack_result_t<LhsKey, RhsKey>;
    const Common lhs_key{std::invoke(key, lhs)};
    const Common rhs_key{std::invoke(key, rhs)};
    if (rhs_key <= lhs_key) {
        return rhs;
    }
    return lhs;
}

template <typename KeyFunction, typename Lhs, typename Rhs>
    requires(!min_key_detail::MinKeyBinary<KeyFunction, Lhs, Rhs>)
constexpr auto min_key([[maybe_unused]] const KeyFunction& key, [[maybe_unused]] const Lhs& lhs,
                       [[maybe_unused]] const Rhs& rhs) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<KeyFunction, Lhs, Rhs>,
        "cljonic::min_key: key function or candidate mismatch: use a nothrow key function with admitted numeric "
        "key results and matching candidate types.");
}

template <typename KeyFunction, typename First, typename Second, typename Third, typename... Rest>
    requires min_key_detail::MinKeyVariadic<KeyFunction, First, Second, Third, Rest...>
[[nodiscard]] constexpr auto min_key(const KeyFunction& key, const First& first, const Second& second,
                                     const Third& third, const Rest&... rest) noexcept -> std::remove_cvref_t<First> {
    using Key = std::remove_cvref_t<decltype(std::invoke(key, first))>;
    using Common = Key;
    Common selected_key{std::invoke(key, first)};
    std::remove_cvref_t<First> selected{first};
    min_key_detail::update_min_key_selection(key, selected, selected_key, second);
    min_key_detail::update_min_key_selection(key, selected, selected_key, third);
    (min_key_detail::update_min_key_selection(key, selected, selected_key, rest), ...);
    return selected;
}

template <typename KeyFunction, typename First, typename Second, typename Third, typename... Rest>
    requires(!min_key_detail::MinKeyVariadic<KeyFunction, First, Second, Third, Rest...>)
constexpr auto min_key([[maybe_unused]] const KeyFunction& key, [[maybe_unused]] const First& first,
                       [[maybe_unused]] const Second& second, [[maybe_unused]] const Third& third,
                       [[maybe_unused]] const Rest&... rest) noexcept -> void {
    static_assert(concepts_detail::dependent_false<KeyFunction, First, Second, Third, Rest...>,
                  "cljonic::min_key: key function or candidate mismatch: use a nothrow key function with admitted "
                  "numeric key results and matching candidate types.");
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto min_key([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::min_key: requires a key function and at least one candidate.");
}

} // namespace cljonic::core
