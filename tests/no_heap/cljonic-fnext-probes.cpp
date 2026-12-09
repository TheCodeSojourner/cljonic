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

    return fnext(values) == 80 && fnext(empty) == 0 && fnext(singleton) == 0 && fnext(queue_values) == 80 &&
           fnext(text) == 'B' && fnext(repeated) == value && fnext(ranged) == 12 && count(values) == 3 &&
           contains(set_values, fnext(set_values)) && contains(map_values, fnext(map_values).key) &&
           fnext(cycled) == 80 && values(0) == value;
}

} // namespace cljonic::no_heap::probes
