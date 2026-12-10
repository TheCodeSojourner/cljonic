#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto get_in_probe() noexcept -> bool {
    using Inner = Map<int, int, 4>;
    using Root = Map<int, Inner, 4>;

    volatile int runtime_key = 2;
    const int key = runtime_key;
    const Inner inner{MapEntry<int, int>{key, 42}};
    const Root root{MapEntry<int, Inner>{1, inner}};
    const auto nested = get_in(root, vector(1, key), -1);
    const auto missing = get_in(root, vector(1, 9), -1);
    const auto empty = get_in(root, vector<int>());

    const Vector<Inner, 2> root_vector{inner};
    const auto vector_result = get_in(root_vector, vector(0, key), -1);
    const auto vector_missing = get_in(root_vector, vector(3, key), -1);

    return nested == 42 && missing == -1 && empty == root && vector_result == 42 && vector_missing == -1 &&
           root.count() == 1U;
}

} // namespace cljonic::no_heap::probes
