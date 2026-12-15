#pragma once

#include <ranges>
#include <tuple>
#include <utility>

#include <cljonic-collection-map.hpp>
#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {

namespace group_by_detail {

template <typename Source>
concept GroupBySource =
    concepts::CljonicSource<Source> &&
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

template <typename F, typename Source>
inline constexpr bool group_by_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameters<std::decay_t<F>>::type;
        if constexpr (std::tuple_size_v<Params> < 1) {
            return false;
        } else {
            return concepts::SafeImplicitConversion<std::tuple_element_t<0, Params>,
                                                    std::ranges::range_value_t<const Source>>;
        }
    }
}();

template <typename F, typename Source>
concept GroupByCallable =
    GroupBySource<Source> && std::copy_constructible<std::decay_t<F>> &&
    std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> &&
    concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>> &&
    concepts::NothrowStableEqualityComparable<
        std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>> &&
    group_by_parameters_safe_v<F, Source>;

template <typename F, typename Source>
using GroupByKey = std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>;

template <typename F, typename Source>
using GroupByElement = std::ranges::range_value_t<const Source>;

} // namespace group_by_detail

/** \anchor GroupBy
 * The \b group_by free function invokes a callback for each observed source element and groups the corresponding
 * elements by callback key. It accepts a callback first and a \ref Vector "Vector", \ref Map "Map", \ref Set "Set",
 * \ref Queue "Queue", or \ref String "String" collection, or an admitted \ref Range "Range", \ref Repeat "Repeat",
 * \ref Cycle "Cycle", \ref Iterate "Iterate", \ref Repeatedly "Repeatedly", \ref TakeWhile "TakeWhile", \ref DropWhile
 * "DropWhile", \ref Dedupe "Dedupe", \ref Distinct "Distinct", or \ref Flatten "Flatten" producer second.
 *
 * The result is an owning bounded \ref Map "Map" whose values are owning bounded \ref Vector "Vector" groups. Both
 * capacities equal the source's observable-count bound, saturated at \c
 * CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE. Elements in each Vector preserve source observation order. Map and
 * Set source traversal remains semantically unordered.
 *
 * The callback must be copy-constructible and invoke without throwing. Callback keys require stable, non-throwing
 * equality and no-throwing storage. Source elements require no-throwing storage. External ranges and containers,
 * arrays, scalars, MapEntry sources, unsupported callbacks or elements, and unsuitable callback keys are rejected.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto even = [](const auto value) noexcept {
    return is_even(value);
  };
  constexpr auto values = vector(1, 2, 3, 4, 5);
  constexpr auto groups = group_by(even, values);
  constexpr auto callable_keys =
      hash_map<int, int, 5>(1, 1, 2, 1, 3, 2, 4, 2, 5, 3);
  constexpr auto callable_groups = group_by(callable_keys, values);
  static_assert(equal(count(callable_groups(1)), std::size_t{2}));
  static_assert(equal(count(callable_groups(2)), std::size_t{2}));
  static_assert(equal(count(groups(true)), std::size_t{2}));
  static_assert(equal(groups(true)(0), 2));
  static_assert(equal(groups(true)(1), 4));
  static_assert(equal(count(groups(false)), std::size_t{3}));
  static_assert(equal(groups(false)(0), 1));
  static_assert(equal(groups(false)(2), 5));

  constexpr auto empty_groups = group_by(even, Vector<int, 0>{});
  static_assert(equal(count(empty_groups), std::size_t{0}));

  constexpr auto queue_groups = group_by(even, queue(1, 2, 3));
  static_assert(equal(count(queue_groups(true)), std::size_t{1}));
  static_assert(equal(count(queue_groups(false)), std::size_t{2}));

  constexpr auto set_groups = group_by(even, hash_set(1, 2, 3));
  static_assert(equal(count(set_groups), std::size_t{2}));

  constexpr auto map_groups = group_by(
      [](const MapEntry<int, int> &entry) noexcept { return entry.key; },
      hash_map(1, 10, 2, 20));
  static_assert(equal(count(map_groups), std::size_t{2}));

  const int runtime_value = 6;
  const auto runtime_source = vector(runtime_value, 7, 8);
  const auto runtime_groups = group_by(even, runtime_source);
  return count(runtime_groups(true)) == 2 && runtime_groups(true)(0) == 6 &&
                 runtime_groups(false)(0) == 7 && count(runtime_source) == 3
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires group_by_detail::GroupByCallable<F, Source>
[[nodiscard]] constexpr auto group_by(const F& callback, const Source& source) noexcept
    -> Map<group_by_detail::GroupByKey<F, Source>,
           Vector<group_by_detail::GroupByElement<F, Source>, concepts_detail::SourceResultCapacity<Source>>,
           concepts_detail::SourceResultCapacity<Source>> {
    using Key = group_by_detail::GroupByKey<F, Source>;
    using Element = group_by_detail::GroupByElement<F, Source>;
    constexpr auto capacity = concepts_detail::SourceResultCapacity<Source>;
    using Group = Vector<Element, capacity>;
    Map<Key, Group, capacity> result{};

    for (const auto& element : source) {
        const Key key = std::invoke(callback, element);
        const Group previous = result(key, Group{});
        const Group updated = previous.conj(element);
        result = result.assoc(key, updated);
    }
    return result;
}

template <typename F, typename Source>
    requires(!group_by_detail::GroupByCallable<F, Source>)
constexpr auto group_by([[maybe_unused]] const F& callback, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::group_by: expected a callback followed by exactly one cljonic source: a pure, "
                  "non-allocating, non-throwing callback followed by a Vector, Map, Set, Queue, or String collection, "
                  "or an admitted Range, Repeat, "
                  "Cycle, Iterate, Repeatedly, TakeWhile, DropWhile, Dedupe, Distinct, or Flatten producer. Callback "
                  "keys must have stable, non-throwing equality and storage; source elements must have no-throwing "
                  "storage.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto group_by([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::group_by: expected exactly a callback and one cljonic source.");
}

} // namespace cljonic::core
