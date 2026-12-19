#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto split_at_probe() noexcept -> bool {
    volatile int base_raw = 1;
    volatile int count_raw = 2;
    const auto base = base_raw;
    const auto requested = count_raw;
    auto source = cljonic::core::vector(base, base + 1, base + 2);
    const auto pair = cljonic::core::split_at(requested, source);
    source = cljonic::core::vector(base + 10, base + 11, base + 12);
    const auto prefix = pair.first;
    const auto suffix = pair.second;
    const auto negative = cljonic::core::split_at(-requested, source);
    const auto beyond = cljonic::core::split_at(requested + 10, source);
    const auto producer_pair = cljonic::core::split_at(requested, cljonic::core::range(base, base + 5));
    const auto pair_ok =
        cljonic::core::equal(prefix, cljonic::core::vector(base, base + 1)) &&
        cljonic::core::equal(suffix, cljonic::core::vector(base + 2)) && prefix.count() == requested &&
        suffix.count() == 1 && cljonic::core::equal(negative.first, cljonic::Vector<int, 0>{}) &&
        cljonic::core::equal(negative.second, source) && beyond.first.count() == source.count() &&
        beyond.second.count() == 0 &&
        cljonic::core::equal(producer_pair.first, cljonic::core::vector(base, base + 1)) &&
        cljonic::core::equal(producer_pair.second, cljonic::core::vector(base + 2, base + 3, base + 4));
    return pair_ok;
}

} // namespace cljonic::no_heap::probes
