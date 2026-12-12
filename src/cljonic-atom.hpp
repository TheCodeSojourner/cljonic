#pragma once

#include <cljonic-concepts.hpp>

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

namespace cljonic {

template <concepts::NothrowCollectionElement T>
class Atom;

namespace atom_detail {

template <typename T>
struct Access;

template <typename T>
struct IsAtom : std::false_type {};

template <typename T>
struct IsAtom<Atom<T>> : std::true_type {};

} // namespace atom_detail

/** \anchor Atom
 * An \b Atom is a single-threaded mutable reference to one cljonic value.
 *
 * Construct an Atom with \ref atom "atom(value)". Read it with \ref Deref "deref", replace it with \ref Reset "reset",
 * or update it exactly once with \ref Swap "swap". See \ref AtomFactory "the atom(value) example".
 */
template <concepts::NothrowCollectionElement T>
class Atom {
  public:
    constexpr explicit Atom(const T& value) noexcept : value_(value) {
    }

    constexpr explicit Atom(T&& value) noexcept : value_(std::move(value)) {
    }

    constexpr Atom(const Atom&) noexcept = default;
    constexpr Atom& operator=(const Atom&) noexcept = default;

  private:
    T value_{};

    template <typename U>
    friend struct atom_detail::Access;
};

namespace atom_detail {

template <typename T>
struct Access {
    [[nodiscard]] static constexpr auto get(const Atom<T>& atom) noexcept -> const T& {
        return atom.value_;
    }

    static constexpr auto get(Atom<T>& atom) noexcept -> T& {
        return atom.value_;
    }
};

} // namespace atom_detail

namespace core {

/** \anchor AtomFactory
 * The \b atom free function API constructs an \ref Atom containing exactly one initial value. Read the value with \ref
 * Deref "deref", replace it with \ref Reset "reset", or update it exactly once with \ref Swap "swap".
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto initial = atom(7);
  static_assert(deref(initial) == 7);

  constexpr auto compile_profile = [] {
    auto state = atom(hash_map(1, 100, 2, 200));
    reset(state, hash_map(1, 110, 2, 220));
    swap(state, [](const auto &profile) noexcept {
      return assoc(profile, 1, profile(1) + 5, 2, profile(2) + 10);
    });

    return deref(state)(1) == 115 && deref(state)(2) == 230;
  }();
  static_assert(compile_profile);

  const auto runtime_amount = 300;
  const auto runtime_delta = 20;
  auto runtime_profile =
      atom(hash_map(1, runtime_amount, 2, runtime_amount + 100));

  reset(runtime_profile, hash_map(1, runtime_amount + runtime_delta, 2,
                                  runtime_amount + runtime_delta + 100));
  swap(runtime_profile, [runtime_delta](const auto &profile) noexcept {
    return assoc(profile, 1, profile(1) + runtime_delta, 2,
                 profile(2) + runtime_delta);
  });

  return deref(runtime_profile)(1) == 340 && deref(runtime_profile)(2) == 440
             ? 0
             : 1;
}
~~~~~
 */
template <typename T>
    requires concepts::NothrowCollectionElement<std::remove_cvref_t<T>>
[[nodiscard]] constexpr auto atom(T&& value) noexcept -> Atom<std::remove_cvref_t<T>> {
    using Stored = std::remove_cvref_t<T>;
    return Atom<Stored>{static_cast<Stored>(std::forward<T>(value))};
}

template <typename T>
    requires(!concepts::NothrowCollectionElement<std::remove_cvref_t<T>>)
constexpr auto atom([[maybe_unused]] const T& value) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T>,
                  "cljonic::atom: the initial value must satisfy NothrowCollectionElement.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto atom([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::atom: expected exactly one initial value.");
}

/** \anchor Deref
 * Reads the current value of an \ref Atom. See \ref AtomFactory "the example" for construction, replacement, update,
 * and read examples.
 */
template <typename T>
[[nodiscard]] constexpr auto deref(const Atom<T>& atom) noexcept -> T {
    return atom_detail::Access<T>::get(atom);
}

template <typename Arg, typename... Args>
    requires(!atom_detail::IsAtom<std::remove_cvref_t<Arg>>::value || sizeof...(Args) != 0U)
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

/** \anchor Reset
 * Replaces the current value of an \ref Atom and returns the replacement value. See \ref AtomFactory "the example" for
 * construction, replacement, update, and read examples.
 */
template <typename T, typename Replacement>
    requires concepts::NothrowElementConstruction<T, std::remove_cvref_t<Replacement>>
constexpr auto reset(Atom<T>& atom, Replacement&& replacement) noexcept -> T {
    T next{std::forward<Replacement>(replacement)};
    atom_detail::Access<T>::get(atom) = next;
    return next;
}

