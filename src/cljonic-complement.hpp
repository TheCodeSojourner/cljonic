#pragma once

#include <cljonic-concepts.hpp>

#include <functional>
#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace complement_detail {

template <typename Predicate>
struct ComplementCallable {
    Predicate predicate;

    constexpr explicit ComplementCallable(Predicate predicate_value) noexcept(
        std::is_nothrow_move_constructible_v<Predicate>)
        : predicate(std::move(predicate_value)) {
    }

    template <typename... Args>
        requires(std::is_invocable_v<const Predicate&, Args&&...> &&
                 std::is_convertible_v<std::invoke_result_t<const Predicate&, Args&&...>, bool>)
    [[nodiscard]] constexpr auto operator()(Args&&... args) const
        noexcept(std::is_nothrow_invocable_v<const Predicate&, Args&&...>) -> bool {
        return !static_cast<bool>(std::invoke(predicate, std::forward<Args>(args)...));
    }

    template <typename... Args>
        requires(!std::is_invocable_v<const Predicate&, Args&&...> ||
                 !std::is_convertible_v<std::invoke_result_t<const Predicate&, Args&&...>, bool>)
    constexpr auto operator()([[maybe_unused]] Args&&... args) const -> void {
        static_assert(concepts_detail::dependent_false<Predicate, Args...>,
                      "cljonic::complement: the predicate must accept the invocation arguments and return a "
                      "bool-convertible result.");
    }
};

} // namespace complement_detail

/** \anchor Complement
 * The \b complement higher-order function captures a predicate and returns a function.
 *
 * The returned function negates the predicate's bool result.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 constexpr auto positive_value = [](int value) noexcept { return value > 0; };

 int main() {
   constexpr auto is_not_positive = complement(positive_value);
   static_assert(is_not_positive(0));
   static_assert(!is_not_positive(3));

   constexpr auto is_in_range = [](int value, int low, int high) noexcept {
     return value >= low && value <= high;
   };
   constexpr auto is_out_of_range = complement(is_in_range);
   static_assert(is_out_of_range(12, 0, 10));
   static_assert(!is_out_of_range(7, 0, 10));

   constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
   constexpr auto odd_value = complement(even_value);
   constexpr auto callable_predicate = vector(true, false);
   constexpr auto complemented_lookup = complement(callable_predicate);
   static_assert(!complemented_lookup(0));
   static_assert(complemented_lookup(1));

   constexpr auto numbers = vector(1, 2, 3, 4);
   static_assert(odd_value(numbers(0)));
   static_assert(!odd_value(numbers(1)));
   static_assert(odd_value(numbers(2)));

   constexpr auto selected = hash_set<int, 4>(2, 4, 6);
   constexpr auto is_missing =
       complement([](const Set<int, 4> &values, int value) noexcept {
         return values(value) == value;
       });
   static_assert(is_missing(selected, 3));
   static_assert(!is_missing(selected, 4));

   constexpr auto observed = range(10, 13);
   constexpr auto is_not_three =
       complement([](std::size_t value) noexcept { return value == 3; });
   static_assert(!is_not_three(count(observed)));
   static_assert(is_not_three(count(take(2, observed))));

   const auto runtime_value = 5;
   const auto runtime_result = odd_value(runtime_value);
   const auto runtime_numbers =
       vector(runtime_value, runtime_value + 1, runtime_value + 2);
   const auto runtime_selected =
       hash_set<int, 4>(runtime_value, runtime_value + 2);
   const auto runtime_missing =
       complement([](const Set<int, 4> &values, int value) noexcept {
         return values(value) == value;
       });
   const auto runtime_observed = range(runtime_value, runtime_value + 4);

   return runtime_result && odd_value(runtime_numbers(0)) &&
                  !odd_value(runtime_numbers(1)) &&
                  runtime_missing(runtime_selected, runtime_value + 1) &&
                  !runtime_missing(runtime_selected, runtime_value) &&
                  count(runtime_observed) == 4
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Predicate>
    requires std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Predicate>>
[[nodiscard]] constexpr auto complement(Predicate&& predicate) noexcept(
    std::is_nothrow_constructible_v<complement_detail::ComplementCallable<std::remove_cvref_t<Predicate>>,
                                    std::remove_cvref_t<Predicate>>)
    -> complement_detail::ComplementCallable<std::remove_cvref_t<Predicate>> {
    using StoredPredicate = std::remove_cvref_t<Predicate>;
    return complement_detail::ComplementCallable<StoredPredicate>{
        static_cast<StoredPredicate>(std::forward<Predicate>(predicate)),
    };
}

template <typename Predicate>
    requires(!std::is_nothrow_copy_constructible_v<std::remove_cvref_t<Predicate>>)
constexpr auto complement([[maybe_unused]] Predicate&& predicate) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Predicate>,
                  "cljonic::complement: the predicate must be nothrow copy constructible.");
}

template <typename... Predicates>
    requires(sizeof...(Predicates) != 1U)
constexpr auto complement([[maybe_unused]] Predicates&&... predicates) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Predicates...>,
                  "cljonic::complement: expected exactly one predicate.");
}

} // namespace cljonic::core
