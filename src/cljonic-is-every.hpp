#pragma once

#include <concepts>
#include <ranges>
#include <tuple>
#include <type_traits>

#include <cljonic-concepts.hpp>

namespace cljonic::core {

namespace is_every_detail {

template <typename Source>
concept IsEverySource = concepts::CljonicSource<Source>;

template <typename F, typename Source>
struct IsEveryPredicateParametersSafe : std::false_type {};

template <typename F, typename Source>
    requires(std::tuple_size_v<concepts_detail::CallableParameterTypes<F>> >= 1U)
struct IsEveryPredicateParametersSafe<F, Source>
    : std::bool_constant<
          concepts::SafeImplicitConversion<std::tuple_element_t<0U, concepts_detail::CallableParameterTypes<F>>,
                                           std::ranges::range_value_t<const Source>>> {};

template <typename F, typename Source>
inline constexpr bool is_every_predicate_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameterTypes<F>;
        if constexpr (std::tuple_size_v<Params> != 1U) {
            return false;
        } else {
            return IsEveryPredicateParametersSafe<F, Source>::value;
        }
    }
}();

template <typename F, typename Source>
concept IsEveryCallable =
    IsEverySource<Source> && std::copy_constructible<std::decay_t<F>> &&
    std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> && requires {
        requires std::same_as<
            std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>, bool>;
    } && is_every_predicate_parameters_safe_v<F, Source>;

template <typename F, typename Source>
constexpr auto diagnose_is_every_source() noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::is_every: expected a copy-constructible, pure, non-throwing predicate "
                  "followed by exactly one cljonic source.");
}

template <typename F, typename Source>
constexpr auto diagnose_is_every_callable() noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::is_every: predicate must accept the source element without narrowing "
                  "and return exactly bool with a nothrow invocation.");
}

template <typename... Args>
constexpr auto diagnose_is_every_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::is_every: expected exactly a predicate and one cljonic source.");
}

} // namespace is_every_detail

/** \anchor IsEvery
 * The \b is_every free function returns true when every observed source element makes the predicate return true. It
 * stops at the first false predicate result. Empty sources and sources with zero observable capacity return true.
 *
 * The predicate must be copy constructible without throwing, non-throwing when invoked, pure, and return exactly \c
 * bool. Callable \ref Map "Map", \ref Vector "Vector", \ref Set "Set", and \ref String "String" collections may also
 * serve as predicates.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(2, 4, 6);
  static_assert(is_every(is_even<int>, values));
  static_assert(
      !is_every([](const auto value) noexcept { return value > 4; }, values));
  static_assert(
      is_every([](const auto) noexcept { return true; }, Vector<int, 0>{}));

  constexpr auto flags = vector(true, true, false);
  static_assert(is_every(flags, vector(0, 1)));
  static_assert(!is_every(flags, vector(0, 2)));

  const int runtime_value = 6;
  const auto runtime_values = vector(2, runtime_value, 8);
  return is_every(is_even<int>, runtime_values) ? 0 : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires is_every_detail::IsEveryCallable<F, Source>
[[nodiscard]] constexpr auto is_every(const F& predicate, const Source& source) noexcept -> bool {
    for (const auto& element : source) {
        if (!predicate(element)) {
            return false;
        }
    }
    return true;
}

template <typename F, typename Source>
    requires is_every_detail::IsEverySource<Source> && (!is_every_detail::IsEveryCallable<F, Source>)
constexpr auto is_every([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    is_every_detail::diagnose_is_every_callable<F, Source>();
}

template <typename F, typename Source>
    requires(!is_every_detail::IsEverySource<Source>)
constexpr auto is_every([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    is_every_detail::diagnose_is_every_source<F, Source>();
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto is_every([[maybe_unused]] Args&&... args) noexcept -> void {
    is_every_detail::diagnose_is_every_arity<Args...>();
}

} // namespace cljonic::core
