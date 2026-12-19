#pragma once

#include <cljonic-first.hpp>
#include <cljonic-next.hpp>

namespace cljonic::core {

/** \anchor Second
 * The \b second free function returns a \ref MapEntryFactory "map_entry" value directly, complementing `first`, which
 * returns its key. For every other admitted input, `second` is equivalent to `first(next(argument))`.
 *
 * Collection tails preserve their existing logical order, and producer tails follow the existing `next` and `first`
 * observation policies. An empty tail follows `first`'s typed default-element behavior. `Map` and `Set` tail traversal
 * remains semantically unordered.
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
   constexpr auto entry = map_entry(1, 100);

   static_assert(second(values) == 20);
   static_assert(second(empty) == 0);
   static_assert(second(singleton) == 0);
   static_assert(second(repeated) == 7);
   static_assert(second(ranged) == 12);
   static_assert(second(queue_values) == 20);
   static_assert(second(text) == 'B');
   static_assert(contains(set_values, second(set_values)));
   static_assert(contains(map_values, first(second(map_values))));
   static_assert(second(cycled) == 20);
   static_assert(first(entry) == 1);
   static_assert(second(entry) == 100);
   static_assert(count(values) == 3);

   const int runtime_value = 70;
   const auto runtime_values = vector(runtime_value, 80, 90);
   return second(runtime_values) == 80 && count(runtime_values) == 3 &&
                  runtime_values(0) == runtime_value
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename KeyType, typename ValueType>
[[nodiscard]] constexpr auto second(const MapEntry<KeyType, ValueType>& entry) noexcept -> ValueType {
    return entry.value;
}

template <concepts_detail::NextSequenceableCollection C>
[[nodiscard]] constexpr auto second(const C& source) noexcept -> decltype(first(next(source))) {
    return first(next(source));
}

template <concepts_detail::NextSequenceableProducer P>
[[nodiscard]] constexpr auto second(const P& source) noexcept -> decltype(first(next(source))) {
    return first(next(source));
}

template <typename C>
    requires(!concepts_detail::is_cljonic_map_entry_v<C> && !concepts_detail::NextSequenceableCollection<C> &&
             !concepts_detail::NextSequenceableProducer<C>)
constexpr auto second([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::second: expected a cljonic collection, producer, or MapEntry.");
}

} // namespace cljonic::core
