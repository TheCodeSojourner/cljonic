#pragma once

#include <cljonic-get-in.hpp>

namespace cljonic::core {

/** \anchor HasGetIn
 * The \b has_get_in free function reports whether \ref GetIn "get_in" can resolve a complete nested Map, Set, Vector,
 * or String path.
 *
 * An empty or incomplete path, missing key, and invalid index result in absence.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto inner = hash_map(2, 42);
   constexpr auto root = hash_map(1, inner);
   constexpr auto vector_inner = vector(100, 200);
   constexpr auto vector_root = vector(vector_inner);
   constexpr auto present_path = vector(1, 2);
   constexpr auto absent_path = vector(1, 9);
   static_assert(has_get_in(root, present_path));
   static_assert(!has_get_in(root, absent_path));
   static_assert(has_get_in(vector_root, vector(0, 1)));
   static_assert(!has_get_in(vector_root, vector(0, 9)));

   const auto runtime_inner = hash_map(20, 420);
   const auto runtime_root = hash_map(10, runtime_inner);
   const auto runtime_vector_inner = vector(300, 400);
   const auto runtime_vector_root = vector(runtime_vector_inner);
   const auto runtime_present = has_get_in(runtime_root, vector(10, 20));
   const auto runtime_absent = has_get_in(runtime_root, vector(10, 99));
   const auto runtime_vector_present =
       has_get_in(runtime_vector_root, vector(0, 1));
   const auto runtime_vector_absent =
       has_get_in(runtime_vector_root, vector(0, 9));
   return runtime_present && !runtime_absent && runtime_vector_present &&
                  !runtime_vector_absent
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename C, typename P, std::size_t N>
    requires(cljonic::concepts_detail::get_in_admission_v<C, P, N>)
[[nodiscard]] constexpr auto has_get_in(const C& root, const cljonic::Vector<P, N>& path) noexcept -> bool {
    return cljonic::concepts_detail::get_in_present_impl<C, P, N, 0>(root, path, 0);
}

template <typename C, typename P, std::size_t N>
    requires(!cljonic::concepts_detail::get_in_admission_v<C, P, N>)
constexpr auto has_get_in([[maybe_unused]] const C& root, [[maybe_unused]] const cljonic::Vector<P, N>& path) noexcept
    -> void {
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::has_get_in: the root and every intermediate shape must be Map, Set, Vector, or String.");
}

template <typename C, typename P, typename... Args>
constexpr auto has_get_in([[maybe_unused]] const C& root, [[maybe_unused]] const P& path,
                          [[maybe_unused]] Args&&... args) noexcept -> void
    requires(!cljonic::concepts_detail::is_cljonic_collection_v<P>)
{
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::has_get_in: path must be exactly one cljonic::Vector.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto has_get_in([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Args...>,
                  "cljonic::has_get_in: expected exactly a root and one cljonic::Vector path.");
}

} // namespace cljonic::core
