#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto nfirst_probe() noexcept -> bool {
    volatile int raw = 70;
    const int value = raw;
    const auto nested = vector(vector(value, 80, 90));
    const auto empty_outer = Vector<Vector<int, 4>, 2>{};
    const auto empty_inner = vector(Vector<int, 4>{});
    const auto nested_queue = vector(queue(value, 80, 90));
    const auto nested_text = vector(string("ABC"));
    const auto nested_producer = vector(repeat(3, value));

    return nfirst(nested)(0) == 80 && count(nfirst(empty_outer)) == 0 && count(nfirst(empty_inner)) == 0 &&
           nfirst(nested_queue)(0) == 80 && nfirst(nested_text)(0) == 'B' && nfirst(nested_producer)(0) == value &&
           count(nested) == 1 && nested(0)(0) == value;
}

} // namespace cljonic::no_heap::probes
