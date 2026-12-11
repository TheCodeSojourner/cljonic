#pragma once

#include <cljonic-concepts.hpp>
#include <cljonic-equal.hpp>

#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace fnil_detail {

template <typename ReplacementsTuple, typename Callable, std::size_t... Indices>
inline constexpr bool fnil_replacements_safe_for_callable_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<Callable>::known) {
        return true;
    } else {
        using Parameters = concepts_detail::CallableParameterTypes<Callable>;
        constexpr std::size_t parameter_count = std::tuple_size_v<Parameters>;
        constexpr std::size_t replacement_count = std::tuple_size_v<ReplacementsTuple>;
        if constexpr (replacement_count > parameter_count) {
            return false;
        } else {
            return (concepts::NothrowElementConstruction<
                        std::remove_cvref_t<std::tuple_element_t<Indices, Parameters>>,
                        std::remove_cvref_t<std::tuple_element_t<Indices, ReplacementsTuple>>> &&
                    ...);
        }
    }
}();

template <typename ReplacementsTuple, typename Callable>
inline constexpr bool fnil_replacements_safe_v = [] constexpr {
    return []<std::size_t... Indices>(std::index_sequence<Indices...>) constexpr {
        return fnil_replacements_safe_for_callable_v<ReplacementsTuple, Callable, Indices...>;
    }(std::make_index_sequence<std::tuple_size_v<ReplacementsTuple>>{});
}();

template <typename Parameter, typename Argument>
constexpr Parameter fnil_make_argument(Argument&& argument) noexcept {
    return static_cast<Parameter>(std::forward<Argument>(argument));
}

template <typename Parameter, typename Argument, typename Replacement>
constexpr Parameter fnil_make_patched_argument(Argument&& argument, const Replacement& replacement) noexcept(
    std::is_nothrow_constructible_v<Parameter, Replacement> && std::is_nothrow_constructible_v<Parameter, Argument>)
    requires concepts::NothrowStableEqualityComparable<std::remove_cvref_t<Parameter>>
{
    using StoredParameter = std::remove_cvref_t<Parameter>;
    if (equal(static_cast<const StoredParameter&>(argument), StoredParameter{})) {
        return static_cast<Parameter>(replacement);
    }
    return static_cast<Parameter>(std::forward<Argument>(argument));
}

template <typename Callable, typename Replacements, typename Arguments, std::size_t... Indices>
struct FnilKnownInvocationSafe
    : std::bool_constant<
          (std::tuple_size_v<Arguments> == std::tuple_size_v<concepts_detail::CallableParameterTypes<Callable>>) &&
          ((concepts::SafeImplicitConversion<
               std::remove_cvref_t<std::tuple_element_t<Indices, concepts_detail::CallableParameterTypes<Callable>>>,
               std::remove_cvref_t<std::tuple_element_t<Indices, Arguments>>>) &&
           ...) &&
          std::is_nothrow_invocable_v<const Callable&,
                                      std::remove_cvref_t<std::tuple_element_t<
                                          Indices, concepts_detail::CallableParameterTypes<Callable>>>...>> {};

template <typename Callable, typename Replacements, typename Arguments>
inline constexpr bool fnil_known_invocation_safe_v = [] constexpr {
    using Parameters = concepts_detail::CallableParameterTypes<Callable>;
    // NOLINTNEXTLINE(bugprone-branch-clone)
    if constexpr (!concepts_detail::CallableParameters<Callable>::known) {
        return false;
    } else if constexpr (std::tuple_size_v<Arguments> != std::tuple_size_v<Parameters>) {
        return false;
    } else {
        return []<std::size_t... Indices>(std::index_sequence<Indices...>) constexpr {
            return FnilKnownInvocationSafe<Callable, Replacements, Arguments, Indices...>::value;
        }(std::make_index_sequence<std::tuple_size_v<Arguments>>{});
    }
}();

template <typename Callable, typename Replacements, typename Arguments, std::size_t... Indices>
struct FnilUnknownInvocationSafe
    : std::bool_constant<((Indices < std::tuple_size_v<Replacements>
                               ? concepts::NothrowStableEqualityComparable<
                                     std::remove_cvref_t<std::tuple_element_t<Indices, Arguments>>>
                               : true) &&
                          ...) &&
                         std::is_nothrow_invocable_v<const Callable&, std::tuple_element_t<Indices, Arguments>...>> {};

