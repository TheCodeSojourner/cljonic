#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto fnext_probe() noexcept -> bool {
    volatile int raw = 70;
    const int value = raw;
    const auto values = vector(value, 80, 90);
    const auto empty = Vector<int, 4>{};
    const auto singleton = vector(10);
    const auto queue_values = queue(value, 80, 90);
    const auto text = string("ABC");
    const auto repeated = repeat(3, value);
    const auto ranged = range(10, 16, 2);
    const auto set_values = hash_set(10, 20, 30);
    const auto map_values = hash_map(1, 100, 2, 200);
    const auto cycled = cycle(vector(value, 80, 90));

    return equal(fnext(values), 80) && equal(fnext(empty), 0) && equal(fnext(singleton), 0) &&
           equal(fnext(queue_values), 80) && equal(fnext(text), 'B') && equal(fnext(repeated), value) &&
           equal(fnext(ranged), 12) && equal(count(values), 3U) && contains(set_values, fnext(set_values)) &&
           contains(map_values, first(fnext(map_values))) && equal(fnext(cycled), 80) && equal(values(0), value);
}

} // namespace cljonic::no_heap::probes