template <typename T, typename Replacement>
    requires concepts::NothrowElementConstruction<T, std::remove_cvref_t<Replacement>>
constexpr auto reset(Atom<T>&& atom, Replacement&& replacement) noexcept -> T {
    return reset(static_cast<Atom<T>&>(atom), std::forward<Replacement>(replacement));
}

template <typename T, typename Replacement>
    requires(!concepts::NothrowElementConstruction<T, std::remove_cvref_t<Replacement>>)
constexpr auto reset([[maybe_unused]] Atom<T>& atom, [[maybe_unused]] const Replacement& replacement) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Replacement>,
                  "cljonic::reset: the replacement must safely convert to T and construct without throwing.");
}

template <typename T, typename Replacement>
    requires(!concepts::NothrowElementConstruction<T, std::remove_cvref_t<Replacement>>)
constexpr auto reset([[maybe_unused]] Atom<T>&& atom, [[maybe_unused]] const Replacement& replacement) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<T, Replacement>,
                  "cljonic::reset: the replacement must safely convert to T and construct without throwing.");
}

template <typename T, typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto reset([[maybe_unused]] Atom<T>& atom, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Args...>,
                  "cljonic::reset: expected exactly one replacement value.");
}

template <typename T, typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto reset([[maybe_unused]] Atom<T>&& atom, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Args...>,
                  "cljonic::reset: expected exactly one replacement value.");
}

template <typename Arg, typename... Args>
    requires(!atom_detail::IsAtom<std::remove_cvref_t<Arg>>::value)
constexpr auto reset([[maybe_unused]] const Arg& arg, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Arg, Args...>,
                  "cljonic::reset: expected exactly one Atom and one replacement value.");
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto reset([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::reset: expected exactly one Atom and one replacement value.");
}

/** \anchor Swap
 * Invokes an update exactly once with the current Atom value and stores its result. See \ref AtomFactory "the example"
 * for construction, replacement, update, and read examples.
 */
template <typename T, typename Update>
    requires std::invocable<const Update&, const T&> && std::is_nothrow_invocable_v<const Update&, const T&> &&
             concepts::NothrowElementConstruction<T, std::invoke_result_t<const Update&, const T&>>
constexpr auto swap(Atom<T>& atom, const Update& update) noexcept -> T {
    T next{std::invoke(update, atom_detail::Access<T>::get(atom))};
    atom_detail::Access<T>::get(atom) = next;
    return next;
}

template <typename T, typename Update>
    requires std::invocable<const Update&, const T&> && std::is_nothrow_invocable_v<const Update&, const T&> &&
             concepts::NothrowElementConstruction<T, std::invoke_result_t<const Update&, const T&>>
constexpr auto swap(Atom<T>&& atom, const Update& update) noexcept -> T {
    return swap(static_cast<Atom<T>&>(atom), update);
}

template <typename T, typename Update>
    requires(!std::invocable<const Update&, const T&> || !std::is_nothrow_invocable_v<const Update&, const T&> ||
             !concepts::NothrowElementConstruction<T, std::invoke_result_t<const Update&, const T&>>)
constexpr auto swap([[maybe_unused]] Atom<T>& atom, [[maybe_unused]] const Update& update) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Update>,
                  "cljonic::swap: update must be noexcept invocable once with const T&, and its result "
                  "must safely convert to T without throwing.");
}

template <typename T, typename Update>
    requires(!std::invocable<const Update&, const T&> || !std::is_nothrow_invocable_v<const Update&, const T&> ||
             !concepts::NothrowElementConstruction<T, std::invoke_result_t<const Update&, const T&>>)
constexpr auto swap([[maybe_unused]] Atom<T>&& atom, [[maybe_unused]] const Update& update) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Update>,
                  "cljonic::swap: update must be noexcept invocable once with const T&, and its result "
                  "must safely convert to T without throwing.");
}

template <typename T, typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto swap([[maybe_unused]] Atom<T>& atom, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Args...>, "cljonic::swap: expected exactly one update function.");
}

template <typename T, typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto swap([[maybe_unused]] Atom<T>&& atom, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<T, Args...>, "cljonic::swap: expected exactly one update function.");
}

template <typename Arg, typename... Args>
    requires(!atom_detail::IsAtom<std::remove_cvref_t<Arg>>::value)
constexpr auto swap([[maybe_unused]] const Arg& arg, [[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Arg, Args...>,
                  "cljonic::swap: expected exactly one Atom and one update function.");
}

template <typename... Args>
    requires(sizeof...(Args) == 0U)
constexpr auto swap([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::swap: expected exactly one Atom and one update function.");
}

} // namespace core

} // namespace cljonic
