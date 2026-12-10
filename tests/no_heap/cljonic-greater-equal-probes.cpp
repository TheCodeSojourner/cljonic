#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto greater_equal_probe() noexcept -> bool {
    volatile int raw = 3;
    const int value = raw;
    constexpr auto compile_time = greater_equal(3) && greater_equal(3, 3) && greater_equal(3, 2, 2);
    const bool runtime = greater_equal(value, value, 1) && !greater_equal(value, 4);
    return compile_time && runtime;
}

} // namespace cljonic::no_heap::probes
