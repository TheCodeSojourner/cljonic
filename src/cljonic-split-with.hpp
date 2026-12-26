#pragma once

#include <utility>

#include <cljonic-producer-drop-while.hpp>
#include <cljonic-producer-take-while.hpp>

namespace cljonic::core {

/** \anchor SplitWith
 * The \b split_with free function returns a pair of finite owning producer views for one cljonic source. Use \c
 * split_with(predicate, source) with a predicate followed by a cljonic source.
 *
 * The first view is exactly \c take_while(predicate, source) and yields the initial consecutive true prefix, excluding
 * the first false element. The second view is exactly \c drop_while(predicate, source) and skips the initial true
 * prefix, retaining the first false element and every remaining element of the original bounded observation window.
 * The views own independent predicate and source copies and use the same original source window. Construction performs
 * no source traversal or predicate invocation.
 *
 * The predicate must return \c bool, accept a source element without throwing, and not allocate. It is not invoked
 * during construction. Vector, Queue, and String preserve their logical traversal order; Map and Set traversal order
 * is semantically unordered. Counting each result view and traversing it later are independent operations.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto below_three = [](const auto n) noexcept { return n < 3; };
  constexpr auto pair = split_with(below_three, vector(1, 2, 4, 1));
  constexpr auto prefix = first(pair);
  constexpr auto suffix = second(pair);

  static_assert(equal(prefix, vector(1, 2)));
  static_assert(equal(suffix, vector(4, 1)));
  static_assert(equal(count(prefix), 2U));
  static_assert(equal(count(suffix), 2U));

  constexpr auto producer_pair = split_with(below_three, range(1, 6));
  constexpr auto producer_prefix = first(producer_pair);
  constexpr auto producer_suffix = second(producer_pair);
  static_assert(equal(producer_prefix, vector(1, 2)));
  static_assert(equal(producer_suffix, vector(3, 4, 5)));

  const auto requested_limit = 3;
  const auto runtime = split_with(
      [requested_limit](const auto n) noexcept { return n < requested_limit; },
      queue(1, 2, 10, 20));
  return equal(first(runtime), vector(1, 2)) &&
                 equal(second(runtime), vector(10, 20))
             ? 0
             : 1;
}
~~~~~
 */
template <typename Predicate, typename Source>
    requires concepts_detail::PredicateProducerArguments<std::decay_t<Predicate>, std::remove_cvref_t<Source>>
[[nodiscard]] constexpr auto split_with(const Predicate& predicate, const Source& source) noexcept
    -> std::pair<TakeWhile<std::decay_t<Predicate>, std::remove_cvref_t<Source>>,
                 DropWhile<std::decay_t<Predicate>, std::remove_cvref_t<Source>>> {
    using PredicateType = std::remove_cvref_t<Predicate>;
    using SourceType = std::remove_cvref_t<Source>;
    return std::pair<TakeWhile<PredicateType, SourceType>, DropWhile<PredicateType, SourceType>>{
        take_while(predicate, source),
        drop_while(predicate, source),
    };
}

template <typename Predicate, typename Source>
    requires(!concepts_detail::PredicateProducerArguments<std::decay_t<Predicate>, std::remove_cvref_t<Source>>)
constexpr auto split_with([[maybe_unused]] const Predicate& predicate, [[maybe_unused]] const Source& source) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<Predicate, Source>,
                  "cljonic::split_with: expected a pure, non-allocating, non-throwing predicate followed by exactly "
                  "one cljonic source. The predicate must return exactly bool with safe const-element parameter "
                  "conversions. External C++ ranges and MapEntry sources are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto split_with([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::split_with: expected exactly a predicate and one cljonic source.");
}

} // namespace cljonic::core
