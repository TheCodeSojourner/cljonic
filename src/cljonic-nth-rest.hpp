#pragma once

#include <cljonic-nth-next.hpp>

namespace cljonic::core {

/** \anchor NthRest
 * The \b nthrest free function is an exact alias for \ref NthNext "nthnext".
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(10, 20, 30, 40);
  constexpr auto tail = nthrest(values, 2);
  static_assert(equal(tail, nthnext(values, 2)));
  static_assert(equal(tail, vector(30, 40)));

  const auto runtime_values = range(1, 5);
  const auto runtime_tail = nthrest(runtime_values, 2);
  return equal(runtime_tail, vector(3, 4)) ? 0 : 1;
}
~~~~~
 */
template <typename Source, typename Count>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto nthrest(const Source& source, Count count) noexcept -> decltype(nthnext(source, count)) {
    return nthnext(source, count);
}

template <typename Source, typename Count>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto nthrest([[maybe_unused]] const Source& source, [[maybe_unused]] Count count) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<Source, Count>,
        "cljonic::nthrest: expected a cljonic source followed by a non-boolean, non-character integer count.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto nthrest([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::nthrest: expected exactly two arguments: one cljonic source followed by an integer count.");
}

} // namespace cljonic::core