template <typename Callable, typename Replacements, typename Arguments>
inline constexpr bool fnil_unknown_invocation_safe_v = [] constexpr {
    return []<std::size_t... Indices>(std::index_sequence<Indices...>) constexpr {
        return FnilUnknownInvocationSafe<Callable, Replacements, Arguments, Indices...>::value;
    }(std::make_index_sequence<std::tuple_size_v<Arguments>>{});
}();

template <typename Callable, typename Replacements>
struct FnilCallable {
    Callable function;
    Replacements replacements;

    constexpr explicit FnilCallable(Callable function_value, Replacements replacement_values) noexcept(
        std::is_nothrow_move_constructible_v<Callable> && std::is_nothrow_move_constructible_v<Replacements>)
        : function(std::move(function_value)), replacements(std::move(replacement_values)) {
        if constexpr (concepts_detail::CallableParameters<Callable>::known) {
            static_assert(std::tuple_size_v<Replacements> <=
                              std::tuple_size_v<concepts_detail::CallableParameterTypes<Callable>>,
                          "cljonic::fnil: replacement count exceeds the callable parameter count.");
        }
    }

    template <typename Arguments, std::size_t... Indices>
    // NOLINTNEXTLINE(readability-named-parameter,readability-redundant-lambda-parameter-list)
    constexpr decltype(auto) invoke_known(Arguments& arguments, std::index_sequence<Indices...> sequence) const {
        using Parameters = concepts_detail::CallableParameterTypes<Callable>;
        (void)sequence;
        // NOLINTNEXTLINE(readability-redundant-lambda-parameter-list)
        return std::invoke(function, [&]<std::size_t Index>() constexpr -> decltype(auto) {
            using Parameter = std::remove_cvref_t<std::tuple_element_t<Index, Parameters>>;
            if constexpr (Index < std::tuple_size_v<Replacements>) {
                return fnil_make_patched_argument<Parameter>(std::get<Index>(arguments), std::get<Index>(replacements));
            } else {
                return fnil_make_argument<Parameter>(std::get<Index>(arguments));
            }
        }.template operator()<Indices>()...);
    }

    template <typename Arguments, std::size_t... Indices>
    // NOLINTNEXTLINE(readability-named-parameter,readability-redundant-lambda-parameter-list)
    constexpr decltype(auto) invoke_unknown(Arguments& arguments, std::index_sequence<Indices...> sequence) const {
        (void)sequence;
        // NOLINTNEXTLINE(readability-redundant-lambda-parameter-list)
        return std::invoke(function, [&]<std::size_t Index>() constexpr -> decltype(auto) {
            if constexpr (Index < std::tuple_size_v<Replacements>) {
                using Argument = std::remove_cvref_t<std::tuple_element_t<Index, Arguments>>;
                if constexpr (concepts::NothrowStableEqualityComparable<Argument>) {
                    if (equal(std::get<Index>(arguments), Argument{})) {
                        return static_cast<Argument>(std::get<Index>(replacements));
                    }
                    return static_cast<Argument>(std::get<Index>(arguments));
                }
                return static_cast<Argument>(std::get<Index>(arguments));
            } else {
                return std::forward<std::tuple_element_t<Index, Arguments>>(std::get<Index>(arguments));
            }
        }.template operator()<Indices>()...);
    }

    template <typename... Args>
        requires(concepts_detail::CallableParameters<Callable>::known
                     ? fnil_known_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>
                     : fnil_unknown_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>)
    [[nodiscard]] constexpr decltype(auto) operator()(Args&&... args) const
        noexcept(concepts_detail::CallableParameters<Callable>::known
                     ? fnil_known_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>
                     : fnil_unknown_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>) {
        auto arguments = std::forward_as_tuple(std::forward<Args>(args)...);
        if constexpr (concepts_detail::CallableParameters<Callable>::known) {
            return invoke_known(arguments, std::make_index_sequence<sizeof...(Args)>{});
        } else {
            return invoke_unknown(arguments, std::make_index_sequence<sizeof...(Args)>{});
        }
    }

