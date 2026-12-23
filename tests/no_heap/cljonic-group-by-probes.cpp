#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto group_by_probe() noexcept -> bool {
    volatile int first_raw = 1;
    const int first = first_raw;
    const auto source = vector(first, 2, 3, 2);
    const auto groups = cljonic::core::group_by([](int value) noexcept { return value % 2; }, source);
    const auto producer_groups =
        cljonic::core::group_by([](int value) noexcept { return value > 7 ? 1 : 0; }, cljonic::core::repeat(3, 7));
    const auto interleave_groups =
        cljonic::core::group_by([](int value) noexcept { return value % 2; },
                                cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4)));
    const auto empty_groups =
        cljonic::core::group_by([](int value) noexcept { return value % 2; }, cljonic::Vector<int, 0>{});
    const auto queue_groups =
        cljonic::core::group_by([](int value) noexcept { return value % 2; }, cljonic::core::queue(1, 2, 3));
    const auto set_groups =
        cljonic::core::group_by([](int value) noexcept { return value % 2; }, cljonic::core::hash_set(1, 2, 3));
    const auto map_groups =
        cljonic::core::group_by([](const cljonic::MapEntry<int, int>& entry) noexcept { return entry.key; },
                                cljonic::core::hash_map(1, 10, 2, 20));
    return groups.count() == 2 && groups(0).count() == 2 && groups(0)(0) == 2 && groups(0)(1) == 2 &&
           groups(1).count() == 2 && groups(1)(0) == first && groups(1)(1) == 3 && producer_groups(0).count() == 3 &&
           interleave_groups(0).count() == 2 && interleave_groups(1).count() == 2 && empty_groups.count() == 0 &&
           queue_groups.count() == 2 && queue_groups(0).count() == 1 && queue_groups(1).count() == 2 &&
           set_groups.count() == 2 && map_groups.count() == 2 && source.count() == 4;
}

} // namespace cljonic::no_heap::probes
