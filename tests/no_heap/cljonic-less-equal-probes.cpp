#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto less_equal_probe() noexcept -> bool {
    volatile int raw = 1;
    const int value = raw;
    constexpr auto compile_time = less_equal(1) && less_equal(1, 1) && less_equal(1, 1, 2);
    const bool runtime = less_equal(value, value, 2) && !less_equal(value, 0);
    return compile_time && runtime;
}

} // namespace cljonic::no_heap::probes
