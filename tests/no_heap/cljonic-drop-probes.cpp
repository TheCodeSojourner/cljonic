#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto drop_probe() noexcept -> bool {
    volatile int count_raw = 1;
    const auto requested = count_raw;
    const auto values = cljonic::core::vector(1, 2, 3);
    const auto mapped = cljonic::core::drop(requested, cljonic::core::hash_map(1, 10, 2, 20));
    const auto unique = cljonic::core::drop(requested, cljonic::core::hash_set(1, 2));
    const auto collections_ok =
        cljonic::concepts_detail::is_cljonic_producer_v<decltype(mapped)> &&
        cljonic::concepts_detail::is_cljonic_producer_v<decltype(unique)> &&
        cljonic::core::equal(cljonic::core::drop(requested, values), cljonic::core::vector(2, 3)) &&
        cljonic::core::equal(cljonic::core::nthnext(values, requested), cljonic::core::vector(2, 3)) &&
        cljonic::core::equal(cljonic::core::nthrest(values, requested), cljonic::core::vector(2, 3)) &&
        cljonic::core::equal(cljonic::core::drop(-requested, values), values) &&
        cljonic::core::drop(100, values).count() == 0 &&
        cljonic::core::equal(cljonic::core::drop(requested, cljonic::core::queue(1, 2, 3)),
                             cljonic::core::vector(2, 3)) &&
        cljonic::core::equal(cljonic::core::drop(requested, cljonic::core::string<4>("abc")),
                             cljonic::core::vector('b', 'c')) &&
        cljonic::core::equal(values, cljonic::core::vector(1, 2, 3));
    const auto repeated = cljonic::core::drop(requested, cljonic::core::repeat(3, 7));
    const auto cycled = cljonic::core::drop(requested, cljonic::core::cycle(values));
    const auto producers_ok =
        cljonic::concepts_detail::is_cljonic_producer_v<decltype(repeated)> &&
        cljonic::core::equal(cljonic::core::drop(requested, cljonic::core::range(1, 4)), cljonic::core::vector(2, 3)) &&
        cljonic::core::equal(repeated, cljonic::core::vector(7, 7)) &&
        cljonic::core::drop(requested, cljonic::core::cycle(cljonic::Vector<int, 0>{})).count() == 0 &&
        cycled.count() == cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE - requested;

    int calls = 0;
    const auto produced = cljonic::core::repeatedly(4, [&calls]() noexcept {
        ++calls;
        return calls;
    });
    const auto initial_calls = calls;
    const auto generated = cljonic::core::drop(requested, produced);
    const auto count_after_construction = calls;
    const auto callbacks_ok = calls == initial_calls && generated.count() >= 2 && calls > count_after_construction;

    int steps = 0;
    const auto iterated = cljonic::core::iterate(
        [&steps](int value) noexcept {
            ++steps;
            return value + 1;
        },
        1);
    const auto suffix = cljonic::core::drop(requested, iterated);
    const auto initial_steps = steps;
    const auto first = suffix(0);
    return collections_ok && producers_ok && callbacks_ok && initial_steps == 0 && first == 2 && steps > 0;
}

} // namespace cljonic::no_heap::probes
