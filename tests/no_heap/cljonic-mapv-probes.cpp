#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto mapv_probe() noexcept -> bool {
    constexpr auto constexpr_result =
        cljonic::core::mapv([](int lhs, int rhs) noexcept { return lhs + rhs; }, cljonic::core::vector(1, 2, 3),
                            cljonic::core::vector(10, 20));
    static_assert(cljonic::core::count(constexpr_result) == 2U);
    static_assert(cljonic::core::equal(constexpr_result, cljonic::core::vector(11, 22)));

    volatile int base_raw = 4;
    const int base = base_raw;
    const auto left = cljonic::core::vector(base, base + 1);
    const auto right = cljonic::core::range(base + 10, base + 13, 1);
    const auto result = cljonic::core::mapv([](int lhs, int rhs) noexcept { return lhs + rhs; }, left, right);
    const auto empty = cljonic::core::mapv([](int value) noexcept { return value; }, cljonic::Vector<int, 0>{});

    return cljonic::core::count(result) == 2U && cljonic::core::equal(result, cljonic::core::vector(18, 20)) &&
           cljonic::core::count(empty) == 0U && left.count() == 2U;
}

} // namespace cljonic::no_heap::probes
