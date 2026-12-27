#pragma once

#include <cljonic-find.hpp>

namespace cljonic::core {

/** \anchor HasFind
 * The \b has_find free function reports whether \ref Find "find" can locate an admitted key in a Map.
 *
 * Presence comes from Map lookup, not equality with a default \ref MapEntry "MapEntry". A present entry may have
 * default-valued fields.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto map = hash_map(1, 100, 2, 0);
   static_assert(has_find(map, 1));
   static_assert(has_find(map, 2));
   static_assert(!has_find(map, 9));

   const auto runtime_map = hash_map(10, 100, 20, 200);
   const auto runtime_present = has_find(runtime_map, 20);
   const auto runtime_absent = has_find(runtime_map, 99);
   return runtime_present && !runtime_absent ? 0 : 1;
 }
 ~~~~~
 */
template <typename M, typename K>
    requires find_detail::FindKeyAdmissible<M, K>
[[nodiscard]] constexpr auto has_find(const M& map, const K& key) noexcept -> bool {
    return contains(map, key);
}

template <typename M, typename K>
    requires(!find_detail::FindKeyAdmissible<M, K>)
constexpr auto has_find([[maybe_unused]] const M& map, [[maybe_unused]] const K& key) noexcept -> void {
    static_assert(concepts_detail::dependent_false<M, K>,
                  "cljonic::has_find: expected a Map and a key admitted by find.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto has_find([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::has_find: expected exactly a Map and a key.");
}

} // namespace cljonic::core
