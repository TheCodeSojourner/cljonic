#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

#include <tuple>
#include <utility>

namespace cljonic::no_heap::probes {

[[nodiscard]] auto has_second_probe() noexcept -> bool {
    volatile int raw = 40;
    const int value = raw;
    const auto vector = Vector<int, 4>{value, value + 1};
    const auto singleton = Vector<int, 4>{value};
    const auto empty = Vector<int, 4>{};
    const auto map_entry = MapEntry<int, int>{value, value + 1};
    const std::pair<int, long> pair_value{value, value + 1};
    const std::tuple<int, long, double> tuple_value{value, value + 1, 3.0};
    const auto ranged = range(value, value + 3);
    const auto singleton_range = range(value, value + 1);

    return has_second(vector) && !has_second(singleton) && !has_second(empty) && has_second(map_entry) &&
           has_second(pair_value) && has_second(tuple_value) && has_second(ranged) && !has_second(singleton_range);
}

} // namespace cljonic::no_heap::probes
