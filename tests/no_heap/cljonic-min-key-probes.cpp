#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto min_key_probe() noexcept -> bool {
    volatile int runtime_value = 6;
    const int derived = runtime_value;
    return cljonic::core::equal(cljonic::core::min_key(
                                    [](const int value) noexcept { return cljonic::core::rem(value, 5); }, derived, 4),
                                6) &&
           cljonic::core::equal(
               cljonic::core::min_key([](const int value) noexcept { return cljonic::core::rem(value, 5); }, 4, 9), 9);
}

} // namespace cljonic::no_heap::probes
