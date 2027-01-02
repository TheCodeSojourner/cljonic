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

    return equal(nfirst(nested)(0), 80) && equal(count(nfirst(empty_outer)), 0U) &&
           equal(count(nfirst(empty_inner)), 0U) && equal(nfirst(nested_queue)(0), 80) &&
           equal(nfirst(nested_text)(0), 'B') && equal(nfirst(nested_producer)(0), value) && has_nfirst(nested) &&
           present(try_nfirst(nested)) && equal(deref(try_nfirst(nested))(0), 80) && !has_nfirst(empty_outer) &&
           !present(try_nfirst(empty_outer)) && equal(count(nested), 1U) && equal(nested(0)(0), value);
}

} // namespace cljonic::no_heap::probes
