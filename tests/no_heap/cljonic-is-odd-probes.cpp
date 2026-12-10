#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_odd_probe() noexcept -> bool {
    volatile int runtime_value = 7;
    return cljonic::core::is_odd(runtime_value) && !cljonic::core::is_odd(static_cast<unsigned int>(4U));
}

} // namespace cljonic::no_heap::probes
