#pragma once

#include <cljonic-concepts.hpp>

#include <concepts>
#include <type_traits>

namespace cljonic::core {

/** \anchor IsOdd
 * The \b is_odd free function reports whether a supported integral scalar value is not divisible by two.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(is_odd(3));
   static_assert(!is_odd(4));
   int runtime_value = 7;
   const bool at_runtime = is_odd(runtime_value);
   return at_runtime ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts::SupportedIntegralScalar<T>
[[nodiscard]] constexpr auto is_odd(const T& value) noexcept -> bool {
    return value % T{2} != T{};
}

template <typename T>
constexpr auto is_odd([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>, "cljonic::is_odd: supported integral scalar operand required.");
}

} // namespace cljonic::core
