#pragma once

#include <algorithm>
#include <tuple>
#include <utility>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::concepts_detail {

template <typename F, typename... Sources>
concept MapvCallable = concepts_detail::MapCallable<F, Sources...>;

template <typename F, typename... Sources>
using MapvResultType = MapResultType<F, Sources...>;

template <typename... Sources>
inline constexpr std::size_t MapvResultCapacity = MapResultCapacity<Sources...>;

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor MapvFunction
 * The \b mapv free function eagerly applies a callback to corresponding elements of one or more admitted cljonic
 * sources and returns a bounded owning Vector.
 *
 * Traversal stops at the first exhausted source. Map and Set traversal order is semantically unordered. The callback
 * and source admission rules follow map.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto add_values = [](const auto lhs, const auto rhs) noexcept {
    return add(lhs, rhs);
  };
  constexpr auto left = vector(1, 2, 3);
  constexpr auto right = vector(10, 20);
  constexpr auto result = mapv(add_values, left, right);
  static_assert(equal(result, vector(11, 22)));

  auto empty = vector<int>();
  const auto shortest = mapv(add_values, left, empty);

  const auto runtime_left = vector(4, 5);
  const auto runtime_right = range(10, 13, 1);
  const auto runtime_result = mapv(add_values, runtime_left, runtime_right);
  return equal(shortest, vector<int>()) && equal(runtime_result, vector(14, 16))
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename... Sources>
    requires concepts_detail::MapvCallable<F, Sources...>
[[nodiscard]] constexpr auto mapv(const F& callback, const Sources&... sources) noexcept
    -> Vector<concepts_detail::MapvResultType<F, Sources...>,
              concepts_detail::MapvResultCapacity<std::remove_cvref_t<Sources>...>> {
    using Result = concepts_detail::MapvResultType<F, Sources...>;
    constexpr std::size_t capacity = concepts_detail::MapvResultCapacity<std::remove_cvref_t<Sources>...>;
    Vector<Result, capacity> result{};

    const std::size_t observed = std::min({
        static_cast<std::size_t>(sources.count())...,
        static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
    });
    auto iterators =
        std::tuple<std::ranges::iterator_t<const std::remove_cvref_t<Sources>>...>{std::ranges::begin(sources)...};

    for (std::size_t index = 0U; index < observed; ++index) {
        Result value =
            std::apply([&callback](const auto&... iterator) { return std::invoke(callback, *iterator...); }, iterators);
        result = result.conj(value);
        std::apply([](auto&... iterator) { (++iterator, ...); }, iterators);
    }
    return result;
}

template <typename F, typename... Sources>
    requires(sizeof...(Sources) == 0)
constexpr auto mapv([[maybe_unused]] const F& callback) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Sources...>,
                  "cljonic::mapv: expected one nothrow callback followed by one or more admitted cljonic sources.");
}

template <typename F, typename... Sources>
    requires(sizeof...(Sources) > 0 && !concepts_detail::MapvCallable<F, Sources...>)
constexpr auto mapv([[maybe_unused]] const F& callback, [[maybe_unused]] const Sources&... sources) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Sources...>,
                  "cljonic::mapv: expected one nothrow callback followed by one or more admitted cljonic sources.");
}

} // namespace cljonic::core
