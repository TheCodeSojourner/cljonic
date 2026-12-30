#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto mapcat_probe() noexcept -> bool {
    constexpr auto repeated = [](const auto value) noexcept { return cljonic::core::repeat(2, value); };
    constexpr auto constexpr_result = cljonic::core::mapcat(repeated, cljonic::core::vector(1, 2, 3));
    static_assert(cljonic::core::equal(cljonic::core::count(constexpr_result), 6U));
    static_assert(cljonic::core::equal(constexpr_result, cljonic::core::vector(1, 1, 2, 2, 3, 3)));

    volatile int runtime_base_raw = 7;
    const int runtime_base = runtime_base_raw;
    const auto source = cljonic::core::vector(runtime_base, runtime_base + 1);
    const auto result = cljonic::core::mapcat(
        [](const auto value) noexcept { return cljonic::core::vector(value, cljonic::core::add(value, 1)); }, source);
    const auto repeated_result = cljonic::core::mapcat(
        [](const auto value) noexcept { return cljonic::core::vector(value, cljonic::core::add(value, 1)); }, source);

    return cljonic::core::equal(cljonic::core::count(result), 4U) &&
           cljonic::core::equal(result, cljonic::core::vector(7, 8, 8, 9)) &&
           cljonic::core::equal(repeated_result, cljonic::core::vector(7, 8, 8, 9)) && source.count() == 2U;
}

} // namespace cljonic::no_heap::probes
