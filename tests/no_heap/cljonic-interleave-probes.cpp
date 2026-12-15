#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto interleave_probe() noexcept -> bool {
    volatile int first_raw = 1;
    volatile int second_raw = 20;
    const auto first = first_raw;
    const auto second = second_raw;
    const auto result =
        cljonic::core::interleave(cljonic::core::vector(first, 2, 3), cljonic::core::vector(second, 30));
    const auto materialized = cljonic::core::into(cljonic::core::vector<int, 4>(), result);
    return cljonic::core::count(result) == 4 &&
           cljonic::core::equal(materialized, cljonic::core::vector(1, 20, 2, 30)) &&
           cljonic::core::equal(result, cljonic::core::vector(1, 20, 2, 30));
}

} // namespace cljonic::no_heap::probes
