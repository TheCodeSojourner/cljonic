#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_even_probe() noexcept -> bool {
    volatile int runtime_value = 6;
    return cljonic::core::is_even(runtime_value) && cljonic::core::is_even(static_cast<unsigned int>(4U));
}

} // namespace cljonic::no_heap::probes
