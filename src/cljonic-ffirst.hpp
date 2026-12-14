#pragma once

#include <cljonic-first.hpp>
#include <cljonic-has-first.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

namespace ffirst_detail {

template <typename T>
concept FirstAdmittedInner =
    concepts::SequenceableCollection<std::remove_cvref_t<T>> || concepts::CljonicProducer<std::remove_cvref_t<T>> ||
    concepts_detail::is_cljonic_map_entry_v<std::remove_cvref_t<T>>;

} // namespace ffirst_detail

/** \anchor Ffirst
 * The \b ffirst free function applies `first` twice to one argument admitted by `first`, provided the result of the
 * first call is also admitted by `first`. This includes a MapEntry argument when its key is admitted by `first`.
 *
 * Arguments not supported by `first`, or values returned by the first call that are not supported by `first`, are
 * rejected at compile time with a diagnostic naming `ffirst`; wrong arities are rejected likewise. The value returned
 * by the first call, including its default when its input is empty, is passed to the second `first` call, and `ffirst`
 * returns that call's result.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector(vector(10, 20), vector(30, 40));
   constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
   constexpr auto empty_inner = vector(Vector<int, 4>{});
   constexpr auto entry_with_nested_key = map_entry(vector(10, 20), 30);
   constexpr auto entry_with_producer_key = map_entry(range(4), 2);
   static_assert(ffirst(nested) == 10);
   static_assert(ffirst(empty_outer) == 0);
   static_assert(ffirst(empty_inner) == 0);
   static_assert(ffirst(entry_with_nested_key) == 10);
   static_assert(ffirst(entry_with_producer_key) == 0);

   const int runtime_value = 70;
   const auto runtime_nested = vector(vector(runtime_value, 80));
   return ffirst(runtime_nested) == runtime_value ? 0 : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires ffirst_detail::FirstAdmittedInner<typename C::value_type>
[[nodiscard]] constexpr auto ffirst(const C& source) noexcept -> decltype(first(first(source))) {
    return first(first(source));
}

/** Returns the first element of the first observable producer value. */
template <concepts::CljonicProducer P>
    requires ffirst_detail::FirstAdmittedInner<typename P::value_type>
[[nodiscard]] constexpr auto ffirst(const P& source) noexcept -> decltype(first(first(source))) {
    return first(first(source));
}

/** Returns the first element of a MapEntry key admitted by first. */
template <typename KeyType, typename ValueType>
    requires ffirst_detail::FirstAdmittedInner<KeyType>
[[nodiscard]] constexpr auto ffirst(const MapEntry<KeyType, ValueType>& entry) noexcept
    -> decltype(first(first(entry))) {
    return first(first(entry));
}

template <concepts::SequenceableCollection C>
    requires(!ffirst_detail::FirstAdmittedInner<typename C::value_type>)
constexpr auto ffirst([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::ffirst: expected an outer collection whose first result admits first.");
}

template <concepts::CljonicProducer P>
    requires(!ffirst_detail::FirstAdmittedInner<typename P::value_type>)
constexpr auto ffirst([[maybe_unused]] const P& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>,
                  "cljonic::ffirst: expected an outer producer whose first result admits first.");
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T>)
constexpr auto ffirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::ffirst: expected one cljonic collection or producer whose nested result admits first.");
}

/** \anchor TryFfirst
 * The \b try_ffirst free function applies the \ref Ffirst "ffirst" contract and returns explicit presence.
 *
 * It is present only when both successive first observations yield values.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector(vector(10, 20), vector(30, 40));
   constexpr auto empty_outer = decltype(nested){};
   static_assert(present(try_ffirst(nested)));
   static_assert(deref(try_ffirst(nested)) == 10);
   static_assert(!present(try_ffirst(empty_outer)));

   const auto runtime_value = 10;
   const auto runtime_nested = vector(vector(runtime_value, 20), vector(30, 40));
   const auto runtime_result = try_ffirst(runtime_nested);
   return present(runtime_result) && deref(runtime_result) == runtime_value ? 0
                                                                            : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires ffirst_detail::FirstAdmittedInner<typename C::value_type>
[[nodiscard]] constexpr auto try_ffirst(const C& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(ffirst(source))>> {
    using T = std::remove_cvref_t<decltype(ffirst(source))>;
    if (source.count() == 0U) {
        return TryResult<T>{T{}, false};
    }
    const auto candidate = first(source);
    if (!has_first(candidate)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{first(candidate), true};
}

template <concepts::CljonicProducer P>
    requires ffirst_detail::FirstAdmittedInner<typename P::value_type>
[[nodiscard]] constexpr auto try_ffirst(const P& source) noexcept
    -> TryResult<std::remove_cvref_t<decltype(ffirst(source))>> {
    using T = std::remove_cvref_t<decltype(ffirst(source))>;
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return TryResult<T>{T{}, false};
    } else {
        const auto outer = std::ranges::begin(source);
        if (outer == std::ranges::end(source)) {
            return TryResult<T>{T{}, false};
        }
        if (!has_first(*outer)) {
            return TryResult<T>{T{}, false};
        }
        return TryResult<T>{first(*outer), true};
    }
}

template <typename KeyType, typename ValueType>
    requires ffirst_detail::FirstAdmittedInner<KeyType>
[[nodiscard]] constexpr auto try_ffirst(const MapEntry<KeyType, ValueType>& entry) noexcept
    -> TryResult<std::remove_cvref_t<decltype(ffirst(entry))>> {
    using T = std::remove_cvref_t<decltype(ffirst(entry))>;
    if (!has_first(entry.key)) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{first(entry.key), true};
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T>)
constexpr auto try_ffirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::try_ffirst: expected an outer collection or producer whose nested result admits first.");
}

} // namespace cljonic::core
