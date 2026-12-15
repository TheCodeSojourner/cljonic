#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto interpose_probe() noexcept -> bool {
    volatile int separator_raw = 9;
    volatile int first_raw = 1;
    volatile int second_raw = 2;
    const auto separator = separator_raw;
    const auto first = first_raw;
    const auto second = second_raw;
    const auto result = cljonic::core::interpose(separator, cljonic::core::vector(first, second));
    const auto materialized = cljonic::core::into(cljonic::core::vector<int, 3>(), result);
    return cljonic::core::count(result) == 3 && cljonic::core::equal(materialized, cljonic::core::vector(1, 9, 2)) &&
           cljonic::core::equal(result, cljonic::core::vector(1, 9, 2));
}

} // namespace cljonic::no_heap::probes
