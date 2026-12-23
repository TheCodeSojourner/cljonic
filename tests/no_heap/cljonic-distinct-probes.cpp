#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto distinct_probe() noexcept -> bool {
    volatile int value_raw = 3;
    const auto value = value_raw;
    const auto source = cljonic::core::vector(value, 2, value, 1, 2);
    const auto result = cljonic::core::distinct(source);
    const auto deferred = result.count() == 3;
    const auto materialized = cljonic::core::into(cljonic::core::vector<int, 3>(), result);
    const auto nested = cljonic::core::distinct(cljonic::core::dedupe(source));
    constexpr auto interleaved = cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(2, 3));
    constexpr auto interleaved_distinct = cljonic::core::distinct(interleaved);
    return deferred && cljonic::core::equal(materialized, cljonic::core::vector(3, 2, 1)) &&
           cljonic::core::equal(nested, cljonic::core::vector(3, 2, 1)) && result.is_finite() &&
           cljonic::core::equal(interleaved_distinct, cljonic::core::vector(1, 2, 3)) &&
           cljonic::core::fits_into(cljonic::core::vector<int, 3>(), result);
}

} // namespace cljonic::no_heap::probes
