#include "cljonic-no-heap-api.hpp"
#include "probes.hpp"

namespace cljonic::no_heap::probes {

[[nodiscard]] auto atom_probe() noexcept -> bool {
    const auto initial = 7;
    auto state = cljonic::core::atom(initial);
    if (cljonic::core::deref(state) != 7) {
        return false;
    }

    if (cljonic::core::reset(state, 11) != 11) {
        return false;
    }

    int calls = 0;
    const auto updated = cljonic::core::swap(state, [&calls](int value) noexcept {
        ++calls;
        return value + 1;
    });
    return calls == 1 && updated == 12 && cljonic::core::deref(state) == 12;
}

} // namespace cljonic::no_heap::probes
