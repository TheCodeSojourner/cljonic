#pragma once

#include <cljonic-ffirst.hpp>
#include <cljonic-has-first.hpp>

namespace cljonic::core {

/** \anchor HasFfirst
 * The \b has_ffirst free function reports whether both successive \ref First "first" accesses in `ffirst` have an
 * observable value. An empty outer collection or producer returns false; otherwise the observed first value is checked
 * with \ref HasFirst "has_first". For producers, the outer first value and its presence are determined by one
 * observation, so the producer is not traversed a second time to retrieve it. A `MapEntry` always has an outer first
 * value (its key), and that key is checked when admitted by `first`.
 *
 * Producer callbacks follow the existing `first` and `has_first` observation rules. A zero observation limit invokes
 * no callbacks. The operation does not count or materialize either input and preserves value-owned state.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector(vector(10, 20));
   constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
   constexpr auto empty_inner = vector(Vector<int, 0>{});
   constexpr auto entry = map_entry(vector(10, 20), 30);
   static_assert(has_ffirst(nested));
   static_assert(!has_ffirst(empty_outer));
   static_assert(!has_ffirst(empty_inner));
   static_assert(has_ffirst(entry));

   // Runtime demonstration.
   const int runtime_value = 40;
   const auto runtime_nested = vector(vector(runtime_value, runtime_value + 1));
   const auto runtime_empty = Vector<Vector<int, 2>, 1>{};
   auto callback_calls = 0;
   const auto generated =
       repeatedly(1, [&callback_calls, runtime_value]() noexcept {
         ++callback_calls;
         return vector(runtime_value, runtime_value + 1);
       });
   const bool generated_result = has_ffirst(generated);
   const bool callback_result =
       CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U
           ? !generated_result && callback_calls == 0
           : generated_result && callback_calls == 1;
   return has_ffirst(runtime_nested) && !has_ffirst(runtime_empty) &&
                  callback_result
              ? 0
              : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires ffirst_detail::FirstAdmittedInner<typename C::value_type>
[[nodiscard]] constexpr auto has_ffirst(const C& collection) noexcept -> bool {
    const auto current = collection.begin();
    if (current == collection.end()) {
        return false;
    }
    return has_first(*current);
}

/** Reports whether the first observable producer value itself has a first observable value. */
template <concepts::CljonicProducer P>
    requires ffirst_detail::FirstAdmittedInner<typename P::value_type>
[[nodiscard]] constexpr auto has_ffirst(const P& producer) noexcept -> bool {
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        return false;
    } else {
        const auto current = std::ranges::begin(producer);
        if (current == std::ranges::end(producer)) {
            return false;
        }
        return has_first(*current);
    }
}

/** Reports whether a MapEntry key admitted by first has a first observable value. */
template <typename KeyType, typename ValueType>
    requires ffirst_detail::FirstAdmittedInner<KeyType>
[[nodiscard]] constexpr auto has_ffirst([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> bool {
    return has_first(entry.key);
}

template <concepts::SequenceableCollection C>
    requires(!ffirst_detail::FirstAdmittedInner<typename C::value_type>)
constexpr auto has_ffirst([[maybe_unused]] const C& collection) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_ffirst: expected a collection whose first value is admitted by first.");
}

template <concepts::CljonicProducer P>
    requires(!ffirst_detail::FirstAdmittedInner<typename P::value_type>)
constexpr auto has_ffirst([[maybe_unused]] const P& producer) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>,
                  "cljonic::has_ffirst: expected a producer whose first value is admitted by first.");
}

template <typename KeyType, typename ValueType>
    requires(!ffirst_detail::FirstAdmittedInner<KeyType>)
constexpr auto has_ffirst([[maybe_unused]] const MapEntry<KeyType, ValueType>& entry) noexcept -> void {
    static_assert(concepts_detail::dependent_false<MapEntry<KeyType, ValueType>>,
                  "cljonic::has_ffirst: expected a MapEntry key admitted by first.");
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T> &&
             !concepts_detail::is_cljonic_map_entry_v<T>)
constexpr auto has_ffirst([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::has_ffirst: expected one cljonic collection, producer, or MapEntry whose nested first "
                  "value is admitted by first.");
}

} // namespace cljonic::core
