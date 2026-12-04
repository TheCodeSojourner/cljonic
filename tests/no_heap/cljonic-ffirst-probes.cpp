#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto ffirst_probe() noexcept -> bool {
    volatile int raw = 70;
    const int value = raw;
    const auto nested = vector(Vector<int, 4>{value, 80}, Vector<int, 4>{90, 100});
    const auto empty_outer = Vector<Vector<int, 4>, 2>{};
    const auto empty_inner = vector(Vector<int, 4>{});
    const auto map = hash_map(1, 100);
    const auto producer = repeat(Vector<int, 4>{value, 80});
    const auto map_entry_with_nested_key = map_entry(vector(value, 80), 100);
    const auto map_entry_with_producer_key = map_entry(range(4), 100);

    return ffirst(nested) == value && ffirst(empty_outer) == 0 && ffirst(empty_inner) == 0 && ffirst(map) == 1 &&
           ffirst(producer) == value && ffirst(map_entry_with_nested_key) == value &&
           ffirst(map_entry_with_producer_key) == 0 && count(nested) == 2U && nested(0)(0) == value;
}

} // namespace cljonic::no_heap::probes
