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

[[nodiscard]] auto try_lookup_sequence_family_probe() noexcept -> bool {
    volatile int key_raw = 1;
    const int key = key_raw;
    const auto values = Vector<int, 4>{10, 20, 30};
    const auto empty = Vector<int, 4>{};
    const auto map = Map<int, int, 4>{MapEntry<int, int>{key, 100}, MapEntry<int, int>{2, 0}};
    using Inner = Map<int, int, 4>;
    using Root = Map<int, Inner, 4>;
    const Root root{MapEntry<int, Root::mapped_type>{1, Inner{MapEntry<int, int>{2, 42}}}};
    const auto nested = Vector<Vector<int, 4>, 2>{Vector<int, 4>{10, 20}, Vector<int, 4>{30, 40}};

    const auto get_present = try_get(values, 1);
    const auto get_absent = try_get(values, 9);
    const auto find_present = try_find(map, key);
    const auto find_absent = try_find(map, 9);
    const auto get_in_present = try_get_in(root, vector(key, 2));
    const auto get_in_absent = try_get_in(root, vector(key, 9));
    const auto first_present = try_first(values);
    const auto first_absent = try_first(empty);
    const auto last_present = try_last(values);
    const auto last_absent = try_last(empty);
    const auto ffirst_present = try_ffirst(nested);
    const auto ffirst_absent = try_ffirst(Vector<Vector<int, 4>, 2>{});
    const auto fnext_present = try_fnext(values);
    const auto fnext_absent = try_fnext(empty);
    const auto some_present = try_some([](int value) noexcept { return value > 10 ? value : 0; }, values);
    const auto some_absent = try_some([](int value) noexcept { return value > 100 ? value : 0; }, values);

    return present(get_present) && !present(get_absent) && deref(get_present) == 20 && deref(get_absent, -1) == -1 &&
           present(find_present) && !present(find_absent) && deref(find_present).value == 100 &&
           deref(find_absent, MapEntry<int, int>{9, 90}).key == 9 && present(get_in_present) &&
           !present(get_in_absent) && deref(get_in_present) == 42 && deref(get_in_absent, -1) == -1 &&
           present(first_present) && !present(first_absent) && deref(first_present) == 10 && deref(first_absent) == 0 &&
           present(last_present) && !present(last_absent) && deref(last_present) == 30 && deref(last_absent) == 0 &&
           present(ffirst_present) && !present(ffirst_absent) && deref(ffirst_present) == 10 &&
           deref(ffirst_absent) == 0 && present(fnext_present) && !present(fnext_absent) &&
           deref(fnext_present) == 20 && deref(fnext_absent) == 0 && present(some_present) && !present(some_absent) &&
           deref(some_present) == 20 && deref(some_absent) == 0 && values.count() == 3U && map.count() == 2U;
}

} // namespace cljonic::no_heap::probes
