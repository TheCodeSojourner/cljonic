#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto split_with_probe() noexcept -> bool {
    volatile int base_raw = 1;
    const auto base = base_raw;
    constexpr auto below_three = [](int n) noexcept { return n < 3; };

    auto source = cljonic::core::vector(base, base + 1, base + 10);
    const auto pair = cljonic::core::split_with(below_three, source);
    source = cljonic::core::vector(base + 20, base + 21, base + 22);

    const auto pair_ok = cljonic::core::equal(cljonic::core::first(pair), cljonic::core::vector(base, base + 1)) &&
                         cljonic::core::equal(cljonic::core::second(pair), cljonic::core::vector(base + 10)) &&
                         cljonic::core::equal(cljonic::core::count(cljonic::core::first(pair)), 2U) &&
                         cljonic::core::equal(cljonic::core::count(cljonic::core::second(pair)), 1U) &&
                         cljonic::core::equal(cljonic::core::first(cljonic::core::split_with(
                                                  below_three, cljonic::core::queue(base, base + 1, base + 10))),
                                              cljonic::core::vector(base, base + 1));
    return pair_ok;
}

} // namespace cljonic::no_heap::probes
