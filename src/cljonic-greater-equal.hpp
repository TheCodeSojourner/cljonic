#pragma once

#include <cljonic-compare.hpp>

namespace cljonic::core {

/** \anchor GreaterEqual
 * The \b greater_equal free function reports whether operands are in non-increasing order.
 *
 * Unary \c greater_equal(x) returns true. Binary and variadic calls reuse the \ref Compare admission and total-order
 * domain and evaluate adjacent operands left to right.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(greater_equal(3));
   static_assert(greater_equal(3, 3));
   static_assert(greater_equal(3, 2, 2));
   static_assert(!greater_equal(1, 2));

   const int runtime_value = 3;
   const bool runtime_result = greater_equal(runtime_value, runtime_value, 1);
   return runtime_result ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires cljonic::concepts_detail::ComparePairAdmissible<T, T>
[[nodiscard]] constexpr auto greater_equal(const T& /* unused */) noexcept -> bool {
    return true;
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs>
[[nodiscard]] constexpr auto greater_equal(const Lhs& lhs, const Rhs& rhs) noexcept -> bool {
    return cljonic::core::compare(lhs, rhs) >= 0;
}

template <typename Lhs, typename Rhs, typename Third>
    requires cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs> &&
             cljonic::concepts_detail::ComparePairAdmissible<Rhs, Third>
[[nodiscard]] constexpr auto greater_equal(const Lhs& lhs, const Rhs& rhs, const Third& third) noexcept -> bool {
    return cljonic::core::compare(lhs, rhs) >= 0 && cljonic::core::compare(rhs, third) >= 0;
}

template <typename Lhs, typename Rhs, typename Third, typename Fourth, typename... Rest>
    requires cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs>
[[nodiscard]] constexpr auto greater_equal(const Lhs& lhs, const Rhs& rhs, const Third& third, const Fourth& fourth,
                                           const Rest&... rest) noexcept -> bool {
    return cljonic::core::compare(lhs, rhs) >= 0 && greater_equal(rhs, third, fourth, rest...);
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto greater_equal([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(
        cljonic::concepts_detail::dependent_false<Args...>,
        "cljonic::greater_equal: requires at least one admitted scalar, sequential, String, or Variant operand.");
}

template <typename T>
constexpr auto greater_equal([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<T>,
                  "cljonic::greater_equal: unary operand must satisfy the admitted Compare ordering domain.");
}

template <typename Lhs, typename Rhs>
    requires(!cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs>)
constexpr auto greater_equal([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::greater_equal: binary operands must satisfy the admitted Compare ordering domain.");
}

template <typename Lhs, typename Rhs, typename Third>
    requires(!cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs> ||
             !cljonic::concepts_detail::ComparePairAdmissible<Rhs, Third>)
constexpr auto greater_equal([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs,
                             [[maybe_unused]] const Third& third) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::greater_equal: variadic operands must satisfy adjacent admitted Compare ordering pairs.");
}

} // namespace cljonic::core
