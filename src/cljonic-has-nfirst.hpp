#pragma once

#include <cljonic-has-next.hpp>
#include <cljonic-nfirst.hpp>

namespace cljonic::core {

template <typename... Types>
    requires(sizeof...(Types) != 1)
constexpr auto has_nfirst([[maybe_unused]] Types&&... values) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Types...>,
                  "cljonic::has_nfirst: expected exactly one argument admitted by nfirst.");
}

/** \anchor HasNfirst
 * The \b has_nfirst free function reports whether `nfirst(argument)` has an observable tail result.
 *
 * It preserves the outer `first` admission and the inner `next` presence contract. Wrong arity and unsupported
 * collection, producer, MapEntry, pair, or tuple inner domains are rejected with targeted diagnostics naming
 * `has_nfirst`.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector<Vector<int, 4>, 2>(vector<int, 4>(10, 20, 30),
                                                     vector<int, 4>(40, 50));
   constexpr auto singleton = vector(vector(10));
   constexpr auto empty_outer = vector<Vector<int, 4>, 2>();
   constexpr auto empty_inner = vector<Vector<int, 4>, 1>(vector<int, 4>());
   constexpr auto entry = map_entry(vector(10, 20), 30);
   constexpr auto repeated_nested = repeat(3, vector(10, 20, 30));

   static_assert(has_nfirst(nested));
   static_assert(!has_nfirst(singleton));
   static_assert(!has_nfirst(empty_outer));
   static_assert(!has_nfirst(empty_inner));
   static_assert(has_nfirst(entry));
   static_assert(has_nfirst(repeated_nested));

   const int runtime_value = 70;
   const auto runtime_nested =
       vector<Vector<int, 4>, 1>(vector<int, 4>(runtime_value, 80, 90));
   const auto runtime_empty_inner = vector<Vector<int, 4>, 1>(vector<int, 4>());
   const auto runtime_entry = map_entry(vector(runtime_value, 80, 90), 100);
   const auto runtime_repeated_nested = repeat(3, vector(10, 20, 30));

   return has_nfirst(runtime_nested) && has_nfirst(runtime_entry) &&
                  has_nfirst(runtime_repeated_nested) &&
                  !has_nfirst(runtime_empty_inner)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires nfirst_detail::NfirstInner<typename C::value_type>
[[nodiscard]] constexpr auto has_nfirst(const C& source) noexcept -> bool {
    if (source.count() == 0U) {
        return false;
    }
    return has_next(first(source));
}

template <concepts::CljonicProducer P>
    requires nfirst_detail::NfirstInner<typename P::value_type>
[[nodiscard]] constexpr auto has_nfirst(const P& source) noexcept -> bool {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return false;
    } else {
        const auto outer = std::ranges::begin(source);
        if (outer == std::ranges::end(source)) {
            return false;
        }
        return has_next(*outer);
    }
}

template <typename KeyType, typename ValueType>
    requires nfirst_detail::NfirstInner<KeyType>
[[nodiscard]] constexpr auto has_nfirst(const MapEntry<KeyType, ValueType>& entry) noexcept -> bool {
    return has_next(entry.key);
}

template <typename FirstType, typename SecondType>
    requires nfirst_detail::NfirstInner<FirstType>
[[nodiscard]] constexpr auto has_nfirst(const std::pair<FirstType, SecondType>& value) noexcept -> bool {
    return has_next(first(value));
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && nfirst_detail::NfirstInner<std::tuple_element_t<0, std::tuple<Types...>>>
[[nodiscard]] constexpr auto has_nfirst(const std::tuple<Types...>& value) noexcept -> bool {
    return has_next(first(value));
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T> &&
             !concepts_detail::is_cljonic_map_entry_v<T>)
constexpr auto has_nfirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::has_nfirst: expected one argument admitted by nfirst.");
}

template <concepts::SequenceableCollection C>
    requires(!nfirst_detail::NfirstInner<typename C::value_type>)
constexpr auto has_nfirst([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_nfirst: the first result must be admitted by next.");
}

template <concepts::CljonicProducer P>
    requires(!nfirst_detail::NfirstInner<typename P::value_type>)
constexpr auto has_nfirst([[maybe_unused]] const P& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>,
                  "cljonic::has_nfirst: the first result must be admitted by next.");
}

template <typename KeyType, typename ValueType>
    requires(!nfirst_detail::NfirstInner<KeyType>)
constexpr auto has_nfirst([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> void {
    static_assert(concepts_detail::dependent_false<KeyType>,
                  "cljonic::has_nfirst: the first MapEntry key must be admitted by next.");
}

template <typename FirstType, typename SecondType>
    requires(!nfirst_detail::NfirstInner<FirstType>)
constexpr auto has_nfirst([[maybe_unused]] const std::pair<FirstType, SecondType>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<FirstType>,
                  "cljonic::has_nfirst: the first pair element must be admitted by next.");
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && (!nfirst_detail::NfirstInner<std::tuple_element_t<0, std::tuple<Types...>>>)
constexpr auto has_nfirst([[maybe_unused]] const std::tuple<Types...>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<std::tuple_element_t<0, std::tuple<Types...>>>,
                  "cljonic::has_nfirst: the first tuple element must be admitted by next.");
}

} // namespace cljonic::core
