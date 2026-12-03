#pragma once

#include <cljonic-first.hpp>

namespace cljonic::core {

namespace ffirst_detail {

template <typename T>
concept FirstAdmittedInner =
    concepts::SequenceableCollection<std::remove_cvref_t<T>> || concepts::CljonicProducer<std::remove_cvref_t<T>> ||
    concepts_detail::is_cljonic_map_entry_v<std::remove_cvref_t<T>>;

} // namespace ffirst_detail

/** \anchor Ffirst
 * The \b ffirst free function returns the first element of the first element of a cljonic collection or producer. It
 * is equivalent to applying `first` twice and introduces no materialized nested result.
 *
 * The outer source must be admitted by `first`. The result of the outer `first` operation must also be admitted by
 * `first`. Unsupported outer or inner values and wrong arities are rejected at compile time with a diagnostic naming
 * `ffirst`. Empty outer or inner values return the inner element type's \ref DefaultElement "default value".
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto nested = vector(vector(10, 20), vector(30, 40));
   constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
   constexpr auto empty_inner = vector(Vector<int, 4>{});
   static_assert(ffirst(nested) == 10);
   static_assert(ffirst(empty_outer) == 0);
   static_assert(ffirst(empty_inner) == 0);

   const volatile int raw = 70;
   const int runtime_value = raw;
   const auto runtime_nested = vector(vector(runtime_value, 80));
   return ffirst(runtime_nested) == runtime_value ? 0 : 1;
 }
 ~~~~~
 */
template <concepts::SequenceableCollection C>
    requires ffirst_detail::FirstAdmittedInner<typename C::value_type>
[[nodiscard]] constexpr auto ffirst(const C& source) noexcept -> decltype(first(first(source))) {
    return first(first(source));
}

/** Returns the first element of the first observable producer value. */
template <concepts::CljonicProducer P>
    requires ffirst_detail::FirstAdmittedInner<typename P::value_type>
[[nodiscard]] constexpr auto ffirst(const P& source) noexcept -> decltype(first(first(source))) {
    return first(first(source));
}

template <concepts::SequenceableCollection C>
    requires(!ffirst_detail::FirstAdmittedInner<typename C::value_type>)
constexpr auto ffirst([[maybe_unused]] const C& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::ffirst: expected an outer collection whose first result admits first.");
}

template <concepts::CljonicProducer P>
    requires(!ffirst_detail::FirstAdmittedInner<typename P::value_type>)
constexpr auto ffirst([[maybe_unused]] const P& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<P>,
                  "cljonic::ffirst: expected an outer producer whose first result admits first.");
}

template <typename T>
    requires(!concepts::SequenceableCollection<T> && !concepts::CljonicProducer<T>)
constexpr auto ffirst([[maybe_unused]] const T& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::ffirst: expected one cljonic collection or producer whose nested result admits first.");
}

} // namespace cljonic::core
