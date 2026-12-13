#pragma once

#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

/** \anchor Present
 * Reports whether a TryResult contains an explicitly present candidate.
 */
template <concepts::NothrowCollectionElement T>
[[nodiscard]] constexpr auto present(const TryResult<T>& result) noexcept -> bool {
    return result.present;
}

} // namespace cljonic::core
