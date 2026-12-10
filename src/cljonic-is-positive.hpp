#pragma once

#include <cljonic-concepts.hpp>

#include <concepts>
#include <type_traits>

namespace cljonic::core {

/** \anchor IsPositive
 * The \b is_positive free function reports whether a supported integral scalar value is greater than zero.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(is_positive(1));
   static_assert(!is_positive(0));
   int runtime_value = 2;
   const bool at_runtime = is_positive(runtime_value);
   return at_runtime ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts::SupportedIntegralScalar<T>
[[nodiscard]] constexpr auto is_positive(const T& value) noexcept -> bool {
    return value > T{};
}

template <typename T>
constexpr auto is_positive([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::is_positive: supported integral scalar operand required.");
}

} // namespace cljonic::core
