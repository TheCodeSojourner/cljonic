#pragma once

#include <concepts>
#include <cstddef>
#include <ranges>
#include <type_traits>

#include <cljonic-concepts.hpp>

namespace cljonic::core {

namespace nth_detail {

template <typename Source>
using value_type = std::remove_cvref_t<std::ranges::range_value_t<const Source>>;

template <typename Source, typename Index>
concept Admissible = concepts_detail::ProducerCount<Index> && concepts::CljonicSource<Source> &&
                     concepts::NothrowCollectionElement<value_type<Source>>;

template <typename Source, typename Index, typename Fallback>
concept FallbackAdmissible =
    Admissible<Source, Index> && concepts::SafeImplicitConversion<value_type<Source>, Fallback>;

template <typename T>
struct LookupResult {
    bool found;
    T value;
};

template <typename Index>
constexpr auto normalized_index(const Index index) noexcept -> LookupResult<std::size_t> {
    using I = std::remove_cvref_t<Index>;
    if constexpr (std::signed_integral<I>) {
        if (index < 0) {
            if (std::is_constant_evaluated()) {
                __builtin_unreachable();
            }
            return LookupResult<std::size_t>{.found = false, .value = 0U};
        }
    }
    return LookupResult<std::size_t>{.found = true, .value = static_cast<std::size_t>(index)};
}

template <typename Source>
constexpr auto observe_at(const Source& source, const std::size_t normalized) noexcept
    -> LookupResult<value_type<Source>> {
    using T = value_type<Source>;
    auto current = std::ranges::begin(source);
    const auto end = std::ranges::end(source);
    for (std::size_t position = 0U; position < normalized && current != end; ++position, ++current) {
    }
    if (current == end) {                                     // LCOV_EXCL_LINE
        return LookupResult<T>{.found = false, .value = T{}}; // LCOV_EXCL_LINE
    }
    return LookupResult<T>{.found = true, .value = static_cast<T>(*current)};
}

template <typename Source>
constexpr auto at(const Source& source, const std::size_t normalized) noexcept -> LookupResult<value_type<Source>> {
    const auto count = source.count();
    if (std::is_constant_evaluated() && normalized >= count) {
        __builtin_unreachable();
    }
    if (normalized >= count) {
        return LookupResult<value_type<Source>>{.found = false, .value = value_type<Source>{}};
    }
    return observe_at(source, normalized);
}

template <typename Source, typename Index>
constexpr auto lookup(const Source& source, const Index index) noexcept -> LookupResult<value_type<Source>> {
    const auto normalized = normalized_index(index);
    return normalized.found ? at(source, normalized.value)
                            : LookupResult<value_type<Source>>{.found = false, .value = value_type<Source>{}};
}

} // namespace nth_detail

/** \anchor Nth
 * The \b nth free function returns the element at a zero-based index in a cljonic collection or producer.
 *
 * The two-argument form returns the element type's default value for a negative or out-of-bounds index. The
 * three-argument form returns a supplied fallback. Compile-time-known invalid indexes produce a targeted diagnostic.
 * Map and Set traversal order is semantically unordered; Queue preserves FIFO order and String yields characters.
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(10, 20, 30);
  constexpr auto text = string("ab");
  static_assert(equal(nth(values, 1), 20));
  static_assert(equal(nth(text, 0), 'a'));

  const auto runtime_index = 2;
  const auto runtime_source = range(10, 13);
  const auto runtime_result = nth(runtime_source, runtime_index);
  const auto fallback_result = nth(runtime_source, 9, -1);
  return equal(runtime_result, 12) && equal(fallback_result, -1) ? 0 : 1;
}
~~~~~
 */
template <typename Source, typename Index>
    requires nth_detail::Admissible<Source, Index>
[[nodiscard]] constexpr auto nth(const Source& source, const Index index) noexcept -> nth_detail::value_type<Source> {
    const auto result = nth_detail::lookup(source, index);
    return result.found ? result.value : nth_detail::value_type<Source>{};
}

template <typename Source, typename Index, typename Fallback>
    requires nth_detail::FallbackAdmissible<Source, Index, Fallback>
[[nodiscard]] constexpr auto nth(const Source& source, const Index index, const Fallback& fallback) noexcept
    -> nth_detail::value_type<Source> {
    const auto result = nth_detail::lookup(source, index);
    return result.found ? result.value : static_cast<nth_detail::value_type<Source>>(fallback);
}

template <typename Source, typename Index>
    requires(!nth_detail::Admissible<Source, Index>)
constexpr auto nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index>,
                  "cljonic::nth: expected a cljonic source and a non-boolean, non-character integral index.");
}

template <typename Source, typename Index, typename Fallback>
    requires(!nth_detail::FallbackAdmissible<Source, Index, Fallback>)
constexpr auto nth([[maybe_unused]] const Source& source, [[maybe_unused]] const Index index,
                   [[maybe_unused]] const Fallback& fallback) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source, Index, Fallback>,
                  "cljonic::nth: the fallback must safely convert to the source element type.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U && sizeof...(Args) != 3U)
constexpr auto nth([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::nth: expected a cljonic source, an integral index, and an optional fallback.");
}

} // namespace cljonic::core
