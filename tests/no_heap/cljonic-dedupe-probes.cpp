#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto dedupe_probe() noexcept -> bool {
    volatile int value_raw = 3;
    const auto value = value_raw;
    const auto source = cljonic::core::vector(value, value, 2, 2, 1);
    const auto result = cljonic::core::dedupe(source);
    const auto deferred = result.count() == 3;
    const auto materialized = cljonic::core::into(cljonic::core::vector<int, 3>(), result);
    const auto nested = cljonic::core::dedupe(cljonic::core::dedupe(source));
    return deferred && cljonic::core::equal(materialized, cljonic::core::vector(3, 2, 1)) &&
           cljonic::core::equal(nested, cljonic::core::vector(3, 2, 1)) && result.is_finite() &&
           cljonic::core::fits_into(cljonic::core::vector<int, 3>(), result);
}

} // namespace cljonic::no_heap::probes