    template <typename... Args>
        requires(!(concepts_detail::CallableParameters<Callable>::known
                       ? fnil_known_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>
                       : fnil_unknown_invocation_safe_v<Callable, Replacements, std::tuple<Args&&...>>))
    constexpr auto operator()([[maybe_unused]] Args&&... args) const -> void {
        static_assert(concepts_detail::dependent_false<Callable, Args...>,
                      "cljonic::fnil: callable arguments must match the callable and patched types.");
    }
};

} // namespace fnil_detail

/** \anchor Fnil
 * The \b fnil higher-order function patches default-valued arguments and returns a function.
 *
 * With at least one replacement, \c fnil(f, x1, x2, ...) replaces the first matching default arguments when invoking
 * \c f. A patchable argument is compared with its typed default value. Non-default and unpatched arguments are
 * forwarded unchanged.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 constexpr int safe_sum(int left, int right) noexcept { return left + right; }

 int main() {
   constexpr auto sum_with_default = fnil(safe_sum, 10, 20);
   constexpr auto callable_lookup = vector(10, 20, 30);
   constexpr auto lookup_with_default = fnil(callable_lookup, 0);
   static_assert(equal(lookup_with_default(1), 20));
   static_assert(equal(sum_with_default(0, 0), 30));
   static_assert(equal(sum_with_default(3, 0), 23));
   static_assert(equal(sum_with_default(3, 4), 7));

   constexpr auto sum_one_default = fnil(safe_sum, 10);
   static_assert(equal(sum_one_default(0, 4), 14));

   const auto runtime_left = 0;
   const auto runtime_right = 4;
   const auto runtime_result = sum_one_default(runtime_left, runtime_right);
   return runtime_result == 14 ? 0 : 1;
 }
 ~~~~~
 */
template <typename Callable, typename... Replacements>
    requires(sizeof...(Replacements) >= 1U && std::is_nothrow_copy_constructible_v<std::decay_t<Callable>> &&
             (std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Replacements>> && ...))
[[nodiscard]] constexpr auto fnil(Callable&& callable, Replacements&&... replacements) noexcept(
    std::is_nothrow_move_constructible_v<std::decay_t<Callable>> &&
    (std::is_nothrow_move_constructible_v<std::remove_cvref_t<Replacements>> && ...))
    -> fnil_detail::FnilCallable<std::decay_t<Callable>, std::tuple<std::remove_cvref_t<Replacements>...>> {
    using CallableType = std::decay_t<Callable>;
    using ReplacementsTuple = std::tuple<std::remove_cvref_t<Replacements>...>;
    if constexpr (concepts_detail::CallableParameters<CallableType>::known) {
        static_assert(std::tuple_size_v<ReplacementsTuple> <=
                          std::tuple_size_v<concepts_detail::CallableParameterTypes<CallableType>>,
                      "cljonic::fnil: replacement count exceeds the callable parameter count.");
    }
    static_assert(fnil_detail::fnil_replacements_safe_v<ReplacementsTuple, CallableType>,
                  "cljonic::fnil: replacements must use exact types or safe conversions.");
    return fnil_detail::FnilCallable<CallableType, ReplacementsTuple>{
        static_cast<CallableType>(std::forward<Callable>(callable)),
        ReplacementsTuple{static_cast<std::remove_cvref_t<Replacements>>(std::forward<Replacements>(replacements))...},
    };
}

template <typename Callable>
constexpr auto fnil([[maybe_unused]] Callable&& callable) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Callable>, "cljonic::fnil: expected at least one replacement.");
}

template <typename Callable, typename... Replacements>
    requires(sizeof...(Replacements) >= 1U &&
             (!std::is_nothrow_copy_constructible_v<std::decay_t<Callable>> ||
              !(std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Replacements>> && ...)))
constexpr auto fnil([[maybe_unused]] Callable&& callable, [[maybe_unused]] Replacements&&... replacements) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<Callable, Replacements...>,
                  "cljonic::fnil: the callable and replacements must be nothrow copy constructible.");
}

} // namespace cljonic::core
