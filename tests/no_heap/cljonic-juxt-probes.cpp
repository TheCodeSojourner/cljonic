#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto juxt_probe() noexcept -> bool {
    const auto combined =
        cljonic::core::juxt([](int value) noexcept { return value + 1; }, [](int value) noexcept { return value * 2; });

    const int runtime_value = 5;
    const auto results = combined(runtime_value);
    return cljonic::core::first(results) == 6 && cljonic::core::second(results) == 10;
}

} // namespace cljonic::no_heap::probes
