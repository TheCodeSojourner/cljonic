#pragma once

#include <cljonic-concepts.hpp>

#include <concepts>
#include <type_traits>

namespace cljonic::core {

/** \anchor IsEven
 * The \b is_even free function reports whether a supported integral scalar value is divisible by two.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(is_even(4));
   static_assert(!is_even(3));
   int runtime_value = 6;
   const bool at_runtime = is_even(runtime_value);
   return at_runtime ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts::SupportedIntegralScalar<T>
[[nodiscard]] constexpr auto is_even(const T& value) noexcept -> bool {
    return value % T{2} == T{};
}

template <typename T>
    requires(!concepts::SupportedIntegralScalar<T>)
constexpr auto is_even([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>, "cljonic::is_even: supported integral scalar operand required.");
}

} // namespace cljonic::core
