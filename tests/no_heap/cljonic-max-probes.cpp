#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto max_probe() noexcept -> bool {
    volatile int runtime_value = 6;
    const int derived = runtime_value;
    return cljonic::core::max(derived) == 6 && cljonic::core::max(derived, 2, 8) == 8;
}

} // namespace cljonic::no_heap::probes
