#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto complement_probe() noexcept -> bool {
    constexpr auto positive_value = [](int value) noexcept { return value > 0; };
    constexpr auto is_not_positive = cljonic::core::complement(positive_value);

    const auto runtime_zero = 0;
    const auto runtime_positive = 3;
    const auto unary_result = is_not_positive(runtime_zero);
    const auto unary_negated = is_not_positive(runtime_positive);

    constexpr auto is_in_range = [](int value, int low, int high) noexcept { return value >= low && value <= high; };
    constexpr auto is_out_of_range = cljonic::core::complement(is_in_range);
    const auto runtime_result = is_out_of_range(12, 0, 10);

    return unary_result && !unary_negated && runtime_result;
}

} // namespace cljonic::no_heap::probes
