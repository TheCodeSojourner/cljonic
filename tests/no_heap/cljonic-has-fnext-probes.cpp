#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto has_fnext_probe() noexcept -> bool {
    volatile int raw = 70;
    const int value = raw;
    const auto values = vector(value, 80, 90);
    const auto empty = Vector<int, 4>{};
    const auto singleton = vector(value);
    const auto queue_values = queue(value, 80);
    const auto text = string("AB");
    const auto repeated = repeat(3, value);
    const auto ranged = range(10, 16, 2);
    const auto cycled = cycle(vector(value, 80));
    const auto set_values = hash_set(10, 20);
    const auto map_values = hash_map(1, 100, 2, 200);

    auto callback_calls = 0;
    const auto producer = repeatedly(2, [&callback_calls, value]() noexcept {
        ++callback_calls;
        return value;
    });
    const bool producer_presence = cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U
                                       ? !has_fnext(producer) && callback_calls == 0
                                       : has_fnext(producer) && callback_calls >= 1;

    return has_fnext(values) && !has_fnext(empty) && !has_fnext(singleton) && has_fnext(queue_values) &&
           has_fnext(text) && has_fnext(repeated) && has_fnext(ranged) && has_fnext(cycled) &&
           has_fnext(set_values) == has_next(set_values) && has_fnext(map_values) == has_next(map_values) &&
           producer_presence && count(values) == 3 && values(0) == value;
}

} // namespace cljonic::no_heap::probes
