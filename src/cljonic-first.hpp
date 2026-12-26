#pragma once

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>

#include <tuple>
#include <type_traits>
#include <utility>

namespace cljonic::core {

/** \anchor First
 * The \b first free function reports whether \ref First "first" has a fixed-arity or cljonic result for an admitted
 * pair, tuple, MapEntry, collection, or producer.
 *
 * `Vector` and `String` yield the element at index zero, `Queue` yields its front element, `Map` yields one
 * value-semantic \ref MapEntryFactory "map_entry" value, and `Set` yields one stored element. `Map` and `Set`
 * traversal order is not semantically significant. An empty collection or producer observation yields its element
 * type's \ref DefaultElement "default value". A producer yielding map entries returns a whole entry, not its key.
 *
 * For standard C++ fixed-arity values, `first` also projects the first member of an admitted `std::pair<T1, T2>`, or
 * tuple index zero of an admitted `std::tuple<Ts...>`. The result is the exact unqualified stored member type by
 * value, without boxing or conversion. Empty tuples and unsupported pair/tuple member types are rejected at compile
 * time. Mutable and `const` pair/tuple inputs project identically, and `std::get<N>` remains available for selecting
 * tuple positions other than zero or one.
 *
 * Producer access evaluates only what is needed to find the first value, without counting or materializing the
 * sequence first. A `drop_while` producer may examine its entire bounded matching prefix. Each call starts a fresh
 * traversal; source and predicate callbacks may run again. A zero observation limit invokes no callbacks.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   // Compile-time demonstration.
   constexpr auto v_const = vector(10, 20, 30);
   constexpr auto e_const = map_entry(1, 100);
   constexpr auto numbers = range(7, 10);
   constexpr auto suffix =
       drop_while([](int n) noexcept { return n < 3; }, vector(1, 2, 4));
   constexpr auto empty = repeat(0, 7);
   static_assert(first(v_const) == 10);
   static_assert(first(e_const) == 1);
   static_assert(first(numbers) == 7);
   static_assert(first(suffix) == 4);
   static_assert(first(cycle(suffix)) == 4);
   static_assert(first(empty) == 0);
   static_assert(count(v_const) == 3);

   // Runtime demonstration.
   const auto value = 100;
   const auto values = vector(value, 200);
   int calls = 0;
   const auto generated = repeatedly([&calls, value]() noexcept {
     ++calls;
     return value;
   });

   return (first(values) == value && count(values) == 2 &&
           first(generated) == value && calls == 1 && first(empty) == 0)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename KeyType, typename ValueType>
[[nodiscard]] constexpr auto first(const MapEntry<KeyType, ValueType>& entry) noexcept -> KeyType {
    return entry.key;
}

template <typename FirstType, typename SecondType>
    requires concepts::NothrowProjectionMember<std::remove_cvref_t<FirstType>> &&
             concepts::NothrowProjectionMember<std::remove_cvref_t<SecondType>> &&
             (!concepts::CljonicProducer<std::remove_cvref_t<FirstType>>) &&
             (!concepts::CljonicProducer<std::remove_cvref_t<SecondType>>)
[[nodiscard]] constexpr auto first(const std::pair<FirstType, SecondType>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<FirstType>>) -> std::remove_cvref_t<FirstType> {
    return value.first;
}

template <typename FirstType, typename SecondType>
    requires concepts::CljonicProducer<std::remove_cvref_t<FirstType>> &&
             concepts::CljonicProducer<std::remove_cvref_t<SecondType>>
[[nodiscard]] constexpr auto first(const std::pair<FirstType, SecondType>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<FirstType>>) -> std::remove_cvref_t<FirstType> {
    return value.first;
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && (... && concepts::NothrowProjectionMember<std::remove_cvref_t<Types>>)
[[nodiscard]] constexpr auto first(const std::tuple<Types...>& value) noexcept(
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<std::tuple_element_t<0, std::tuple<Types...>>>>)
    -> std::remove_cvref_t<std::tuple_element_t<0, std::tuple<Types...>>> {
    return std::get<0>(value);
}

/** Returns the first logical element of a cljonic collection or producer. */
template <concepts::SequenceableCollection C>
[[nodiscard]] constexpr auto first(const C& collection) noexcept -> C::value_type {
    if (collection.count() == 0U) {
        return typename C::value_type{};
    }
    return *collection.begin();
}

/** Returns the first observable producer element, or its default value when empty. */
template <concepts::CljonicProducer P>
[[nodiscard]] constexpr auto first(const P& producer) noexcept -> P::value_type {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return typename P::value_type{};
    } else {
        const auto current = std::ranges::begin(producer);
        if (current == std::ranges::end(producer)) {
            return typename P::value_type{};
        }
        return *current;
    }
}

template <typename C>
    requires(!concepts::SequenceableCollection<C> && !concepts::CljonicProducer<C> &&
             !concepts_detail::is_cljonic_map_entry_v<C>)
constexpr auto first([[maybe_unused]] const C& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::first: expected a cljonic collection, producer, or MapEntry value.");
}

/** \anchor TryFirst
 * The \b try_first free function returns the same candidate as \ref First "first" together with explicit presence.
 *
 * An empty collection or exhausted producer observation is absent. A present default-valued candidate remains present.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto empty = Vector<int, 2>{};
   static_assert(present(try_first(values)));
   static_assert(!present(try_first(empty)));
   static_assert(deref(try_first(values)) == 10);

   const auto runtime_value = 10;
   const auto runtime_values = vector(runtime_value, 20);
   const auto runtime_result = try_first(runtime_values);
   return present(runtime_result) && deref(runtime_result) == runtime_value ? 0
                                                                            : 1;
 }
 ~~~~~
 */
template <typename KeyType, typename ValueType>
[[nodiscard]] constexpr auto try_first(const MapEntry<KeyType, ValueType>& entry) noexcept -> TryResult<KeyType> {
    return TryResult<KeyType>{entry.key, true};
}

template <concepts::SequenceableCollection C>
[[nodiscard]] constexpr auto try_first(const C& collection) noexcept -> TryResult<decltype(first(collection))> {
    using T = C::value_type;
    if (collection.count() == 0U) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{*collection.begin(), true};
}

template <concepts::CljonicProducer P>
[[nodiscard]] constexpr auto try_first(const P& producer) noexcept -> TryResult<decltype(first(producer))> {
    using T = P::value_type;
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return TryResult<T>{T{}, false};
    } else {
        const auto current = std::ranges::begin(producer);
        if (current == std::ranges::end(producer)) {
            return TryResult<T>{T{}, false};
        }
        return TryResult<T>{*current, true};
    }
}

template <typename C>
    requires(!concepts::SequenceableCollection<C> && !concepts::CljonicProducer<C> &&
             !concepts_detail::is_cljonic_map_entry_v<C>)
constexpr auto try_first([[maybe_unused]] const C& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::try_first: expected a cljonic collection, producer, or MapEntry value.");
}

} // namespace cljonic::core
