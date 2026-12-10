#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_zero_probe() noexcept -> bool {
    volatile int runtime_value = 0;
    return cljonic::core::is_zero(runtime_value) && cljonic::core::is_zero(static_cast<unsigned int>(0U));
}

} // namespace cljonic::no_heap::probes
