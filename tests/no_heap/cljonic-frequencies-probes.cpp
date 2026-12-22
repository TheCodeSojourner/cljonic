#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto frequencies_probe() noexcept -> bool {
    volatile int first_raw = 1;
    const int first = first_raw;
    const auto source = vector(first, 2, first, 3, 2);
    const auto counts = cljonic::core::frequencies(source);
    const auto producer_counts = cljonic::core::frequencies(cljonic::core::repeat(3, 7));
    const auto interleaved =
        cljonic::core::interleave(cljonic::core::vector(first, 2), cljonic::core::vector(first, 3));
    const auto interleaved_counts = cljonic::core::frequencies(interleaved);
    const auto empty_counts = cljonic::core::frequencies(cljonic::Vector<int, 0>{});
    return counts(1) == 2U && counts(2) == 2U && counts(3) == 1U && counts.count() == 3U && producer_counts(7) == 3U &&
           producer_counts.count() == 1U && interleaved_counts(first) == 2U && interleaved_counts(2) == 1U &&
           interleaved_counts(3) == 1U && interleaved_counts.count() == 3U && empty_counts.count() == 0U &&
           source.count() == 5U;
}

} // namespace cljonic::no_heap::probes
