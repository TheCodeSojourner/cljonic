#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto every_pred_probe() noexcept -> bool {
    constexpr auto positive_value = [](int value) noexcept { return value > 0; };
    constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
    constexpr auto positive_even = cljonic::core::every_pred(positive_value, even_value);

    const auto four = 4;
    const auto three = 3;
    return positive_even(four) && !positive_even(three);
}

} // namespace cljonic::no_heap::probes
