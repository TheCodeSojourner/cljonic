#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto keep_probe() noexcept -> bool {
    constexpr auto keep_even = [](const auto value) noexcept {
        using T = std::remove_cvref_t<decltype(value)>;
        if (cljonic::core::is_even(value)) {
            return cljonic::TryResult{value, true};
        }
        return cljonic::TryResult{T{}, false};
    };

    constexpr auto compile_time_ok =
        cljonic::core::equal(cljonic::core::count(cljonic::core::keep(keep_even, cljonic::core::vector(1, 2, 3, 4))),
                             std::size_t{2}) &&
        cljonic::core::equal(cljonic::core::keep(keep_even, cljonic::core::vector(1, 2, 3, 4)),
                             cljonic::core::vector(2, 4));

    volatile int raw = 2;
    const auto base = raw;
    const auto source = cljonic::core::vector(base - 1, base, base + 1);
    const auto kept = cljonic::core::keep(keep_even, source);
    const auto runtime_ok = cljonic::core::equal(cljonic::core::count(kept), std::size_t{1}) &&
                            cljonic::core::equal(kept, cljonic::core::vector(base));

    return compile_time_ok && runtime_ok;
}

[[nodiscard]] auto keep_indexed_probe() noexcept -> bool {
    constexpr auto keep_even_at_index_one = [](const std::size_t index, const int value) noexcept {
        return index == 1U && cljonic::core::is_even(value) ? cljonic::TryResult{value, true}
                                                            : cljonic::TryResult<int>{int{}, false};
    };

    constexpr auto compile_time_ok =
        cljonic::core::equal(cljonic::core::count(cljonic::core::keep_indexed(keep_even_at_index_one,
                                                                              cljonic::core::vector(1, 2, 3, 4))),
                             std::size_t{1}) &&
        cljonic::core::equal(cljonic::core::keep_indexed(keep_even_at_index_one, cljonic::core::vector(1, 2, 3, 4)),
                             cljonic::core::vector(2));

    volatile int raw = 2;
    const auto base = raw;
    const auto source = cljonic::core::vector(base - 1, base, base + 1);
    const auto indexed = cljonic::core::keep_indexed(
        [](const std::size_t index, const int value) noexcept {
            return index == 1U ? cljonic::TryResult{value, true} : cljonic::TryResult<int>{int{}, false};
        },
        source);
    const auto runtime_ok = cljonic::core::equal(cljonic::core::count(indexed), std::size_t{1}) &&
                            cljonic::core::equal(indexed, cljonic::core::vector(base));

    return compile_time_ok && runtime_ok;
}

} // namespace cljonic::no_heap::probes
