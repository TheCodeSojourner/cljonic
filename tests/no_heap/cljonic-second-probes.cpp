#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

#include <tuple>
#include <utility>

namespace cljonic::no_heap::probes {

[[nodiscard]] auto second_probe() noexcept -> bool {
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
    const auto entry = map_entry(value, 900);
    const auto interleaved = interleave(vector(value, 90), vector(80, 100));
    const auto chunked = partition(2, vector(value, 80, 90, 100));
    const std::pair<int, long> pair_value{10, 20};
    const std::tuple<long, int, double> tuple_value{30, 40, 50.0};

    return second(values) == 80 && second(empty) == 0 && second(singleton) == 0 && second(queue_values) == 80 &&
           second(text) == 'B' && second(repeated) == value && second(ranged) == 12 && count(values) == 3 &&
           contains(set_values, second(set_values)) && contains(map_values, first(second(map_values))) &&
           second(cycled) == 80 && second(entry) == 900 && first(entry) == value && values(0) == value &&
           second(interleaved) == 80 && second(chunked)(0) == 90 && second(pair_value) == 20 &&
           second(tuple_value) == 40;
}

} // namespace cljonic::no_heap::probes
