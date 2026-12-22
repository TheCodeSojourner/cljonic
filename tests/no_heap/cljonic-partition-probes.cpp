#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto partition_probe() noexcept -> bool {
    volatile int base_raw = 1;
    volatile int size_raw = 2;
    volatile int step_raw = 2;
    const auto base = base_raw;
    const auto size = size_raw;
    const auto step = step_raw;
    const auto source = cljonic::core::vector(base, base + 1, base + 2, base + 3);

    const auto no_pad = cljonic::core::partition(size, source);
    const auto overlapping = cljonic::core::partition(size + 1, step, source);
    const auto padded = cljonic::core::partition(size + 1, step, cljonic::core::vector(base + 10), source);

    auto no_pad_ok = no_pad.count() == 2;
    auto no_pad_index = std::size_t{0};
    for (const auto& chunk : no_pad) {
        no_pad_ok =
            no_pad_ok && cljonic::core::equal(chunk, no_pad_index == 0 ? cljonic::core::vector(base, base + 1)
                                                                       : cljonic::core::vector(base + 2, base + 3));
        ++no_pad_index;
    }

    auto overlapping_ok = overlapping.count() == 1;
    auto overlapping_index = std::size_t{0};
    for (const auto& chunk : overlapping) {
        overlapping_ok = overlapping_ok && cljonic::core::equal(chunk, cljonic::core::vector(base, base + 1, base + 2));
        ++overlapping_index;
    }

    auto padded_ok = padded.count() == 2;
    auto padded_index = std::size_t{0};
    for (const auto& chunk : padded) {
        padded_ok =
            padded_ok &&
            (padded_index == 0 ? cljonic::core::equal(chunk, cljonic::core::vector(base, base + 1, base + 2))
                               : cljonic::core::equal(chunk, cljonic::core::vector(base + 2, base + 3, base + 10)));
        ++padded_index;
    }

    const auto zero = cljonic::core::partition(0, source);
    const auto empty = cljonic::core::partition(2, cljonic::Vector<int, 0>{});
    return no_pad_ok && overlapping_ok && padded_ok && zero.count() == 0 && empty.count() == 0 &&
           cljonic::core::equal(source, cljonic::core::vector(base, base + 1, base + 2, base + 3));
}

} // namespace cljonic::no_heap::probes
