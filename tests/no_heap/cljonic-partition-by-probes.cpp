#include "cljonic-no-heap-api.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto partition_by_probe() noexcept -> bool {
    volatile int raw_a = 1;
    volatile int raw_b = 2;
    const int a = raw_a;
    const int b = raw_b;
    const auto source = cljonic::core::vector(a, a, b, b, a);
    const auto runs = cljonic::core::partition_by([](int value) noexcept { return value; }, source);

    auto ok = runs.count() == 3;
    std::size_t index = 0;
    for (const auto& run : runs) {
        ok = ok && (index == 0U   ? run.count() == 2U && run(0U) == a
                    : index == 1U ? run.count() == 2U && run(0U) == b
                                  : run.count() == 1U && run(0U) == a);
        ++index;
    }
    return ok && index == 3U;
}

} // namespace cljonic::no_heap::probes
