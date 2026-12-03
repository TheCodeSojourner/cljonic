#pragma once

#include <cljonic-concepts.hpp>

#include <type_traits>
#include <utility>

namespace cljonic::core {

namespace constantly_detail {

template <typename T>
struct ConstantlyCallable {
    T value;

    constexpr explicit ConstantlyCallable(T value_value) noexcept(std::is_nothrow_move_constructible_v<T>)
        : value(std::move(value_value)) {
    }

    template <typename... Args>
    [[nodiscard]] constexpr auto operator()([[maybe_unused]] Args&&... args) const
        noexcept(std::is_nothrow_copy_constructible_v<T>) -> T {
        return value;
    }
};

} // namespace constantly_detail

/** \anchor Constantly
 * The \b constantly higher-order function captures a value and returns a function.
 *
 * The returned function returns the captured value for every invocation.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto answer = constantly(42);
   static_assert(answer() == 42);
   static_assert(answer(1, 2, 3) == 42);

   constexpr auto numbers = constantly(vector(1, 2, 3));
   constexpr auto returned = numbers(0);
   static_assert(returned(0) == 1);
   static_assert(returned(2) == 3);

   const auto runtime_value = 7;
   const auto runtime_answer = constantly(runtime_value);
   const auto runtime_result = runtime_answer(100, runtime_value);

   return runtime_result == 7 && runtime_value == 7 ? 0 : 1;
 }
 ~~~~~
 */
template <typename T>
    requires std::is_nothrow_copy_constructible_v<std::remove_cvref_t<T>>
[[nodiscard]] constexpr auto constantly(T&& value) noexcept(
    std::is_nothrow_constructible_v<constantly_detail::ConstantlyCallable<std::remove_cvref_t<T>>,
                                    std::remove_cvref_t<T>>)
    -> constantly_detail::ConstantlyCallable<std::remove_cvref_t<T>> {
    using StoredValue = std::remove_cvref_t<T>;
    return constantly_detail::ConstantlyCallable<StoredValue>{
        static_cast<StoredValue>(std::forward<T>(value)),
    };
}

template <typename T>
    requires(!std::is_nothrow_copy_constructible_v<std::remove_cvref_t<T>>)
constexpr auto constantly([[maybe_unused]] T&& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::constantly: the value must be nothrow copy constructible.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto constantly([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::constantly: expected exactly one value.");
}

} // namespace cljonic::core
