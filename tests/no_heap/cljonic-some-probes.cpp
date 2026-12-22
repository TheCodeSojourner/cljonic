#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto some_probe() noexcept -> bool {
    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    const auto source = vector(5, runtime_value, 7);
    const auto first_even = cljonic::core::some([](int value) noexcept { return value % 2 == 0 ? value : 0; }, source);
    const bool has_even =
        cljonic::core::has_some([](int value) noexcept { return value % 2 == 0 ? value : 0; }, source);
    const bool has_large = cljonic::core::has_some([](int value) noexcept { return value > 10 ? value : 0; }, source);
    const cljonic::Vector<int, 3> vector_lookup{10, 20, 30};
    const cljonic::Set<int, 3> set_lookup{10, 20, 30};
    const cljonic::String<4> string_lookup{"abc"};
    const auto vector_result = cljonic::core::some(vector_lookup, cljonic::core::vector(5, 1, 2));
    const auto set_result = cljonic::core::some(set_lookup, cljonic::core::vector(15, 20, 25));
    const auto string_result = cljonic::core::some(string_lookup, cljonic::core::vector(5, 1, 2));
    const auto interleaved = cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4));
    const auto interleave_result =
        cljonic::core::some([](int value) noexcept { return value == 3 ? value : 0; }, interleaved);
    const bool interleave_presence =
        cljonic::core::has_some([](int value) noexcept { return value == 3; }, interleaved);
    const auto chunked = cljonic::core::partition(2, cljonic::core::vector(1, 2, 3));
    const bool chunk_presence =
        cljonic::core::has_some([](const auto& chunk) noexcept { return chunk.count() == 2; }, chunked);
    const auto try_result = cljonic::core::try_some([](int value) noexcept { return value == 6 ? value : 0; }, source);
    const auto empty_result = cljonic::core::some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{});
    const bool empty_presence = cljonic::core::has_some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{});
    return first_even == 6 && has_even && !has_large && empty_result == 0 && !empty_presence && source.count() == 3U &&
           vector_result == 20 && set_result == 20 && string_result == 'b' && interleave_result == 3 &&
           interleave_presence && chunk_presence && cljonic::core::present(try_result) &&
           cljonic::core::deref(try_result) == 6;
}

} // namespace cljonic::no_heap::probes
