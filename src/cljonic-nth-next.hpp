#pragma once

#include <cljonic-concepts.hpp>
#include <cljonic-drop.hpp>

namespace cljonic::core {

/** \anchor NthNext
 * The \b nthnext free function returns exactly \c drop(n, source).
 *
 * Use source first and count second. Negative counts and counts at or beyond the observable source window use the same
 * result as `drop(n, source)`.
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(10, 20, 30, 40);
  constexpr auto tail = nthnext(values, 2);
  static_assert(equal(tail, vector(30, 40)));
  static_assert(equal(nthnext(values, -1), values));
  static_assert(count(nthnext(values, 100)) == 0);

  const auto runtime_values = queue(10, 20, 30);
  const auto runtime_tail = nthnext(runtime_values, 1);
  return equal(runtime_tail, vector(20, 30)) &&
                 equal(runtime_values, queue(10, 20, 30))
             ? 0
             : 1;
}
~~~~~
 */
template <typename Source, typename Count>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto nthnext(const Source& source, Count count) noexcept -> decltype(drop(count, source)) {
    return drop(count, source);
}

template <typename Source, typename Count>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto nthnext([[maybe_unused]] const Source& source, [[maybe_unused]] Count count) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<Source, Count>,
        "cljonic::nthnext: expected a cljonic source followed by a non-boolean, non-character integer count.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto nthnext([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::nthnext: expected exactly two arguments: one cljonic source followed by an integer count.");
}

} // namespace cljonic::core
