#include "cljonic-test-api.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto fnil_probe() noexcept -> bool {
    constexpr auto sum = [](int left, int right) noexcept { return left + right; };
    constexpr auto patched = cljonic::core::fnil(sum, 10, 20);
    static_assert(patched(0, 0) == 30);
    static_assert(patched(3, 4) == 7);

    const auto runtime_value = 0;
    return patched(runtime_value, 4) == 14;
}

} // namespace cljonic::no_heap::probes
