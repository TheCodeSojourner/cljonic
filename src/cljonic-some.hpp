#pragma once

#include <concepts>
#include <ranges>
#include <tuple>
#include <type_traits>

#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

namespace some_detail {

template <typename Source>
concept SomeSource = concepts::CljonicSource<Source> &&
                     (concepts::CljonicVector<Source> || concepts::CljonicMap<Source> || concepts::CljonicSet<Source> ||
                      concepts::CljonicQueue<Source> || concepts::CljonicString<Source> ||
                      (concepts::CljonicProducer<Source> &&
                       (concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::range ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::repeat ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::cycle ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::iterate ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::repeatedly ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::take_while ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::drop_while ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::dedupe ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::distinct ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::flatten ||
                        concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::map)));

template <typename F, typename Source>
struct SomePredicateParametersSafe : std::false_type {};

template <typename F, typename Source>
    requires(std::tuple_size_v<concepts_detail::CallableParameterTypes<F>> >= 1U)
struct SomePredicateParametersSafe<F, Source>
    : std::bool_constant<
          concepts::SafeImplicitConversion<std::tuple_element_t<0U, concepts_detail::CallableParameterTypes<F>>,
                                           std::ranges::range_value_t<const Source>>> {};

template <typename F, typename Source>
inline constexpr bool some_predicate_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameterTypes<F>;
        if constexpr (std::tuple_size_v<Params> != 1U) {
            return false;
        } else {
            return SomePredicateParametersSafe<F, Source>::value;
        }
    }
}();

template <typename F, typename Source>
concept SomeResultAdmitted =
    concepts::NothrowCollectionElement<std::remove_cvref_t<
        std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>> &&
        requires(
            const std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>& result) {
            { result.count() } noexcept -> std::convertible_to<std::size_t>;
        } ||
    requires(const std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>& result) {
        { static_cast<bool>(result) } noexcept;
    };

template <typename F, typename Source>
concept SomeCallable =
    SomeSource<Source> && std::copy_constructible<std::decay_t<F>> &&
    std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> &&
    requires { typename std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>; } &&
    SomeResultAdmitted<F, Source> && some_predicate_parameters_safe_v<F, Source>;

template <typename T>
    requires requires(const T& value) {
        { value.count() } noexcept -> std::convertible_to<std::size_t>;
    }
[[nodiscard]] constexpr auto logical_true(const T& result) noexcept -> bool {
    return result.count() != 0U;
}

template <typename T>
    requires(!requires(const T& value) { value.count(); })
[[nodiscard]] constexpr auto logical_true(const T& result) noexcept -> bool {
    return static_cast<bool>(result);
}

template <typename F, typename Source>
constexpr auto some_result_type() noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::some: predicate result must be storable without throwing and "
                  "have a nothrow logical-truth conversion.");
}

template <typename F, typename Source>
constexpr auto diagnose_some_source() noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::some: expected a copy-constructible, pure, non-throwing predicate "
                  "followed by exactly one cljonic source: a Vector, Map, Set, Queue, or String "
                  "collection, or an admitted Range, Repeat, Cycle, Iterate, Repeatedly, "
                  "TakeWhile, DropWhile, Dedupe, Distinct, or Flatten producer.");
}

template <typename... Args>
constexpr auto diagnose_some_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::some: expected exactly a predicate and one cljonic source.");
}

template <typename F, typename Source>
constexpr auto diagnose_has_some() noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::has_some: expected a copy-constructible, pure, non-throwing predicate "
                  "followed by exactly one cljonic source: a Vector, Map, Set, Queue, or String "
                  "collection, or an admitted Range, Repeat, Cycle, Iterate, Repeatedly, "
                  "TakeWhile, DropWhile, Dedupe, Distinct, or Flatten producer.");
}

template <typename... Args>
constexpr auto diagnose_has_some_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::has_some: expected exactly a predicate and one cljonic source.");
}

} // namespace some_detail

