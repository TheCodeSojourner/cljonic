#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto vals_probe() noexcept -> bool {
    constexpr auto source = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto result = cljonic::core::vals(source);
    constexpr auto constexpr_ok =
        cljonic::core::count(result) == 2 &&
        (cljonic::core::equal(result, cljonic::core::vector(10, 20)) ||
         cljonic::core::equal(result, cljonic::core::vector(20, 10))) &&
        cljonic::core::count(cljonic::core::vals(cljonic::core::hash_map<int, int, 4>())) == 0;

    volatile int value_raw = 30;
    const auto value = int{value_raw};
    const auto runtime_source = cljonic::core::hash_map(3, value, 4, 40);
    const auto runtime_result = cljonic::core::vals(runtime_source);
    auto sum = 0;
    for (const auto observed : runtime_result) {
        sum += observed;
    }
    return constexpr_ok && sum == 70 && cljonic::core::count(runtime_source) == 2;
}

} // namespace cljonic::no_heap::probes
