#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto is_distinct_probe() noexcept -> bool {
    constexpr auto scalar_ok = is_distinct(1) && !is_distinct(1, 1) && is_distinct(1, 2);
    constexpr auto widening_ok = !is_distinct(1, 1L) && is_distinct(1, 2L);
    constexpr auto variadic_ok =
        is_distinct(1, 2, 3) && !is_distinct(1, 1, 2) && !is_distinct(1, 2, 1) && !is_distinct(1, 1L, 2);
    constexpr auto sequential_ok = is_distinct(Vector<int, 2>{1, 2}, Queue<int, 2>{1, 3}) &&
                                   !is_distinct(Vector<int, 2>{1, 2}, Range<int>{1, 3, 1}) &&
                                   is_distinct(Vector<int, 2>{1}, 1);

    const auto first = 1;
    const auto second = 2;
    const auto runtime_vector = vector(first, second);
    const auto runtime_ok = is_distinct(first) && !is_distinct(first, first) && is_distinct(first, second) &&
                            !is_distinct(first, first, second) && !is_distinct(first, second, first) &&
                            is_distinct(first, runtime_vector);

    return scalar_ok && widening_ok && variadic_ok && sequential_ok && runtime_ok;
}

} // namespace cljonic::no_heap::probes
