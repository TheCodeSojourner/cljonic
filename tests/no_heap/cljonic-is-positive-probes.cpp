#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_positive_probe() noexcept -> bool {
    volatile int runtime_value = 2;
    return cljonic::core::is_positive(runtime_value) && !cljonic::core::is_positive(static_cast<unsigned int>(0U));
}

} // namespace cljonic::no_heap::probes
