#pragma once

#include <cljonic-concepts.hpp>

#include <concepts>
#include <type_traits>

namespace cljonic::core {

/** \anchor IsZero
 * The \b is_zero free function reports whether a supported integral scalar value is zero.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(is_zero(0));
   static_assert(!is_zero(1));
   int runtime_value = 0;
   const bool at_runtime = is_zero(runtime_value);
   return at_runtime ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts::SupportedIntegralScalar<T>
[[nodiscard]] constexpr auto is_zero(const T& value) noexcept -> bool {
    return value == T{};
}

template <typename T>
constexpr auto is_zero([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>, "cljonic::is_zero: supported integral scalar operand required.");
}

} // namespace cljonic::core
