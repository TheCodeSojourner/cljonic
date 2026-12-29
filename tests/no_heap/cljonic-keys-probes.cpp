#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto keys_probe() noexcept -> bool {
    constexpr auto source = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto result = cljonic::core::keys(source);
    constexpr auto constexpr_ok =
        cljonic::core::count(result) == 2 &&
        (cljonic::core::equal(result, cljonic::core::vector(1, 2)) ||
         cljonic::core::equal(result, cljonic::core::vector(2, 1))) &&
        cljonic::core::count(cljonic::core::keys(cljonic::core::hash_map<int, int, 4>())) == 0;

    volatile int key_raw = 3;
    const auto key = int{key_raw};
    const auto runtime_source = cljonic::core::hash_map(key, 30, 4, 40);
    const auto runtime_result = cljonic::core::keys(runtime_source);
    auto sum = 0;
    for (const auto value : runtime_result) {
        sum += value;
    }
    return constexpr_ok && sum == 7 && cljonic::core::count(runtime_source) == 2;
}

} // namespace cljonic::no_heap::probes
