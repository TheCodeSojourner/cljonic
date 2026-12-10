#pragma once

#include <cljonic-arithmetic.hpp>
#include <cljonic-concepts.hpp>

#include <utility>

namespace cljonic::core {

/** \anchor Min
 * The \b min free function selects the least admitted integral scalar operand.
 *
 * Unary \c min(x) returns \c x unchanged. Binary and variadic calls use one lossless common integral type selected
 * from the complete operand type list. Tied values return the earliest operand converted to that common type.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   static_assert(min(7) == 7);
   static_assert(min(7, 3) == 3);
   static_assert(min(5, 1, 4) == 1);
   static_assert(min(1, 1L, 2) == 1L);

   int runtime_value = 2;
   const auto runtime_result = min(runtime_value, 5, 3);
   return runtime_result == 2 ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires concepts::SupportedIntegralScalar<T>
[[nodiscard]] constexpr auto min(const T& value) noexcept -> std::remove_cvref_t<T> {
    return value;
}

template <typename Lhs, typename Rhs>
    requires arithmetic_detail::IntegerArithmeticPair<Lhs, Rhs>
[[nodiscard]] constexpr auto min(const Lhs& lhs, const Rhs& rhs) noexcept
    -> arithmetic_detail::arithmetic_pack_result_t<Lhs, Rhs> {
    using Common = arithmetic_detail::arithmetic_pack_result_t<Lhs, Rhs>;
    const Common lhs_value{lhs};
    const Common rhs_value{rhs};
    return rhs_value < lhs_value ? rhs_value : lhs_value;
}

template <typename First, typename Second, typename Third, typename... Rest>
    requires arithmetic_detail::IntegerArithmeticPack<First, Second, Third, Rest...>
[[nodiscard]] constexpr auto min(const First& first, const Second& second, const Third& third,
                                 const Rest&... rest) noexcept
    -> arithmetic_detail::arithmetic_pack_result_t<First, Second, Third, Rest...> {
    using Common = arithmetic_detail::arithmetic_pack_result_t<First, Second, Third, Rest...>;
    Common selected{first};
    const Common second_value{second};
    selected = second_value < selected ? second_value : selected;
    const Common third_value{third};
    selected = third_value < selected ? third_value : selected;
    ((selected =
          [&] {
              const Common rest_value{rest};
              return rest_value < selected ? rest_value : selected;
          }()),
     ...);
    return selected;
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto min([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Args...>,
                  "cljonic::min: requires at least one supported integral scalar operand.");
}

template <typename T>
    requires(!concepts::SupportedIntegralScalar<T>)
constexpr auto min([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<T>,
                  "cljonic::min: unary operand must be a supported integral scalar.");
}

template <typename Lhs, typename Rhs>
    requires(!arithmetic_detail::IntegerArithmeticPair<Lhs, Rhs>)
constexpr auto min([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::min: binary operands must be compatible supported integral scalars.");
}

template <typename First, typename Second, typename Third, typename... Rest>
    requires(!arithmetic_detail::IntegerArithmeticPack<First, Second, Third, Rest...>)
constexpr auto min([[maybe_unused]] const First& first, [[maybe_unused]] const Second& second,
                   [[maybe_unused]] const Third& third, [[maybe_unused]] const Rest&... rest) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<First, Second, Third, Rest...>,
                  "cljonic::min: variadic operands must be a lossless supported integral scalar list.");
}

} // namespace cljonic::core
