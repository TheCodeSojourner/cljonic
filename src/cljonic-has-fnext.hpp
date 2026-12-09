#pragma once

#include <cljonic-has-next.hpp>

namespace cljonic::core {

/** \anchor HasFnext
 * The \b has_fnext free function reports whether `fnext(argument)` has an observable result.
 *
 * It accepts exactly one collection or producer admitted by `next`. Empty and singleton collections return false.
 * Producer presence follows the existing `has_next` tail observation and callback policy without exact counting or
 * complete materialization. Typed absence does not count as an observed tail element. `Map` and `Set` remain unordered
 * under the existing logical traversal policy.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20, 30);
   constexpr auto empty = Vector<int, 4>{};
   constexpr auto singleton = vector(10);
   constexpr auto repeated = repeat(3, 7);
   constexpr auto ranged = range(10, 16, 2);
   constexpr auto cycled = cycle(vector(10, 20));

   static_assert(has_fnext(values));
   static_assert(!has_fnext(empty));
   static_assert(!has_fnext(singleton));
   static_assert(has_fnext(repeated));
   static_assert(has_fnext(ranged));
   static_assert(has_fnext(cycled));

   const int runtime_value = 70;
   const auto runtime_values = vector(runtime_value, 80, 90);
   return has_fnext(runtime_values) && !has_fnext(singleton) &&
                  count(runtime_values) == 3 &&
                  runtime_values(0) == runtime_value
              ? 0
              : 1;
 }
 ~~~~~
 */
template <concepts_detail::NextSequenceable C>
[[nodiscard]] constexpr auto has_fnext(const C& source) noexcept -> bool {
    return has_next(source);
}

template <typename C>
    requires(!concepts_detail::NextSequenceable<C>)
constexpr auto has_fnext([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_fnext: expected a cljonic Vector, Map, Set, Queue, String, or supported producer.");
}

} // namespace cljonic::core
