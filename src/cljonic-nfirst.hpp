#pragma once

#include <cljonic-first.hpp>
#include <cljonic-next.hpp>

#include <tuple>
#include <type_traits>

namespace cljonic::core {

namespace nfirst_detail {

template <typename T>
concept NfirstInner = concepts_detail::NextSequenceable<std::remove_cvref_t<T>>;

} // namespace nfirst_detail

template <typename... Types>
    requires(sizeof...(Types) != 1)
constexpr auto nfirst([[maybe_unused]] Types&&... values) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Types...>,
                  "cljonic::nfirst: expected exactly one argument admitted by first.");
}

/** \anchor Nfirst
 * The \b nfirst free function is exactly `next(first(argument))`.
 *
 * It accepts one argument admitted by `first`. The value returned by `first` must itself be admitted by `next`. Wrong
 * arity and unsupported collection, producer, MapEntry, pair, or tuple inner domains are rejected with targeted
 * diagnostics naming `nfirst`. Collection tails preserve their nested collection's logical tail order, and producer
 * tails follow the existing `next` observation and ownership policy. `Map` and `Set` tails remain semantically
 * unordered.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector<Vector<int, 4>, 2>(vector<int, 4>(10, 20, 30),
                                                     vector<int, 4>(40, 50));
   constexpr auto empty_outer = vector<Vector<int, 4>, 2>();
   constexpr auto empty_inner = vector<Vector<int, 4>, 1>(vector<int, 4>());
   constexpr auto entry_with_nested_key = map_entry(vector(10, 20, 30), 40);
   constexpr auto repeated_nested = repeat(3, vector(10, 20, 30));

   static_assert(equal(nfirst(nested)(0), 20));
   static_assert(equal(nfirst(entry_with_nested_key), vector(20, 30)));
   static_assert(equal(nfirst(repeated_nested), vector(20, 30)));
   static_assert(is_empty(nfirst(empty_outer)));
   static_assert(is_empty(nfirst(empty_inner)));

   const int runtime_value = 70;
   const auto runtime_nested =
       vector<Vector<int, 4>, 1>(vector<int, 4>(runtime_value, 80, 90));
   return equal(nfirst(runtime_nested)(0), 80) ? 0 : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires nfirst_detail::NfirstInner<typename C::value_type>
[[nodiscard]] constexpr auto nfirst(const C& source) noexcept -> decltype(next(first(source))) {
    return next(first(source));
}

template <concepts::CljonicProducer P>
    requires nfirst_detail::NfirstInner<typename P::value_type>
[[nodiscard]] constexpr auto nfirst(const P& source) noexcept -> decltype(next(first(source))) {
    return next(first(source));
}

template <typename KeyType, typename ValueType>
    requires nfirst_detail::NfirstInner<KeyType>
[[nodiscard]] constexpr auto nfirst(const MapEntry<KeyType, ValueType>& entry) noexcept
    -> decltype(next(first(entry))) {
    return next(first(entry));
}

template <typename FirstType, typename SecondType>
    requires nfirst_detail::NfirstInner<FirstType>
[[nodiscard]] constexpr auto nfirst(const std::pair<FirstType, SecondType>& value) noexcept
    -> decltype(next(first(value))) {
    return next(first(value));
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && nfirst_detail::NfirstInner<std::tuple_element_t<0, std::tuple<Types...>>>
[[nodiscard]] constexpr auto nfirst(const std::tuple<Types...>& value) noexcept -> decltype(next(first(value))) {
    return next(first(value));
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T> &&
             !concepts_detail::is_cljonic_map_entry_v<T>)
constexpr auto nfirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::nfirst: expected one argument admitted by first whose result admits next.");
}

template <concepts::SequenceableCollection C>
    requires(!nfirst_detail::NfirstInner<typename C::value_type>)
constexpr auto nfirst([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>, "cljonic::nfirst: the first result must be admitted by next.");
}

template <concepts::CljonicProducer P>
    requires(!nfirst_detail::NfirstInner<typename P::value_type>)
constexpr auto nfirst([[maybe_unused]] const P& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>, "cljonic::nfirst: the first result must be admitted by next.");
}

template <typename KeyType, typename ValueType>
    requires(!nfirst_detail::NfirstInner<KeyType>)
constexpr auto nfirst([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> void {
    static_assert(concepts_detail::dependent_false<KeyType>,
                  "cljonic::nfirst: the first MapEntry key must be admitted by next.");
}

template <typename FirstType, typename SecondType>
    requires(!nfirst_detail::NfirstInner<FirstType>)
constexpr auto nfirst([[maybe_unused]] const std::pair<FirstType, SecondType>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<FirstType>,
                  "cljonic::nfirst: the first pair element must be admitted by next.");
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && (!nfirst_detail::NfirstInner<std::tuple_element_t<0, std::tuple<Types...>>>)
constexpr auto nfirst([[maybe_unused]] const std::tuple<Types...>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<std::tuple_element_t<0, std::tuple<Types...>>>,
                  "cljonic::nfirst: the first tuple element must be admitted by next.");
}

} // namespace cljonic::core
