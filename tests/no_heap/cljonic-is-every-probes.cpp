#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_every_probe() noexcept -> bool {
    const int runtime_value = 6;
    const auto source = vector(2, runtime_value, 8);
    const bool all_even = cljonic::core::is_every(cljonic::core::is_even<int>, source);
    const bool no_large = !cljonic::core::is_every([](const auto value) noexcept { return value > 4; }, source);
    const bool empty = cljonic::core::is_every([](const auto) noexcept { return true; }, cljonic::Vector<int, 0>{});
    const cljonic::Vector<bool, 3> lookup{true, true, false};
    const bool callable_true = cljonic::core::is_every(lookup, cljonic::core::vector(0, 1));
    const bool callable_false = !cljonic::core::is_every(lookup, cljonic::core::vector(0, 2));
    const auto repeated = cljonic::core::repeat(3, 7);
    const bool repeated_true = cljonic::core::is_every([](const auto value) noexcept { return value == 7; }, repeated);
    return all_even && no_large && empty && callable_true && callable_false && repeated_true && source.count() == 3U &&
           source(1) == runtime_value;
}

} // namespace cljonic::no_heap::probes
