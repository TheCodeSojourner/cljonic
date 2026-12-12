#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto try_find_probe() noexcept -> bool {
    volatile int key_raw = 2;
    const int key = key_raw;
    const auto map = Map<int, int, 4>{MapEntry<int, int>{1, 10}, MapEntry<int, int>{2, 20}};
    const auto found = try_find(map, key);
    const auto missing = try_find(map, 9);
    return present(found) && !present(missing) && deref(found).key == key && deref(found).value == 20 &&
           deref(missing) == MapEntry<int, int>{} &&
           deref(missing, MapEntry<int, int>{9, 90}) == MapEntry<int, int>{9, 90} && map.count() == 2U;
}

} // namespace cljonic::no_heap::probes
