#pragma once

#include <cstddef>
#include <ranges>

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {

namespace frequencies_detail {

template <typename Source>
concept FrequenciesSource =
    concepts::CljonicSource<Source> &&
    concepts::NothrowStableEqualityComparable<std::ranges::range_value_t<const Source>> &&
    (concepts::CljonicVector<Source> || concepts::CljonicMap<Source> || concepts::CljonicSet<Source> ||
     concepts::CljonicQueue<Source> || concepts::CljonicString<Source> ||
     (concepts::CljonicProducer<Source> &&
      (concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::range ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::repeat ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::cycle ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::iterate ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::repeatedly ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::take_while ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::drop_while ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::dedupe ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::distinct ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::flatten ||
       concepts_detail::producer_kind_of_v<Source> == concepts_detail::producer_kind::map)));

template <typename Source>
constexpr auto diagnose_frequencies_source() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source>,
                  "cljonic::frequencies: expected exactly one cljonic source: a Vector, Map, Set, Queue, or String "
                  "collection, or an admitted Range, Repeat, Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, "
                  "Dedupe, Distinct, or Flatten producer. Source elements must have stable, non-throwing equality "
                  "and be usable as Map keys.");
}

template <typename... Args>
constexpr auto diagnose_frequencies_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::frequencies: expected exactly one cljonic source.");
}

} // namespace frequencies_detail

/** \anchor Frequencies
 * The \b frequencies free function returns a bounded owning Map from each distinct observed source element to its
 * occurrence count. It accepts a \ref Vector "Vector", \ref Map "Map", \ref Set "Set", \ref Queue "Queue", or \ref
 * String "String", or an admitted \ref Range "Range", \ref Repeat "Repeat", \ref Cycle "Cycle", \ref Iterate
 * "Iterate", \ref Repeatedly "Repeatedly", \ref TakeWhile "TakeWhile", \ref DropWhile "DropWhile", \ref Dedupe
 * "Dedupe", \ref Distinct "Distinct", or \ref Flatten "Flatten" producer.
 *
 * The result key type is the source element type and the count type is \c std::size_t. Capacity equals the source's
 * observable-count bound, saturated at \c CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE. Map and Set traversal order
 * remains semantically unordered. The source is preserved and the operation performs no heap allocation, throws, or
 * RTTI.
 *
 * Source elements require stable, non-throwing equality and storage suitable for Map keys. MapEntry inputs,
 * floating-point elements, external ranges and containers, arrays, scalars, and unsupported sources are rejected.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto counts = frequencies(vector(1, 2, 1, 3, 1));
  static_assert(counts(1) == 3);
  static_assert(counts(2) == 1);
  static_assert(counts(3) == 1);
  static_assert(count(counts) == 3);

  constexpr auto letters = frequencies(string<11>("mississippi"));
  static_assert(letters('m') == 1);
  static_assert(letters('i') == 4);
  static_assert(letters('s') == 4);
  static_assert(letters('p') == 2);

  constexpr auto empty_frequencies = frequencies(vector<int, 10>());
  static_assert(count(empty_frequencies) == 0);

  const int runtime_one = 1;
  const int runtime_two = 2;
  const auto runtime =
      frequencies(vector(runtime_one, runtime_two, runtime_one));
  return runtime(runtime_one) == 2 && runtime(runtime_two) == 1 &&
                 count(runtime) == 2
             ? 0
             : 1;
}
~~~~~
 */
template <typename Source>
    requires frequencies_detail::FrequenciesSource<Source>
[[nodiscard]] constexpr auto frequencies(const Source& source) noexcept
    -> Map<std::ranges::range_value_t<const Source>, std::size_t, concepts_detail::SourceResultCapacity<Source>> {
    using Element = std::ranges::range_value_t<const Source>;
    constexpr auto capacity = concepts_detail::SourceResultCapacity<Source>;
    Map<Element, std::size_t, capacity> result{};
    for (const auto& element : source) {
        const auto previous = result(element, std::size_t{0});
        result = result.assoc(element, previous + 1U);
        if (result.count() == capacity) {
            break;
        }
    }
    return result;
}

template <typename Source>
    requires concepts::CljonicSource<Source> && (!frequencies_detail::FrequenciesSource<Source>)
constexpr auto frequencies([[maybe_unused]] const Source& source) noexcept -> void {
    frequencies_detail::diagnose_frequencies_source<Source>();
}

template <typename Source>
    requires(!concepts::CljonicSource<Source>)
constexpr auto frequencies([[maybe_unused]] const Source& source) noexcept -> void {
    frequencies_detail::diagnose_frequencies_source<Source>();
}

template <typename... Args>
    requires(sizeof...(Args) != 1)
constexpr auto frequencies([[maybe_unused]] const Args&... args) noexcept -> void {
    frequencies_detail::diagnose_frequencies_arity<Args...>();
}

} // namespace cljonic::core
