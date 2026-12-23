#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto flatten_probe() noexcept -> bool {
    volatile int value_raw = 2;
    const auto value = value_raw;
    const cljonic::Vector<cljonic::Vector<int, 2>, 2> nested{
        cljonic::Vector<int, 2>{1, value},
        cljonic::Vector<int, 2>{3},
    };
    const auto result = cljonic::core::flatten(nested);
    const auto materialized = cljonic::core::into(cljonic::core::vector<int, 3>(), result);
    const auto interleaved_nested = cljonic::core::interleave(
        cljonic::Vector<cljonic::Vector<int, 1>, 2>{cljonic::Vector<int, 1>{1}, cljonic::Vector<int, 1>{2}},
        cljonic::Vector<cljonic::Vector<int, 1>, 2>{cljonic::Vector<int, 1>{3}, cljonic::Vector<int, 1>{4}});
    const auto interleaved_result = cljonic::core::flatten(interleaved_nested);
    return result.count() == 3 && cljonic::core::equal(materialized, cljonic::core::vector(1, 2, 3)) &&
           cljonic::core::equal(cljonic::core::rest(result), cljonic::core::vector(2, 3)) && nested.count() == 2 &&
           result.is_finite() && cljonic::core::fits_into(cljonic::core::vector<int, 3>(), result) &&
           cljonic::core::equal(interleaved_result, cljonic::core::vector(1, 3, 2, 4));
}

} // namespace cljonic::no_heap::probes
