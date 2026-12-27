#include "cljonic-no-heap-api.hpp"

#include "poison.hpp"

#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto nth_probe() noexcept -> bool {
    volatile int index_raw = 1;
    const auto index = index_raw;
    constexpr auto values = cljonic::core::vector(10, 20, 30);

    const auto exact = cljonic::core::nth(values, index);
    const auto default_missing = cljonic::core::nth(values, 9);
    const auto fallback_missing = cljonic::core::nth(values, 9, -1);

    return exact == 20 && default_missing == 0 && fallback_missing == -1 && cljonic::core::nth(values, -1) == 0 &&
           cljonic::core::equal(values, cljonic::core::vector(10, 20, 30));
}

} // namespace cljonic::no_heap::probes
