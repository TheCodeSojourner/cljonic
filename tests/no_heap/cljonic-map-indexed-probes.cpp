#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto map_indexed_probe() noexcept -> bool {
    constexpr auto constexpr_source = cljonic::core::vector(10, 20, 30);
    constexpr auto constexpr_result = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        constexpr_source);
    static_assert(cljonic::core::count(constexpr_result) == 3U);
    static_assert(constexpr_result.is_finite());
    static_assert(cljonic::core::equal(constexpr_result, cljonic::core::vector(10, 21, 32)));
    static_assert(cljonic::core::equal(next(constexpr_result), cljonic::core::vector(21, 32)));

    constexpr auto constexpr_empty = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        cljonic::Vector<int, 0>{});
    static_assert(cljonic::core::count(constexpr_empty) == 0U);
    static_assert(cljonic::core::is_empty(constexpr_empty));

    volatile int base_raw = 4;
    const int base = base_raw;
    const auto source = cljonic::core::vector(base, cljonic::core::add(base, 1), cljonic::core::add(base, 2));
    const auto result = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        source);
    const auto repeated = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        source);
    const auto range_result = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        cljonic::core::range(10, 13, 1));
    const auto map_source = cljonic::core::hash_map(1, 10, 2, 20);
    const auto map_result = cljonic::core::map_indexed(
        [](const auto index, const auto entry) noexcept -> decltype(entry.value) {
            return static_cast<decltype(entry.value)>(index) + entry.value;
        },
        map_source);
    const auto set_source = cljonic::core::hash_set(1, 2);
    const auto set_result = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        set_source);
    const auto empty_result = cljonic::core::map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
            return static_cast<decltype(value)>(index) + value;
        },
        cljonic::Vector<int, 0>{});
    const auto zero_capacity_source = cljonic::core::vector(base);

    return cljonic::core::count(result) == 3U && cljonic::core::equal(result, cljonic::core::vector(4, 6, 8)) &&
           cljonic::core::equal(next(result), cljonic::core::vector(6, 8)) && cljonic::core::count(repeated) == 3U &&
           cljonic::core::equal(repeated, cljonic::core::vector(4, 6, 8)) && cljonic::core::count(range_result) == 3U &&
           cljonic::core::count(map_result) == 2U && cljonic::core::count(set_result) == 2U &&
           cljonic::core::count(empty_result) == 0U && cljonic::core::is_empty(empty_result) &&
           cljonic::core::count(cljonic::core::map_indexed(
               [](const auto, const auto value) noexcept -> decltype(value) { return value; }, zero_capacity_source)) ==
               1U &&
           source.count() == 3U && map_source.count() == 2U;
}

} // namespace cljonic::no_heap::probes
