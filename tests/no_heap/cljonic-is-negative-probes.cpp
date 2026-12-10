#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_negative_probe() noexcept -> bool {
    volatile int runtime_value = -2;
    return cljonic::core::is_negative(runtime_value) && !cljonic::core::is_negative(static_cast<unsigned int>(1U));
}

} // namespace cljonic::no_heap::probes
