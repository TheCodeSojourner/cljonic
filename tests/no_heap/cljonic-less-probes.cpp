#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto less_probe() noexcept -> bool {
    volatile int raw = 1;
    const int value = raw;
    constexpr auto compile_time = less(1) && less(1, 2) && less(1, 2, 3);
    const bool runtime = less(value, 2, 3) && !less(value, 0);
    return compile_time && runtime;
}

} // namespace cljonic::no_heap::probes
