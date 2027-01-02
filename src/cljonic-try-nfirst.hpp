#pragma once

#include <cljonic-has-nfirst.hpp>
#include <cljonic-nfirst.hpp>
#include <cljonic-presence.hpp>

namespace cljonic::core {

template <typename... Types>
    requires(sizeof...(Types) != 1)
constexpr auto try_nfirst([[maybe_unused]] Types&&... values) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Types...>,
                  "cljonic::try_nfirst: expected exactly one argument admitted by nfirst.");
}

/** \anchor TryNfirst
 * The \b try_nfirst free function applies `nfirst(argument)` and carries explicit presence.
 *
 * It returns a present result for an observable nested tail and an absent `TryResult<T>` for typed absence. Wrong
 * arity and unsupported collection, producer, MapEntry, pair, or tuple inner domains are rejected with targeted
 * diagnostics naming `try_nfirst`.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector<Vector<int, 4>, 1>(vector<int, 4>(10, 20, 30));
   constexpr auto singleton = vector<Vector<int, 4>, 1>(vector<int, 4>(10));
   constexpr auto empty_outer = vector<Vector<int, 4>, 2>();
   constexpr auto empty_inner = vector<Vector<int, 4>, 1>(vector<int, 4>());
   constexpr auto entry = map_entry(vector(10, 20, 30), 40);
   constexpr auto repeated_nested = repeat(3, vector(10, 20, 30));

   static_assert(present(try_nfirst(nested)));
   static_assert(equal(deref(try_nfirst(nested)), vector(20, 30)));
   static_assert(!present(try_nfirst(singleton)));
   static_assert(!present(try_nfirst(empty_outer)));
   static_assert(!present(try_nfirst(empty_inner)));
   static_assert(present(try_nfirst(entry)));
   static_assert(equal(deref(try_nfirst(entry)), vector(20, 30)));
   static_assert(present(try_nfirst(repeated_nested)));

   const int runtime_value = 70;
   const auto runtime_nested =
       vector<Vector<int, 4>, 1>(vector<int, 4>(runtime_value, 80, 90));
   const auto runtime_empty_inner = vector<Vector<int, 4>, 1>(vector<int, 4>());
   const auto runtime_entry = map_entry(vector(runtime_value, 80, 90), 100);
   const auto runtime_repeated_nested = repeat(3, vector(10, 20, 30));

   return present(try_nfirst(runtime_nested)) &&
                  equal(deref(try_nfirst(runtime_nested)), vector(80, 90)) &&
                  present(try_nfirst(runtime_entry)) &&
                  present(try_nfirst(runtime_repeated_nested)) &&
                  !present(try_nfirst(runtime_empty_inner))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename T>
concept TryNfirstAdmittedInner = nfirst_detail::NfirstInner<std::remove_cvref_t<T>>;

template <concepts::SequenceableCollection C>
    requires TryNfirstAdmittedInner<typename C::value_type>
[[nodiscard]] constexpr auto try_nfirst(const C& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(nfirst(source))>> {
    using T = std::remove_cvref_t<decltype(nfirst(source))>;
    if (!has_nfirst(source)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{nfirst(source), true};
}

template <concepts::CljonicProducer P>
    requires TryNfirstAdmittedInner<typename P::value_type>
[[nodiscard]] constexpr auto try_nfirst(const P& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(nfirst(source))>> {
    using T = std::remove_cvref_t<decltype(nfirst(source))>;
    if (!has_nfirst(source)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{nfirst(source), true};
}

template <typename KeyType, typename ValueType>
    requires TryNfirstAdmittedInner<KeyType>
[[nodiscard]] constexpr auto try_nfirst(const MapEntry<KeyType, ValueType>& entry) noexcept
    -> TryResult<std::remove_cvref_t<decltype(nfirst(entry))>> {
    using T = std::remove_cvref_t<decltype(nfirst(entry))>;
    if (!has_nfirst(entry)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{nfirst(entry), true};
}

template <typename FirstType, typename SecondType>
    requires TryNfirstAdmittedInner<FirstType>
[[nodiscard]] constexpr auto try_nfirst(const std::pair<FirstType, SecondType>& value) noexcept
    -> TryResult<std::remove_cvref_t<decltype(nfirst(value))>> {
    using T = std::remove_cvref_t<decltype(nfirst(value))>;
    if (!has_nfirst(value)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{nfirst(value), true};
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && TryNfirstAdmittedInner<std::tuple_element_t<0, std::tuple<Types...>>>
[[nodiscard]] constexpr auto try_nfirst(const std::tuple<Types...>& value) noexcept
    -> TryResult<std::remove_cvref_t<decltype(nfirst(value))>> {
    using T = std::remove_cvref_t<decltype(nfirst(value))>;
    if (!has_nfirst(value)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{nfirst(value), true};
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T> &&
             !concepts_detail::is_cljonic_map_entry_v<T>)
constexpr auto try_nfirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::try_nfirst: expected one argument admitted by nfirst.");
}

template <concepts::SequenceableCollection C>
    requires(!TryNfirstAdmittedInner<typename C::value_type>)
constexpr auto try_nfirst([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::try_nfirst: the first collection result must be admitted by next.");
}

template <concepts::CljonicProducer P>
    requires(!TryNfirstAdmittedInner<typename P::value_type>)
constexpr auto try_nfirst([[maybe_unused]] const P& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>,
                  "cljonic::try_nfirst: the first producer result must be admitted by next.");
}

template <typename KeyType, typename ValueType>
    requires(!TryNfirstAdmittedInner<KeyType>)
constexpr auto try_nfirst([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> void {
    static_assert(concepts_detail::dependent_false<KeyType>,
                  "cljonic::try_nfirst: the first MapEntry key must be admitted by next.");
}

template <typename FirstType, typename SecondType>
    requires(!TryNfirstAdmittedInner<FirstType>)
constexpr auto try_nfirst([[maybe_unused]] const std::pair<FirstType, SecondType>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<FirstType>,
                  "cljonic::try_nfirst: the first pair element must be admitted by next.");
}

template <typename... Types>
    requires(sizeof...(Types) >= 1) && (!TryNfirstAdmittedInner<std::tuple_element_t<0, std::tuple<Types...>>>)
constexpr auto try_nfirst([[maybe_unused]] const std::tuple<Types...>& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<std::tuple_element_t<0, std::tuple<Types...>>>,
                  "cljonic::try_nfirst: the first tuple element must be admitted by next.");
}

} // namespace cljonic::core
