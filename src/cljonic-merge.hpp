#pragma once

#include <cstddef>
#include <tuple>
#include <utility>

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::concepts_detail {

template <typename MapType>
struct merge_map_traits;

template <typename Key, typename Value, std::size_t Capacity>
struct merge_map_traits<cljonic::Map<Key, Value, Capacity>> {
    using key_type = Key;
    using mapped_type = Value;
    static constexpr std::size_t capacity = Capacity;
};

template <typename First, typename... Rest>
struct merge_factory_types {
    using key_type = merge_map_traits<std::remove_cvref_t<First>>::key_type;
    using value_type = merge_map_traits<std::remove_cvref_t<First>>::mapped_type;
};

template <typename Key, typename Value, typename Map>
constexpr bool merge_map_arguments_are_nothrow_v =
    concepts::NothrowElementConstruction<Key, typename merge_map_traits<std::remove_cvref_t<Map>>::key_type> &&
    concepts::NothrowElementConstruction<Value, typename merge_map_traits<std::remove_cvref_t<Map>>::mapped_type>;

template <typename Key, typename Value, typename... Maps>
constexpr bool merge_all_map_arguments_are_nothrow_v = (merge_map_arguments_are_nothrow_v<Key, Value, Maps> && ...);

template <typename Map>
constexpr std::size_t merge_map_capacity_v = merge_map_traits<std::remove_cvref_t<Map>>::capacity;

template <typename... Maps>
constexpr std::size_t merge_capacity_v = (merge_map_capacity_v<Maps> + ... + 0U);

template <typename Key, typename Value, typename... Maps>
constexpr bool merge_deduced_arguments_v =
    (concepts::CljonicMap<std::remove_cvref_t<Maps>> && ...) && sizeof...(Maps) > 0U &&
    concepts::NothrowStableEqualityComparable<Key>&& concepts::NothrowCollectionElement<Value>&&
            merge_all_map_arguments_are_nothrow_v<Key, Value, Maps...>&& merge_capacity_v<Maps...> <=
        CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;

template <typename Key, typename Value, std::size_t Capacity, typename... Maps>
constexpr bool merge_explicit_arguments_v =
    (concepts::CljonicMap<std::remove_cvref_t<Maps>> && ...) && concepts::NothrowStableEqualityComparable<Key> &&
    concepts::NothrowCollectionElement<Value> && !concepts_detail::is_std_variant_v<Key> &&
    Capacity <= CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE &&
    merge_all_map_arguments_are_nothrow_v<Key, Value, Maps...> && merge_capacity_v<Maps...> <= Capacity;

template <typename Key, typename Value, std::size_t Capacity>
constexpr bool merge_explicit_empty_arguments_v =
    Capacity <= CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE && concepts::NothrowStableEqualityComparable<Key> &&
    concepts::NothrowCollectionElement<Value> && !concepts_detail::is_std_variant_v<Key>;

template <typename Key, typename Value, std::size_t Capacity, typename Map, typename... Rest>
[[nodiscard]] constexpr auto merge_build_result(cljonic::Map<Key, Value, Capacity> result, const Map& map,
                                                const Rest&... rest) noexcept -> cljonic::Map<Key, Value, Capacity> {
    for (const auto& entry : map) {
        result = result.assoc(Key{entry.key}, Value{entry.value});
    }
    if constexpr (sizeof...(Rest) > 0U) {
        return merge_build_result<Key, Value, Capacity>(result, rest...);
    }
    return result;
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor MergeFunction
 * The \b merge free function conjoins one or more Maps in left-to-right argument order. A key from a later Map
 * replaces the earlier mapping for that key; the source Maps remain unchanged. The result is a bounded owning Map.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto first = hash_map(1, 10, 2, 20);
  constexpr auto second = hash_map(2, 200, 3, 30);
  constexpr auto merged = merge(first, second);
  static_assert(merged(1) == 10);
  static_assert(merged(2) == 200);
  static_assert(merged(3) == 30);
  static_assert(count(first) == 2);
  static_assert(count(second) == 2);

  constexpr auto empty = merge<int, int, 4>();
  static_assert(is_empty(empty));
  return 0;
}
~~~~~
 */
template <typename... Maps>
    requires(cljonic::concepts_detail::merge_deduced_arguments_v<
             typename cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::key_type,
             typename cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::value_type,
             std::remove_cvref_t<Maps>...>)
[[nodiscard]] constexpr auto merge(const Maps&... maps)
    -> cljonic::Map<typename cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::key_type,
                    typename cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::value_type,
                    cljonic::concepts_detail::merge_capacity_v<std::remove_cvref_t<Maps>...>> {
    using Key = cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::key_type;
    using Value = cljonic::concepts_detail::merge_factory_types<std::remove_cvref_t<Maps>...>::value_type;
    constexpr std::size_t Capacity = cljonic::concepts_detail::merge_capacity_v<std::remove_cvref_t<Maps>...>;
    return cljonic::concepts_detail::merge_build_result<Key, Value, Capacity>(cljonic::Map<Key, Value, Capacity>{},
                                                                              maps...);
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto merge([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Args...>,
                  "cljonic::merge: an untyped call requires at least one Map; use merge<K, V, Capacity>() for an "
                  "empty typed Map.");
}

template <typename Arg, typename... Rest>
    requires(!cljonic::concepts::CljonicMap<std::remove_cvref_t<Arg>> ||
             (!cljonic::concepts::CljonicMap<std::remove_cvref_t<Rest>> || ...))
constexpr auto merge([[maybe_unused]] const Arg& arg, [[maybe_unused]] const Rest&... rest) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Arg, Rest...>,
                  "cljonic::merge: every argument must be a cljonic Map.");
}

template <typename Key, typename Value, std::size_t Capacity>
    requires(cljonic::concepts_detail::merge_explicit_empty_arguments_v<Key, Value, Capacity>)
[[nodiscard]] constexpr auto merge() noexcept -> cljonic::Map<Key, Value, Capacity> {
    return cljonic::Map<Key, Value, Capacity>{};
}

template <typename Key, typename Value, std::size_t Capacity, typename... Maps>
    requires(cljonic::concepts_detail::merge_explicit_arguments_v<Key, Value, Capacity, std::remove_cvref_t<Maps>...> &&
             sizeof...(Maps) > 0U)
[[nodiscard]] constexpr auto merge(const Maps&... maps) noexcept -> cljonic::Map<Key, Value, Capacity> {
    return cljonic::concepts_detail::merge_build_result<Key, Value, Capacity>(cljonic::Map<Key, Value, Capacity>{},
                                                                              maps...);
}

} // namespace cljonic::core
