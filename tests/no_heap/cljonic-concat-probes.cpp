#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto concat_probe() noexcept -> bool {
    constexpr auto constexpr_result = cljonic::core::concat(cljonic::core::vector(1, 2), cljonic::core::range(10, 13));
    static_assert(cljonic::core::count(constexpr_result) == 5U);
    static_assert(cljonic::core::equal(constexpr_result, cljonic::core::vector(1, 2, 10, 11, 12)));
    static_assert(cljonic::core::is_empty(cljonic::core::concat()));

    volatile int runtime_base_raw = 7;
    const int runtime_base = runtime_base_raw;
    const auto first = cljonic::core::vector(runtime_base, runtime_base + 1);
    const auto result = cljonic::core::concat(first, cljonic::core::range(20, 22));
    const auto repeated = cljonic::core::concat(first, cljonic::core::range(20, 22));
    const auto empty = cljonic::core::concat(cljonic::Vector<int, 0>{});

    return cljonic::core::count(result) == 4U && cljonic::core::equal(result, cljonic::core::vector(7, 8, 20, 21)) &&
           cljonic::core::equal(repeated, cljonic::core::vector(7, 8, 20, 21)) && cljonic::core::count(empty) == 0U &&
           cljonic::core::is_empty(empty) && first.count() == 2U;
}

} // namespace cljonic::no_heap::probes
