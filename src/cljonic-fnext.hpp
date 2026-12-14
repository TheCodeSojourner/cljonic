#pragma once

#include <cljonic-first.hpp>
#include <cljonic-has-fnext.hpp>
#include <cljonic-next.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

/** \anchor Fnext
 * The \b fnext free function is equivalent to `first(next(argument))`.
 *
 * It accepts exactly one argument admitted by `next`. Collection tails preserve their existing logical order, and
 * producer tails follow the existing `next` and `first` observation policies. An empty tail follows `first`'s typed
 * default-element behavior. `Map` and `Set` tail traversal remains semantically unordered.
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
   constexpr auto queue_values = queue(10, 20, 30);
   constexpr auto text = string("ABC");
   constexpr auto set_values = hash_set(10, 20, 30);
   constexpr auto map_values = hash_map(1, 100, 2, 200);
   constexpr auto cycled = cycle(vector(10, 20, 30));

   static_assert(fnext(values) == 20);
   static_assert(fnext(empty) == 0);
   static_assert(fnext(singleton) == 0);
   static_assert(fnext(repeated) == 7);
   static_assert(fnext(ranged) == 12);
   static_assert(fnext(queue_values) == 20);
   static_assert(fnext(text) == 'B');
   static_assert(contains(set_values, fnext(set_values)));
   static_assert(contains(map_values, first(fnext(map_values))));
   static_assert(fnext(cycled) == 20);
   static_assert(count(values) == 3);

   const int runtime_value = 70;
   const auto runtime_values = vector(runtime_value, 80, 90);
   return fnext(runtime_values) == 80 && count(runtime_values) == 3 &&
                  runtime_values(0) == runtime_value
              ? 0
              : 1;
 }
 ~~~~~
 */
template <concepts_detail::NextSequenceableCollection C>
[[nodiscard]] constexpr auto fnext(const C& source) noexcept -> decltype(first(next(source))) {
    return first(next(source));
}

template <concepts_detail::NextSequenceableProducer P>
[[nodiscard]] constexpr auto fnext(const P& source) noexcept -> decltype(first(next(source))) {
    return first(next(source));
}

template <typename C>
    requires(!concepts_detail::NextSequenceableCollection<C> && !concepts_detail::NextSequenceableProducer<C>)
constexpr auto fnext([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::fnext: expected a cljonic Vector, Map, Set, Queue, String, or supported producer.");
}

/** \anchor TryFnext
 * The \b try_fnext free function returns the first element of the tail together with explicit presence.
 *
 * Empty, singleton, or exhausted tails are absent.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20, 30);
   constexpr auto singleton = Vector<int, 3>{10};
   static_assert(present(try_fnext(values)));
   static_assert(deref(try_fnext(values)) == 20);
   static_assert(!present(try_fnext(singleton)));

   const auto runtime_value = 20;
   const auto runtime_values = vector(10, runtime_value, 30);
   const auto runtime_result = try_fnext(runtime_values);
   return present(runtime_result) && deref(runtime_result) == runtime_value ? 0
                                                                            : 1;
 }
 ~~~~~
 */
template <concepts_detail::NextSequenceableCollection C>
[[nodiscard]] constexpr auto try_fnext(const C& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(fnext(source))>> {
    using T = std::remove_cvref_t<decltype(fnext(source))>;
    const auto tail = next(source);
    const auto result = try_first(tail);
    return result.present ? TryResult<T>{deref(result), true} : TryResult<T>{T{}, false};
}

template <concepts_detail::NextSequenceableProducer P>
[[nodiscard]] constexpr auto try_fnext(const P& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(fnext(source))>> {
    using T = std::remove_cvref_t<decltype(fnext(source))>;
    const auto tail = next(source);
    const auto result = try_first(tail);
    return result.present ? TryResult<T>{deref(result), true} : TryResult<T>{T{}, false};
}

template <typename C>
    requires(!concepts_detail::NextSequenceableCollection<C> && !concepts_detail::NextSequenceableProducer<C>)
constexpr auto try_fnext([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::try_fnext: expected a cljonic Vector, Map, Set, Queue, String, or supported producer.");
}

} // namespace cljonic::core
