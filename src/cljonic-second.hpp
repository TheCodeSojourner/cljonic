#pragma once

#include <cljonic-first.hpp>
#include <cljonic-next.hpp>

#include <tuple>
#include <type_traits>
#include <utility>

namespace cljonic::core {

/** \anchor Second
 * The \b second free function returns the second logical element of an admitted cljonic collection or producer, the
 * stored value of an admitted \ref MapEntry "MapEntry", or the second member of an admitted fixed-arity std::pair or
 * std::tuple.
 *
 * Collection tails preserve their existing logical order, and producer tails follow the existing `next` and `first`
 * observation policies. An empty tail follows `first`'s typed default-element behavior. `Map` and `Set` tail traversal
 * remains semantically unordered.
 *
 * For standard C++ fixed-arity values, `second` projects the second member of an admitted `std::pair<T1, T2>`, or
 * tuple index one of an admitted `std::tuple<Ts...>`. The result is the exact unqualified stored member type by value,
 * without boxing or conversion. Empty tuples and tuples with fewer than two elements are rejected at compile time, and
 * unsupported pair/tuple member types are also rejected. Mutable and `const` pair/tuple inputs project identically,
 * and `std::get<N>` remains available for selecting tuple positions other than zero or one.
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
   constexpr auto interleaved = interleave(vector(10, 30), vector(20, 40));
   constexpr auto chunked = partition(2, vector(10, 20, 30, 40));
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
   static_assert(second(interleaved) == 20);
   static_assert(second(chunked)(0) == 30);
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

template <typename FirstType, typename SecondType>
    requires concepts::NothrowProjectionMember<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowProjectionMember<std::remove_cvref_t<SecondType>> &&
             (!concepts::CljonicProducer<std::remove_cvref_t<FirstType>>) &&
             (!concepts::CljonicProducer<std::remove_cvref_t<SecondType>>)
[[nodiscard]] constexpr auto second(const std::pair<FirstType, SecondType>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<SecondType>>) -> std::remove_cvref_t<SecondType> {
    return value.second;
}

template <typename FirstType, typename SecondType>
    requires concepts::CljonicProducer<std::remove_cvref_t<FirstType>> &&
             concepts::CljonicProducer<std::remove_cvref_t<SecondType>>
[[nodiscard]] constexpr auto second(const std::pair<FirstType, SecondType>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<SecondType>>) -> std::remove_cvref_t<SecondType> {
    return value.second;
}

template <typename... Types>
    requires(sizeof...(Types) >= 2) && (... && concepts::NothrowProjectionMember<std::remove_cvref_t<Types>>)
[[nodiscard]] constexpr auto second(const std::tuple<Types...>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<std::tuple_element_t<1, std::tuple<Types...>>>>)
    -> std::remove_cvref_t<std::tuple_element_t<1, std::tuple<Types...>>> {
    return std::get<1>(value);
}

template <concepts_detail::NextSequenceableCollection C>
[[nodiscard]] constexpr auto second(const C& source) noexcept -> decltype(first(next(source))) {
    return first(next(source));
}

template <concepts_detail::NextSequenceableProducer P>
[[nodiscard]] constexpr auto second(const P& source) noexcept -> P::value_type {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return typename P::value_type{};
    } else {
        auto iterator = std::ranges::begin(source);
        const auto end = std::ranges::end(source);
        if (iterator == end) {
            return typename P::value_type{};
        }
        ++iterator;
        if (iterator == end) {
            return typename P::value_type{};
        }
        return *iterator;
    }
}

template <typename C>
    requires(!concepts_detail::is_cljonic_map_entry_v<C> && !concepts_detail::NextSequenceableCollection<C> &&
             !concepts_detail::NextSequenceableProducer<C>)
constexpr auto second([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::second: expected a cljonic collection, producer, or MapEntry.");
}

} // namespace cljonic::core
