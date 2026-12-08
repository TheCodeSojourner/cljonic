#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto find_probe() noexcept -> bool {
    struct MappedWithoutEquality {
        int value{};
    };

    volatile int key_raw = 2;
    const int key = key_raw;
    const auto map = Map<int, int, 4>{MapEntry<int, int>{1, 10}, MapEntry<int, int>{2, 20}};
    const auto map_without_value_equality =
        Map<int, MappedWithoutEquality, 2>{MapEntry<int, MappedWithoutEquality>{1, MappedWithoutEquality{10}},
                                           MapEntry<int, MappedWithoutEquality>{2, MappedWithoutEquality{20}}};
    const auto found = find(map, key);
    const auto missing = find(map, 9);
    const auto found_without_value_equality = find(map_without_value_equality, key);
    return found.key == key && found.value == 20 && missing == MapEntry<int, int>{} && !contains(map, 9) &&
           found_without_value_equality.key == key && found_without_value_equality.value.value == 20 &&
           map.count() == 2U && map(2) == 20 && map_without_value_equality.count() == 2U;
}

} // namespace cljonic::no_heap::probes
