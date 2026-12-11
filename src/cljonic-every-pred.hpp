#pragma once

#include <cljonic-concepts.hpp>

#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace every_pred_detail {

template <typename Predicate, typename ArgsTuple, std::size_t... Indices>
struct EveryPredPredicateParametersSafe
    : std::bool_constant<(std::tuple_size_v<ArgsTuple> ==
                          std::tuple_size_v<concepts_detail::CallableParameterTypes<Predicate>>) &&
                         ((concepts::SafeImplicitConversion<
                              std::tuple_element_t<Indices, concepts_detail::CallableParameterTypes<Predicate>>,
                              std::remove_cvref_t<std::tuple_element_t<Indices, ArgsTuple>>>) &&
                          ...)> {};

template <typename Predicate, typename ArgsTuple>
inline constexpr bool every_pred_predicate_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<Predicate>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameterTypes<Predicate>;
        if constexpr (std::tuple_size_v<Params> != std::tuple_size_v<ArgsTuple>) {
            return false;
        } else {
            return []<std::size_t... Indices>(std::index_sequence<Indices...>) constexpr {
                return EveryPredPredicateParametersSafe<Predicate, ArgsTuple, Indices...>::value;
            }(std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{});
        }
    }
}();

template <typename Tuple, std::size_t Index, typename... Args>
constexpr auto invoke_remaining(const Tuple& predicates, Args&&... args) -> bool {
    constexpr std::size_t predicate_count = std::tuple_size_v<Tuple>;
    if constexpr (Index < predicate_count) {
        if (!static_cast<bool>(std::invoke(std::get<Index>(predicates), std::forward<Args>(args)...))) {
            return false;
        }
        return invoke_remaining<Tuple, Index + 1U>(predicates, std::forward<Args>(args)...);
    } else {
        return true;
    }
}

template <typename... Predicates>
struct EveryPredCallable {
    static_assert(sizeof...(Predicates) >= 1U);

    std::tuple<Predicates...> predicates;

    constexpr explicit EveryPredCallable(Predicates... predicate_values) noexcept(
        (std::is_nothrow_move_constructible_v<Predicates> && ...))
        : predicates(std::move(predicate_values)...) {
    }

    template <typename... Args>
        requires((std::is_invocable_v<const Predicates&, Args&&...> && ...) &&
                 (std::is_same_v<std::invoke_result_t<const Predicates&, Args&&...>, bool> && ...) &&
                 (std::is_nothrow_invocable_v<const Predicates&, Args&&...> && ...) &&
                 (every_pred_predicate_parameters_safe_v<Predicates, std::tuple<Args&&...>> && ...))
    [[nodiscard]] constexpr auto operator()(Args&&... args) const
        noexcept(((std::is_nothrow_invocable_v<const Predicates&, Args&&...>) && ...)) -> bool {
        return invoke_remaining<std::tuple<Predicates...>, 0U>(predicates, std::forward<Args>(args)...);
    }

    template <typename... Args>
        requires(!((std::is_invocable_v<const Predicates&, Args&&...> && ...) &&
                   (std::is_same_v<std::invoke_result_t<const Predicates&, Args&&...>, bool> && ...) &&
                   (std::is_nothrow_invocable_v<const Predicates&, Args&&...> && ...) &&
                   (every_pred_predicate_parameters_safe_v<Predicates, std::tuple<Args&&...>> && ...)))
    constexpr auto operator()([[maybe_unused]] Args&&... args) const -> void {
        static_assert(concepts_detail::dependent_false<Predicates..., Args...>,
                      "cljonic::every_pred: predicates must accept the common invocation arguments "
                      "and return exactly bool.");
    }
};

} // namespace every_pred_detail

/** \anchor EveryPred
 * The \b every_pred higher-order function combines predicates and returns a function.
 *
 * The returned function forwards the same invocation arguments to each predicate from left to right and returns \c
 * true only when every predicate returns \c true. It stops after the first predicate that returns \c false.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
 constexpr auto positive_value = [](int value) noexcept { return value > 0; };
 constexpr auto in_range = [](int low, int high, int value) noexcept {
   return low <= value && value <= high;
 };
 constexpr auto ternary_positive_value = [](int, int, int value) noexcept {
   return value > 0;
 };

 int main() {
   // constexpr construction and invocation are optional, not required.
   constexpr auto positive_even = every_pred(positive_value, even_value);
   static_assert(positive_even(4));
   static_assert(!positive_even(3));

   constexpr auto callable_predicate = vector(true, false);
   constexpr auto callable_combination = every_pred(callable_predicate);
   static_assert(callable_combination(0));
   static_assert(!callable_combination(1));

   // Every predicate receives the same complete invocation argument list.
   constexpr auto positive_and_in_range =
       every_pred(ternary_positive_value, in_range);
   static_assert(positive_and_in_range(1, 10, 5));
   static_assert(!positive_and_in_range(1, 10, -1));

   // Predicates run left to right and stop after the first false result.
   constexpr auto positive_short_circuit =
       every_pred([](int value) noexcept { return value > 0; },
                  [](int) noexcept { return false; });
   static_assert(!positive_short_circuit(-1));
   static_assert(!positive_short_circuit(1));

   // Runtime construction is valid too.
   const auto runtime_positive = [](int value) noexcept { return value > 0; };
   const auto runtime_even = [](int value) noexcept { return value % 2 == 0; };
   const auto runtime_positive_even = every_pred(runtime_positive, runtime_even);
   const bool runtime_passed =
       runtime_positive_even(4) && !runtime_positive_even(3);

   return runtime_passed ? 0 : 1;
 }
 ~~~~~
 */
template <typename... Predicates>
    requires(sizeof...(Predicates) >= 1U &&
             (std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Predicates>> && ...))
[[nodiscard]] constexpr auto every_pred(Predicates&&... predicates) noexcept(
    (std::is_nothrow_move_constructible_v<std::remove_cvref_t<Predicates>> && ...))
    -> every_pred_detail::EveryPredCallable<std::remove_cvref_t<Predicates>...> {
    using Callable = every_pred_detail::EveryPredCallable<std::remove_cvref_t<Predicates>...>;
    return Callable(static_cast<std::remove_cvref_t<Predicates>>(std::forward<Predicates>(predicates))...);
}

template <typename... Predicates>
    requires(sizeof...(Predicates) == 0U)
constexpr auto every_pred() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Predicates...>,
                  "cljonic::every_pred: expected at least one predicate.");
}

template <typename... Predicates>
    requires(sizeof...(Predicates) >= 1U &&
             !((std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Predicates>> && ...)))
constexpr auto every_pred([[maybe_unused]] Predicates&&... predicates) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Predicates...>,
                  "cljonic::every_pred: predicates must be nothrow copy constructible.");
}

} // namespace cljonic::core
