#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto constantly_probe() noexcept -> bool {
    const auto value = 7;
    const auto answer = cljonic::core::constantly(value);
    const auto vector_answer = cljonic::core::constantly(cljonic::Vector<int, 3>{1, 2, 3});
    const auto first = answer();
    const auto second = answer(100, value);
    const auto returned = vector_answer(0);
    return first == 7 && second == 7 && value == 7 && returned(0) == 1 && returned(2) == 3;
}

} // namespace cljonic::no_heap::probes
