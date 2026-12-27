#pragma once

#include <cljonic-last.hpp>

namespace cljonic::core {

/** \anchor HasLast
 * The \b has_last free function reports whether \ref Last "last" has an observable result.
 *
 * It admits collections, producers, and MapEntry values. Empty collections and exhausted or zero-cap producer
 * observations are absent.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto empty_values = Vector<int, 4>{};
   constexpr auto ranged = range(10, 16, 2);
   constexpr auto repeated = repeat(7, 3);
   static_assert(has_last(values));
   static_assert(!has_last(empty_values));
   static_assert(has_last(ranged));
   static_assert(has_last(repeated));

   const auto runtime_values = vector(30, 40);
   const auto runtime_present = has_last(runtime_values);
   const auto runtime_absent = has_last(empty_values);
   const auto runtime_producer = range(100, 106, 3);
   return runtime_present && !runtime_absent && has_last(runtime_producer) ? 0
                                                                           : 1;
 }
 ~~~~~
 */
template <typename KeyType, typename ValueType>
[[nodiscard]] constexpr auto has_last([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> bool {
    return true;
}

template <concepts::SequenceableCollection C>
[[nodiscard]] constexpr auto has_last(const C& collection) noexcept -> bool {
    return collection.count() != 0U;
}

template <concepts::CljonicProducer P>
[[nodiscard]] constexpr auto has_last(const P& producer) noexcept -> bool {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return false;
    } else {
        const auto current = std::ranges::begin(producer);
        return current != std::ranges::end(producer);
    }
}

template <typename C>
    requires(!concepts::SequenceableCollection<C> && !concepts::CljonicProducer<C> &&
             !concepts_detail::is_cljonic_map_entry_v<C>)
constexpr auto has_last([[maybe_unused]] const C& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_last: expected a cljonic collection, producer, or MapEntry value.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto has_last([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::has_last: expected exactly one cljonic collection, producer, or MapEntry value.");
}

} // namespace cljonic::core
