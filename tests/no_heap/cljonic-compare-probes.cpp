#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto compare_probe() noexcept -> bool {
    constexpr auto scalar_ok = compare(false, false) == 0 && compare(false, true) < 0 && compare(true, false) > 0 &&
                               compare('a', 'b') < 0 && compare(1, 1L) == 0;

    constexpr auto sequential_ok =
        compare(Vector<int, 4>{1, 2, 3}, Vector<int, 4>{1, 2, 4}) < 0 &&
        compare(Vector<int, 4>{1, 2}, Vector<int, 4>{1, 2, 3}) < 0 &&
        compare(Vector<int, 4>{1, 2, 3}, Range<int>{1, 4, 1}) == 0 &&
        compare(String<8>{"abc"}, String<16>{"abd"}) < 0 &&
        compare(String<8>{"abc"}, Vector<char, 4>{'a', 'b', 'c'}) == 0 &&
        compare(Vector<char, 4>{'a', 'b', 'd'}, Range<char>{'a', 'd', static_cast<char>(1)}) > 0;

    constexpr auto variant_ok = compare(Variant<int, long>{1}, Variant<int, long>{2L}) < 0;

    volatile int left_raw = 3;
    volatile int right_raw = 4;
    const int left = left_raw;
    const int right = right_raw;
    const auto runtime_ok = compare(left, right) < 0 &&
                            compare(Vector<int, 4>{left, right}, Queue<int, 4>{left, right}) == 0 &&
                            compare(String<8>{"Hi"}, String<16>{"Hi"}) == 0;

    return scalar_ok && sequential_ok && variant_ok && runtime_ok;
}

} // namespace cljonic::no_heap::probes
