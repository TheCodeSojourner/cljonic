#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto greater_probe() noexcept -> bool {
    volatile int raw = 3;
    const int value = raw;
    constexpr auto compile_time = greater(3) && greater(3, 2) && greater(3, 2, 1);
    const bool runtime = greater(value, 2, 1) && !greater(value, 4);
    return compile_time && runtime;
}

} // namespace cljonic::no_heap::probes
