#pragma once

#include <cljonic-has-next.hpp>
#include <cljonic-second.hpp>

#include <tuple>
#include <utility>

namespace cljonic::core {

/** \anchor HasSecond
 * The \b has_second free function reports whether \ref Second "second" has a fixed-arity or cljonic result for an
 * admitted pair, tuple, MapEntry, collection, or producer.
 *
 * Collections need at least two logical elements. Producers derive the existing next tail and report whether that tail
 * has a first observable result. MapEntry values always have a second result. Pair and tuple presence is compile-time
 * fixed arity and requires admitted nothrow projection members.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto singleton = vector(10);
   constexpr std::pair<int, long> pair_value{10, 20};
   constexpr std::tuple<int, long> tuple_value{10, 20};
   static_assert(has_second(values));
   static_assert(!has_second(singleton));
   static_assert(has_second(pair_value));
   static_assert(has_second(tuple_value));
   static_assert(has_second(map_entry(1, 100)));

   const int runtime_value = 40;
   const auto runtime_values = vector(runtime_value, runtime_value + 1);
   const auto runtime_singleton = vector(runtime_value);
   const auto runtime_pair =
       std::pair<int, long>{runtime_value, runtime_value + 1};
   return has_second(runtime_values) && !has_second(runtime_singleton) &&
                  has_second(runtime_pair) &&
                  has_second(map_entry(runtime_value, runtime_value + 1)) &&
                  runtime_values(0) == runtime_value &&
                  runtime_values(1) == runtime_value + 1
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename KeyType, typename ValueType>
[[nodiscard]] constexpr auto has_second([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> bool {
    return true;
}

template <concepts::SequenceableCollection C>
[[nodiscard]] constexpr auto has_second(const C& collection) noexcept -> bool {
    return collection.count() >= 2U;
}

template <concepts::CljonicProducer P>
[[nodiscard]] constexpr auto has_second(const P& producer) noexcept -> bool {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return false;
    } else {
        return has_next(next(producer));
    }
}

/** Reports fixed-arity presence for an admitted std::pair. */
template <typename FirstType, typename SecondType>
    requires concepts::NothrowProjectionMember<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowProjectionMember<std::remove_cvref_t<SecondType>>
[[nodiscard]] constexpr auto has_second([[maybe_unused]] const std::pair<FirstType, SecondType>& value) noexcept
    -> bool {
    return true;
}

/** Reports fixed-arity presence for an admitted std::tuple with at least two elements. */
template <typename... Types>
    requires(sizeof...(Types) >= 2) && (... && concepts::NothrowProjectionMember<std::remove_cvref_t<Types>>)
[[nodiscard]] constexpr auto has_second([[maybe_unused]] const std::tuple<Types...>& value) noexcept -> bool {
    return true;
}

template <typename C>
    requires(!concepts::SequenceableCollection<C> && !concepts::CljonicProducer<C> &&
             !concepts_detail::is_cljonic_map_entry_v<C>)
constexpr auto has_second([[maybe_unused]] const C& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_second: expected a cljonic collection, producer, MapEntry, admitted std::pair, or "
                  "std::tuple with at least two admitted elements.");
}

} // namespace cljonic::core
