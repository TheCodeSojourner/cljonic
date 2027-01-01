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

/** \anchor Nfirst
 * The \b nfirst free function is exactly `next(first(argument))`.
 *
 * It accepts one argument admitted by `first`. The value returned by `first` must itself be admitted by `next`.
 * Collection tails preserve their nested collection's logical tail order, and producer tails follow the existing
 * `next` observation and ownership policy. `Map` and `Set` tails remain semantically unordered.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested =
       vector(Vector<int, 4>{10, 20, 30}, Vector<int, 4>{40, 50});
   constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
   constexpr auto empty_inner = vector(Vector<int, 4>{});
   constexpr auto runtime_nested =
       vector(Vector<int, 4>{70, 80}, Vector<int, 4>{90});

   static_assert(nfirst(nested)(0) == 20);
   static_assert(count(nfirst(empty_outer)) == 0);
   static_assert(count(nfirst(empty_inner)) == 0);
   return nfirst(runtime_nested)(0) == 80 ? 0 : 1;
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

} // namespace cljonic::core