/** \anchor Some
 * The \b some free function invokes a predicate once for each observed source element until the predicate result is
 * logically true. It returns the first logical-true predicate result. If no result is logically true or the source is
 * empty, it returns the predicate-result type's default value.
 *
 * It accepts a \ref Vector "Vector", \ref Map "Map", \ref Set "Set", \ref Queue "Queue", or \ref String "String", or
 * an admitted \ref Range "Range", \ref Repeat "Repeat", \ref Cycle "Cycle", \ref Iterate "Iterate", \ref Repeatedly
 * "Repeatedly", \ref TakeWhile "TakeWhile", \ref DropWhile "DropWhile", \ref Dedupe "Dedupe", \ref Distinct
 * "Distinct", or \ref Flatten "Flatten" producer. Predicate results must be storable without throwing and have a
 * nothrow Boolean conversion. A callable \ref Map "Map", \ref Vector "Vector", \ref Set "Set", or \ref String "String"
 * collection can also be the predicate; it is invoked with each source element and returns lookup values or typed
 * defaults.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

using Str10 = String<10>;

int main() {
  constexpr auto even = [](const auto value) noexcept {
    return is_even(value) ? value : 0;
  };
  constexpr auto values = vector(1, 2, 3, 4);
  constexpr auto first_even = some(even, values);
  static_assert(equal(first_even, 2));

  constexpr auto none = some(
      [](const auto value) noexcept { return value > 10 ? value : 0; }, values);
  static_assert(equal(none, 0));

  constexpr auto number_names =
      hash_map(1, Str10{"One"}, 2, Str10{"Two"}, 6, Str10{"Six"});
  static_assert(equal(some(number_names, vector(5, 6, 7)), Str10{"Six"}));

  constexpr auto lookup_vector = vector(10, 20, 30);
  static_assert(equal(some(lookup_vector, vector(5, 1, 2)), 20));
  static_assert(has_some(lookup_vector, vector(5, 1, 2)));

  constexpr auto lookup_set = hash_set(10, 20, 30);
  static_assert(equal(some(lookup_set, vector(15, 20, 25)), 20));

  constexpr auto lookup_string = string("abc");
  static_assert(equal(some(lookup_string, vector(5, 1, 2)), 'b'));

  const auto runtime_values = vector(5, 6, 7);
  const int runtime_result = some(even, runtime_values);
  return equal(runtime_result, 6) &&
                 has_some([](const auto value) noexcept { return value > 6; },
                          runtime_values)
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires some_detail::SomeCallable<F, Source>
[[nodiscard]] constexpr auto some(const F& predicate, const Source& source) noexcept
    -> std::remove_cvref_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>> {
    using Result =
        std::remove_cvref_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>;
    for (const auto& element : source) {
        const auto result = static_cast<Result>(predicate(element));
        if (some_detail::logical_true(result)) {
            return result;
        }
    }
    return Result{};
}

template <typename F, typename Source>
    requires some_detail::SomeSource<Source> && (!some_detail::SomeCallable<F, Source>)
constexpr auto some([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    some_detail::diagnose_some_source<F, Source>();
}

template <typename F, typename Source>
    requires(!some_detail::SomeSource<Source>)
constexpr auto some([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    some_detail::diagnose_some_source<F, Source>();
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto some([[maybe_unused]] Args&&... args) noexcept -> void {
    some_detail::diagnose_some_arity<Args...>();
}

/** \anchor TrySome
 * The \b try_some free function returns the first logically true predicate result with explicit presence.
 *
 * Use \ref HasSome "has_some" as an independent presence preflight. A present default-valued result remains present.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3);
   constexpr auto present_result = try_some(
       [](int value) noexcept { return value == 2 ? value : 0; }, values);
   constexpr auto absent_result = try_some(
       [](int value) noexcept { return value > 10 ? value : 0; }, values);
   static_assert(present(present_result));
   static_assert(!present(absent_result));
   static_assert(deref(present_result) == 2);

   const auto runtime_value = 2;
   const auto runtime_values = vector(1, runtime_value, 3);
   const auto runtime_result = try_some(
       [runtime_value](int value) noexcept {
         return value == runtime_value ? value : 0;
       },
       runtime_values);
   return present(runtime_result) && deref(runtime_result) == runtime_value ? 0
                                                                            : 1;
 }
 ~~~~~
 */
template <typename F, typename Source>
    requires some_detail::SomeCallable<F, Source>
[[nodiscard]] constexpr auto try_some(const F& predicate, const Source& source) noexcept -> TryResult<
    std::remove_cvref_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>> {
    using T =
        std::remove_cvref_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>;
    for (const auto& element : source) {
        const auto result = static_cast<T>(predicate(element));
        if (some_detail::logical_true(result)) {
            return TryResult<T>{result, true};
        }
    }
    return TryResult<T>{T{}, false};
}

template <typename F, typename Source>
    requires(!some_detail::SomeCallable<F, Source>)
constexpr auto try_some([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::try_some: expected a predicate and exactly one cljonic source, "
                  "with a non-throwing predicate and storable predicate result.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto try_some([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::try_some: expected exactly a predicate and one cljonic source.");
}

/** \anchor HasSome
 * The \b has_some free function reports whether \ref Some "some" observes at least one logically true predicate
 * result. It uses the same predicate and source admission rules as \b some and short-circuits at the first match.
 * Callable \ref Map "Map", \ref Vector "Vector", \ref Set "Set", and \ref String "String" collections can be used
 * directly as predicates.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

using Str10 = String<10>;

int main() {
  constexpr auto even = [](const auto value) noexcept {
    return is_even(value) ? value : 0;
  };
  constexpr auto values = vector(1, 2, 3);
  static_assert(has_some(even, values));
  static_assert(!has_some(
      [](const auto value) noexcept { return value > 10 ? value : 0; },
      values));

  constexpr auto number_names =
      hash_map(1, Str10{"One"}, 2, Str10{"Two"}, 6, Str10{"Six"});
  static_assert(has_some(number_names, vector(5, 6, 7)));

  constexpr auto lookup_vector = vector(10, 20, 30);
  static_assert(has_some(lookup_vector, vector(5, 1, 2)));

  constexpr auto lookup_set = hash_set(10, 20, 30);
  static_assert(has_some(lookup_set, vector(15, 20, 25)));

  constexpr auto lookup_string = string("abc");
  static_assert(has_some(lookup_string, vector(5, 1, 2)));

  return has_some([](const auto) noexcept { return true; }, Vector<int, 0>{})
             ? 1
             : 0;
}
~~~~~
 */
template <typename F, typename Source>
    requires some_detail::SomeCallable<F, Source>
[[nodiscard]] constexpr auto has_some(const F& predicate, const Source& source) noexcept -> bool {
    for (const auto& element : source) {
        const auto result = predicate(element);
        if (some_detail::logical_true(result)) {
            return true;
        }
    }
    return false;
}

template <typename F, typename Source>
    requires some_detail::SomeSource<Source> && (!some_detail::SomeCallable<F, Source>)
constexpr auto has_some([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    some_detail::diagnose_has_some<F, Source>();
}

template <typename F, typename Source>
    requires(!some_detail::SomeSource<Source>)
constexpr auto has_some([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    some_detail::diagnose_has_some<F, Source>();
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto has_some([[maybe_unused]] Args&&... args) noexcept -> void {
    some_detail::diagnose_has_some_arity<Args...>();
}

} // namespace cljonic::core
