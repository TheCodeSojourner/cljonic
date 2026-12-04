#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto has_ffirst_probe() noexcept -> bool {
    const auto nested = vector(Vector<int, 2>{1, 2});
    const auto empty_outer = Vector<Vector<int, 2>, 2>{};
    const auto empty_inner = vector(Vector<int, 0>{});
    const auto entry = map_entry(vector(1, 2), 3);
    const auto empty_entry = map_entry(Vector<int, 0>{}, 3);

    auto callback_calls = 0;
    const auto producer = repeatedly(1, [&callback_calls]() noexcept {
        ++callback_calls;
        return vector(1, 2);
    });
    const bool producer_presence = cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U
                                       ? !has_ffirst(producer) && callback_calls == 0
                                       : has_ffirst(producer) && callback_calls == 1;

    return has_ffirst(nested) && !has_ffirst(empty_outer) && !has_ffirst(empty_inner) && has_ffirst(entry) &&
           !has_ffirst(empty_entry) && producer_presence && count(nested) == 1U && nested(0)(0) == 1;
}

} // namespace cljonic::no_heap::probes
