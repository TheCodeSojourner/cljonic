#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>
#include <cljonic-count.hpp>

namespace cljonic::core {

/** \anchor MergeWithFunction
 * The \b merge_with free function merges one or more Maps from left to right. Keys that occur only once are copied.
 * When a key occurs in a later Map, a non-throwing callback combines the accumulated value and the later value.
 *
 * The callback is the first argument. Source Maps remain unchanged. The result is an owning bounded Map with the first
 * Map's key and value domains. Later keys and values must safely and losslessly construct in those domains. Duplicate
 * processing is left-to-right; Map traversal order is semantically unordered.
 *
 * With no Maps, call \c merge_with<K, V, Capacity>(callback) to return an empty owning Map in the explicitly named key
 * and value domains.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto add_values = [](const auto lhs, const auto rhs) noexcept {
    return lhs + rhs;
  };
  constexpr auto left = hash_map(1, 10, 2, 20);
  constexpr auto right = hash_map(1, 3, 3, 30);
  constexpr auto merged = merge_with(add_values, left, right);
  static_assert(equal(merged(1), 13));
  static_assert(equal(merged(2), 20));
  static_assert(equal(merged(3), 30));
  static_assert(equal(count(merged), 3U));

  constexpr auto empty = merge_with<int, int, 4>(add_values);
  static_assert(is_empty(empty));

  const auto runtime_left = hash_map(4, 40, 5, 50);
  const auto runtime_right = hash_map(4, 7, 6, 60);
  const auto runtime = merge_with(add_values, runtime_left, runtime_right);
  return equal(runtime(4), 47) && equal(runtime(5), 50) && equal(runtime(6), 60)
             ? 0
             : 1;
}
~~~~~
 */

namespace merge_with_detail {

template <typename F, typename V>
inline constexpr bool merge_with_parameters_safe_v = [] constexpr {
    using Parameters = concepts_detail::CallableParameters<std::decay_t<F>>::type;
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else if constexpr (std::tuple_size_v<Parameters> < 2U) {
        return false;
    } else {
        return concepts::SafeImplicitConversion<std::tuple_element_t<0U, Parameters>, V> &&
               concepts::SafeImplicitConversion<std::tuple_element_t<1U, Parameters>, V>;
    }
}();

template <typename F, typename K, typename V>
concept MergeWithCallable =
    std::copy_constructible<std::decay_t<F>> && std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, const V&, const V&> && concepts::NothrowCollectionElement<V> &&
    concepts::NothrowStableEqualityComparable<K> && merge_with_parameters_safe_v<F, V> &&
    concepts::NothrowElementConstruction<V, std::invoke_result_t<const std::decay_t<F>&, const V&, const V&>>;

template <typename K, typename V, typename Map>
concept MergeWithLaterMap =
    concepts::CljonicMap<Map> && concepts::NothrowElementConstruction<K, typename std::remove_cvref_t<Map>::key_type> &&
    concepts::NothrowElementConstruction<V, typename std::remove_cvref_t<Map>::mapped_type>;

template <typename K, typename V, typename... Maps>
concept MergeWithMapPack = (MergeWithLaterMap<K, V, Maps> && ...);

template <typename... Maps>
constexpr auto merge_with_capacity() noexcept -> std::size_t {
    std::size_t result = 0U;
    ((result =
          std::min(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE, result + std::remove_cvref_t<Maps>::capacity())),
     ...);
    return result;
}

template <typename F, typename K, typename V, std::size_t Capacity, typename Source>
constexpr auto merge_with_one(Map<K, V, Capacity>& result, const F& callback, const Source& source) noexcept -> void {
    for (const auto& entry : source) {
        const K key = static_cast<K>(entry.key);
        const V latter = static_cast<V>(entry.value);
        if (result.contains(key)) {
            const V combined = static_cast<V>(std::invoke(callback, result(key), latter));
            result = result.assoc(key, combined);
        } else {
            result = result.assoc(key, latter);
        }
    }
}

} // namespace merge_with_detail

template <typename F, typename K, typename V, std::size_t Capacity, typename... RestMaps>
    requires merge_with_detail::MergeWithCallable<F, K, V> && merge_with_detail::MergeWithMapPack<K, V, RestMaps...>
[[nodiscard]] constexpr auto merge_with(const F& callback, const Map<K, V, Capacity>& first,
                                        const RestMaps&... rest) noexcept
    -> Map<K, V, merge_with_detail::merge_with_capacity<Map<K, V, Capacity>, RestMaps...>()> {
    constexpr auto result_capacity = merge_with_detail::merge_with_capacity<Map<K, V, Capacity>, RestMaps...>();
    Map<K, V, result_capacity> result{};

    for (const auto& entry : first) {
        result = result.assoc(entry.key, entry.value);
    }

    (merge_with_detail::merge_with_one(result, callback, rest), ...);
    return result;
}

template <typename K, typename V, std::size_t Capacity = 0U, typename F>
    requires merge_with_detail::MergeWithCallable<F, K, V>
[[nodiscard]] constexpr auto merge_with(const F& callback) noexcept -> Map<K, V, Capacity> {
    static_cast<void>(callback);
    return Map<K, V, Capacity>{};
}

template <typename F, typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto merge_with([[maybe_unused]] const F& callback) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F>,
                  "cljonic::merge_with: zero-Map calls require explicit key, value, and capacity template "
                  "arguments, for example merge_with<K, V, Capacity>(callback).");
}

template <typename F, typename... Args>
    requires(sizeof...(Args) >= 1U && !(sizeof...(Args) == 1U && (concepts::CljonicMap<Args> && ...)))
constexpr auto merge_with([[maybe_unused]] const F& callback, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Args...>,
                  "cljonic::merge_with: expected a nothrow callback followed by one or more admitted cljonic Maps.");
}

} // namespace cljonic::core
