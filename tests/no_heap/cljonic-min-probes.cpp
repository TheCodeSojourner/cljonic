#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto min_probe() noexcept -> bool {
    volatile int runtime_value = 6;
    const int derived = runtime_value;
    return cljonic::core::min(derived) == 6 && cljonic::core::min(derived, 2, 5) == 2;
}

} // namespace cljonic::no_heap::probes
