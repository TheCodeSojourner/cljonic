#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto merge_probe() noexcept -> bool {
    constexpr auto first = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto second = cljonic::core::hash_map(2, 200, 3, 30);
    constexpr auto result = cljonic::core::merge(first, second);
    constexpr auto constexpr_ok = cljonic::core::count(result) == 3 && result(1) == 10 && result(2) == 200 &&
                                  result(3) == 30 && cljonic::core::count(first) == 2 &&
                                  cljonic::core::count(second) == 2 &&
                                  cljonic::core::is_empty(cljonic::core::merge<int, int, 4>());

    volatile int replacement_raw = 200;
    const auto replacement = int{replacement_raw};
    const auto runtime_second = cljonic::core::hash_map(2, replacement, 3, 30);
    const auto runtime_result = cljonic::core::merge(first, runtime_second);
    return constexpr_ok && runtime_result(2) == 200 && cljonic::core::count(runtime_result) == 3;
}

} // namespace cljonic::no_heap::probes
