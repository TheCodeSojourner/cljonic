#include "cljonic-no-heap-api.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto partition_all_probe() noexcept -> bool {
    volatile int base_raw = 1;
    volatile int size_raw = 2;
    volatile int step_raw = 2;
    const auto base = base_raw;
    const auto size = size_raw;
    const auto step = step_raw;
    const auto source = cljonic::core::vector(base, base + 1, base + 2, base + 3, base + 4);

    const auto no_step = cljonic::core::partition_all(size, source);
    const auto stepped = cljonic::core::partition_all(size + 1, step, source);

    auto no_step_ok = no_step.count() == 3;
    auto no_step_index = std::size_t{0};
    for (const auto& chunk : no_step) {
        no_step_ok =
            no_step_ok && (no_step_index == 0   ? cljonic::core::equal(chunk, cljonic::core::vector(base, base + 1))
                           : no_step_index == 1 ? cljonic::core::equal(chunk, cljonic::core::vector(base + 2, base + 3))
                                                : cljonic::core::equal(chunk, cljonic::core::vector(base + 4)));
        ++no_step_index;
    }

    auto stepped_ok = stepped.count() == 3;
    auto stepped_index = std::size_t{0};
    for (const auto& chunk : stepped) {
        stepped_ok =
            stepped_ok &&
            (stepped_index == 0   ? cljonic::core::equal(chunk, cljonic::core::vector(base, base + 1, base + 2))
             : stepped_index == 1 ? cljonic::core::equal(chunk, cljonic::core::vector(base + 2, base + 3, base + 4))
                                  : cljonic::core::equal(chunk, cljonic::core::vector(base + 4)));
        ++stepped_index;
    }

    const auto zero = cljonic::core::partition_all(0, source);
    const auto empty = cljonic::core::partition_all(2, cljonic::Vector<int, 0>{});
    return no_step_ok && stepped_ok && zero.count() == 0 && empty.count() == 0 &&
           cljonic::core::equal(source, cljonic::core::vector(base, base + 1, base + 2, base + 3, base + 4));
}

} // namespace cljonic::no_heap::probes
