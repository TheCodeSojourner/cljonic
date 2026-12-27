#include "cljonic-no-heap-api.hpp"

#include "poison.hpp"

#include "probes.hpp"
#include <tuple>
#include <utility>

namespace cljonic::no_heap::probes {

[[nodiscard]] auto nth_probe() noexcept -> bool {
    volatile int index_raw = 1;
    const auto index = index_raw;
    constexpr auto values = cljonic::core::vector(10, 20, 30);

    const auto exact = cljonic::core::nth(values, index);
    const auto default_missing = cljonic::core::nth(values, 9);
    const auto fallback_missing = cljonic::core::nth(values, 9, -1);
    constexpr std::tuple tuple_values{42, 99L};
    constexpr std::pair pair_values{42, 99L};
    volatile int tuple_index_raw = 1;
    volatile int pair_index_raw = 0;
    const auto tuple_result = cljonic::core::nth(tuple_values, tuple_index_raw);
    const auto pair_result = cljonic::core::nth(pair_values, pair_index_raw);
    const auto tuple_fallback = cljonic::core::nth(tuple_values, 9, 7L);
    const auto pair_fallback = cljonic::core::nth(pair_values, 9, 7L);
    const auto try_exact = cljonic::core::try_nth(values, index);
    const auto try_missing = cljonic::core::try_nth(values, 9);
    const auto try_tuple = cljonic::core::try_nth(tuple_values, 1);
    const auto try_pair_missing = cljonic::core::try_nth(pair_values, 9);

    return exact == 20 && default_missing == 0 && fallback_missing == -1 && cljonic::core::nth(values, -1) == 0 &&
           cljonic::core::equal(values, cljonic::core::vector(10, 20, 30)) && cljonic::core::holds<1>(tuple_result) &&
           cljonic::core::present(try_exact) && cljonic::core::deref(try_exact) == 20 &&
           !cljonic::core::present(try_missing) && cljonic::core::deref(try_missing) == 0 &&
           cljonic::core::present(try_tuple) && cljonic::core::holds<1>(try_tuple.value) &&
           cljonic::core::get<1>(try_tuple.value) == 99L && !cljonic::core::present(try_pair_missing) &&
           cljonic::core::get<1>(tuple_result) == 99L && cljonic::core::holds<int>(pair_result) &&
           cljonic::core::get<int>(pair_result) == 42 && cljonic::core::holds<1>(tuple_fallback) &&
           cljonic::core::get<1>(tuple_fallback) == 7L && cljonic::core::holds<long>(pair_fallback) &&
           cljonic::core::get<long>(pair_fallback) == 7L;
}

} // namespace cljonic::no_heap::probes
