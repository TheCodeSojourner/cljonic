#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto merge_with_probe() noexcept -> bool {
    constexpr auto add_values = [](int lhs, int rhs) noexcept { return lhs + rhs; };
    constexpr auto left = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto right = cljonic::core::hash_map(1, 3, 3, 30);
    constexpr auto merged = cljonic::core::merge_with(add_values, left, right);
    constexpr auto constexpr_ok = cljonic::core::count(merged) == 3 && merged(1) == 13 && merged(2) == 20 &&
                                  merged(3) == 30 &&
                                  cljonic::core::count(cljonic::core::merge_with<int, int, 4>(add_values)) == 0;

    volatile int base_raw = 40;
    const auto base = int{base_raw};
    const auto runtime_left = cljonic::core::hash_map(base, base + 1, base + 1, base + 1);
    const auto runtime_right = cljonic::core::hash_map(base, 7, base + 2, base + 20);
    const auto runtime = cljonic::core::merge_with(add_values, runtime_left, runtime_right);
    return constexpr_ok && runtime(base) == 48 && runtime(base + 1) == 41 && runtime(base + 2) == 60 &&
           cljonic::core::count(runtime_left) == 2 && cljonic::core::count(runtime_right) == 2;
}

} // namespace cljonic::no_heap::probes
