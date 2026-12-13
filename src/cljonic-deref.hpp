#pragma once

#include <cljonic-atom.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-presence.hpp>

#include <type_traits>
#include <utility>

namespace cljonic::core {

/** \anchor Deref
 * Reads the current value of an \ref Atom. See \ref AtomFactory "the example" for construction, replacement, update,
 * and read examples.
 */
template <typename T>
[[nodiscard]] constexpr auto deref(const Atom<T>& atom) noexcept -> T {
    return atom_detail::Access<T>::get(atom);
}

/** \anchor TryResultDeref
 * Returns the candidate from a present \ref TryResult "TryResult", or T{} for an absent result.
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

template <concepts::NothrowCollectionElement T, typename F>
    requires(!concepts::NothrowElementConstruction<T, std::remove_cvref_t<F>>)
constexpr auto deref([[maybe_unused]] const TryResult<T>& result, [[maybe_unused]] const F& fallback) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, F>,
                  "cljonic::deref: fallback must safely convert to T and construct without throwing.");
}

template <typename Arg, typename... Args>
    requires((!atom_detail::IsAtom<std::remove_cvref_t<Arg>>::value &&
              !presence_detail::IsTryResult<std::remove_cvref_t<Arg>>::value) ||
             sizeof...(Args) != 0U)
constexpr auto deref([[maybe_unused]] const Arg& arg, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Arg, Args...>,
                  "cljonic::deref: expected one Atom or TryResult, or a TryResult and fallback.");
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto deref([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::deref: expected one Atom or TryResult, or a TryResult and fallback.");
}

} // namespace cljonic::core
