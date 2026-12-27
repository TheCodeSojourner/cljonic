#pragma once

#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

#include <cljonic-concepts.hpp>

namespace cljonic::core {

namespace juxt_detail {

template <typename Function, typename ArgsTuple, std::size_t... Indices>
struct JuxtFunctionParametersSafe
    : std::bool_constant<(std::tuple_size_v<ArgsTuple> ==
                          std::tuple_size_v<concepts_detail::CallableParameterTypes<Function>>) &&
                         ((concepts::SafeImplicitConversion<
                              std::tuple_element_t<Indices, concepts_detail::CallableParameterTypes<Function>>,
                              std::remove_cvref_t<std::tuple_element_t<Indices, ArgsTuple>>>) &&
                          ...)> {};

template <typename Function, typename ArgsTuple>
inline constexpr bool juxt_function_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<Function>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameterTypes<Function>;
        if constexpr (std::tuple_size_v<Params> != std::tuple_size_v<ArgsTuple>) {
            return false;
        } else {
            return []<std::size_t... Indices>(std::index_sequence<Indices...>) constexpr {
                return JuxtFunctionParametersSafe<Function, ArgsTuple, Indices...>::value;
            }(std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{});
        }
    }
}();

template <typename Tuple, std::size_t... Indices, typename... Args>
constexpr auto invoke_tuple(const Tuple& functions, std::index_sequence<Indices...> indices, Args&&... args)
    -> std::tuple<std::invoke_result_t<const std::tuple_element_t<Indices, Tuple>&, Args&&...>...> {
    (void)indices;
    return std::tuple<std::invoke_result_t<const std::tuple_element_t<Indices, Tuple>&, Args&&...>...>{
        std::invoke(std::get<Indices>(functions), std::forward<Args>(args)...)...};
}

template <typename... Functions>
struct JuxtCallable {
    static_assert(sizeof...(Functions) >= 1U);

    std::tuple<Functions...> functions;

    constexpr explicit JuxtCallable(Functions... function_values) noexcept(
        (std::is_nothrow_move_constructible_v<Functions> && ...))
        : functions(std::move(function_values)...) {
    }

    template <typename... Args>
        requires((std::is_invocable_v<const Functions&, Args&&...> && ...) &&
                 (std::is_nothrow_invocable_v<const Functions&, Args&&...> && ...) &&
                 (juxt_function_parameters_safe_v<Functions, std::tuple<Args&&...>> && ...))
    [[nodiscard]] constexpr auto operator()(Args&&... args) const noexcept
        -> decltype(invoke_tuple(functions, std::make_index_sequence<sizeof...(Functions)>{},
                                 std::forward<Args>(args)...)) {
        return invoke_tuple(functions, std::make_index_sequence<sizeof...(Functions)>{}, std::forward<Args>(args)...);
    }

    template <typename... Args>
        requires(!((std::is_invocable_v<const Functions&, Args&&...> && ...) &&
                   (std::is_nothrow_invocable_v<const Functions&, Args&&...> && ...) &&
                   (juxt_function_parameters_safe_v<Functions, std::tuple<Args&&...>> && ...)))
    constexpr auto operator()([[maybe_unused]] Args&&... args) const -> void {
        static_assert(concepts_detail::dependent_false<Functions..., Args...>,
                      "cljonic::juxt: functions must accept the common invocation arguments "
                      "and be invoked without throwing.");
    }
};

} // namespace juxt_detail

/** \anchor Juxt
 * The \b juxt higher-order function combines functions and returns a function.
 *
 * The returned function forwards the same arguments to every captured function from left to right and returns a tuple
 * containing each exact invocation result in the same left-to-right order.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto flags = vector(true, false);
  constexpr auto value_checks =
      juxt(flags, [](const auto value) noexcept { return value * 2; });

  constexpr auto results = value_checks(1);
  static_assert(!first(results));
  static_assert(equal(second(results), 2));

  // Every supplied function receives the complete argument list.
  constexpr auto pair_totals = juxt(
      [](const auto left, const auto right) noexcept { return left + right; },
      [](const auto left, const auto right) noexcept { return left > right; })(
      3, 4);
  static_assert(equal(first(pair_totals), 7));
  static_assert(!second(pair_totals));

  const auto runtime_value = 5;
  const auto [runtime_positive, runtime_doubled] =
      juxt([](const auto value) noexcept { return value > 0; },
           [](const auto value) noexcept { return value * 2; })(runtime_value);
  return (runtime_positive && equal(runtime_doubled, 10)) ? 0 : 1;
}
~~~~~
 */
template <typename... Functions>
    requires(sizeof...(Functions) >= 1U &&
             (std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Functions>> && ...))
[[nodiscard]] constexpr auto
juxt(Functions&&... functions) noexcept((std::is_nothrow_move_constructible_v<std::remove_cvref_t<Functions>> && ...))
    -> juxt_detail::JuxtCallable<std::remove_cvref_t<Functions>...> {
    using Callable = juxt_detail::JuxtCallable<std::remove_cvref_t<Functions>...>;
    return Callable(static_cast<std::remove_cvref_t<Functions>>(std::forward<Functions>(functions))...);
}

template <typename... Functions>
    requires(sizeof...(Functions) == 0U)
constexpr auto juxt() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Functions...>, "cljonic::juxt: expected at least one function.");
}

template <typename... Functions>
    requires(sizeof...(Functions) >= 1U &&
             !((std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Functions>> && ...)))
constexpr auto juxt([[maybe_unused]] Functions&&... functions) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Functions...>,
                  "cljonic::juxt: functions must be nothrow copy constructible.");
}

} // namespace cljonic::core
