#pragma once

#include <cljonic-get.hpp>

namespace cljonic::core {

/** \anchor HasGet
 * The \b has_get free function reports whether \ref Get "get" can locate an admitted lookup key or index.
 *
 * It accepts the existing Lookup and Indexed collection domains. Presence does not require comparing the candidate
 * value.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto map = hash_map(1, 100, 2, 200);
   static_assert(has_get(values, 0));
   static_assert(has_get(values, 1));
   static_assert(!has_get(values, 9));
   static_assert(has_get(map, 1));
   static_assert(!has_get(map, 9));

   const auto runtime_values = vector(30, 40);
   const auto runtime_map = hash_map(10, 100, 20, 200);
   const auto runtime_present = has_get(runtime_values, 1);
   const auto runtime_absent = has_get(runtime_values, 9);
   const auto runtime_map_present = has_get(runtime_map, 20);
   const auto runtime_map_absent = has_get(runtime_map, 99);
   return runtime_present && !runtime_absent && runtime_map_present &&
                  !runtime_map_absent
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename C, typename K>
    requires concepts_detail::GetKeyAdmissible<C, K>
[[nodiscard]] constexpr auto has_get(const C& collection, const K& key) noexcept -> bool {
    return collection.contains(key);
}

template <typename C, typename K>
    requires(!concepts_detail::GetKeyAdmissible<C, K>)
constexpr auto has_get([[maybe_unused]] const C& collection, [[maybe_unused]] const K& key) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C, K>,
                  "cljonic::has_get: expected a Lookup or Indexed collection and an admitted key.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto has_get([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::has_get: expected exactly a Lookup or Indexed collection and a key.");
}

} // namespace cljonic::core
