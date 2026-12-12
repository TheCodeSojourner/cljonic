#pragma once

#include <cljonic-atom.hpp>
#include <cljonic-concepts.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace cljonic {

template <concepts::NothrowCollectionElement T>
struct TryResult;

namespace presence_detail {

template <typename T>
struct IsTryResult : std::false_type {};

template <typename T>
struct IsTryResult<TryResult<T>> : std::true_type {};

} // namespace presence_detail

/** \anchor TryResult
 * A bounded, stack-only aggregate carrying a candidate value and explicit presence.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr TryResult<int> present_default{0, true};
   constexpr TryResult<int> absent_default{0, false};
   static_assert(present(present_default));
   static_assert(!present(absent_default));
   static_assert(deref(present_default) == 0);
   static_assert(deref(present_default, 7) == 0);
   static_assert(deref(absent_default, 7) == 7);

   const int runtime_value = 42;
   const TryResult<int> runtime_present{runtime_value, true};
   const TryResult<int> runtime_absent{0, false};
   if (runtime_present) {
     return deref(runtime_present) == runtime_value &&
                    deref(runtime_absent, runtime_value) == runtime_value
                ? 0
                : 1;
   }
   return 1;
 }
 ~~~~~
 */
template <concepts::NothrowCollectionElement T>
struct TryResult {
    T value{};
    bool present{};

    [[nodiscard]] constexpr explicit operator bool() const noexcept {
        return present;
    }
};

namespace core {

/** \anchor Present
 * Reports whether a TryResult contains an explicitly present candidate.
 */
template <concepts::NothrowCollectionElement T>
[[nodiscard]] constexpr auto present(const TryResult<T>& result) noexcept -> bool {
    return result.present;
}

/** \anchor TryResultDeref
 * Returns the candidate from a present TryResult, or T{} for an absent result. This overload is also used for the
 * existing cljonic::Atom deref overload.
 */
template <concepts::NothrowCollectionElement T>
[[nodiscard]] constexpr auto deref(const TryResult<T>& result) noexcept -> T {
    return result.present ? result.value : T{};
}

template <concepts::NothrowCollectionElement T, typename F>
    requires concepts::NothrowElementConstruction<T, std::remove_cvref_t<F>>
[[nodiscard]] constexpr auto deref(const TryResult<T>& result, F&& fallback) noexcept -> T {
    return result.present ? result.value : T{std::forward<F>(fallback)};
}

template <typename T>
    requires(!atom_detail::IsAtom<std::remove_cvref_t<T>>::value &&
             !presence_detail::IsTryResult<std::remove_cvref_t<T>>::value)
constexpr auto deref([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::deref: expected one Atom or TryResult, or a TryResult and fallback.");
}

} // namespace core

} // namespace cljonic
