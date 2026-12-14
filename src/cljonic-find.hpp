#pragma once

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-presence.hpp>

namespace cljonic::core {

namespace find_detail {

template <typename M, typename K>
concept FindKeyAdmissible = concepts::CljonicMap<M> && concepts::SafeImplicitConversion<typename M::key_type, K>;

template <typename M, typename K>
constexpr auto diagnose_find_key() noexcept -> void {
    if constexpr (!concepts::CljonicMap<M>) {
        static_assert(concepts_detail::dependent_false<M>, "cljonic::find: the first argument must be a Map.");
    } else {
        static_assert(concepts_detail::dependent_false<M, K>,
                      "cljonic::find: the key must safely convert to the Map's key type.");
    }
}

template <typename... Args>
constexpr auto diagnose_find_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::find: expected exactly a Map and a key.");
}

template <typename M, typename K>
constexpr auto diagnose_try_find_key() noexcept -> void {
    if constexpr (!concepts::CljonicMap<M>) {
        static_assert(concepts_detail::dependent_false<M>, "cljonic::try_find: the first argument must be a Map.");
    } else {
        static_assert(concepts_detail::dependent_false<M, K>,
                      "cljonic::try_find: the key must safely convert to the Map's key type.");
    }
}

template <typename... Args>
constexpr auto diagnose_try_find_arity() noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::try_find: expected exactly a Map and a key.");
}

} // namespace find_detail

/** \anchor Find
 * Returns the matching key and value as an owning \ref MapEntry. If the key is absent, returns a default MapEntry; use
 * \ref Contains "contains" when you need to distinguish a missing key from a real default-valued entry.
 *
 * The key must safely convert to the Map's key type. Other collection types, unsupported keys, and wrong arities are
 * rejected with a targeted compile-time diagnostic.
 *
 * Use \ref TryFind "try_find" when the stored entry and explicit presence must travel together.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   // Compile-time demonstration.
   constexpr auto m_const = hash_map(1, 100, 2, 200);
   static_assert(find(m_const, 2) == map_entry(2, 200));
   static_assert(find(m_const, 9) == MapEntry<int, int>{});
   static_assert(!contains(m_const, 9));

   // Runtime demonstration.
   const auto m_runtime = hash_map(1, 100, 2, 200);
   const auto entry = find(m_runtime, 2);
   return (first(entry) == 2 && last(entry) == 200 &&
           find(m_runtime, 9) == MapEntry<int, int>{})
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename M, typename K>
    requires find_detail::FindKeyAdmissible<M, K>
[[nodiscard]] constexpr auto find(const M& map, const K& key) noexcept -> M::value_type {
    using Key = M::key_type;
    using Entry = M::value_type;
    const Key converted_key{key};
    for (const auto& entry : map) {
        if (entry.key == converted_key) {
            return entry;
        }
    }
    return Entry{};
}

template <typename M, typename K>
    requires(!find_detail::FindKeyAdmissible<M, K>)
constexpr auto find([[maybe_unused]] const M& map, [[maybe_unused]] const K& key) noexcept -> void {
    find_detail::diagnose_find_key<M, K>();
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto find([[maybe_unused]] Args&&... args) noexcept -> void {
    find_detail::diagnose_find_arity<Args...>();
}

/** \anchor TryFind
 * Returns a presence-carrying result for a Map key lookup.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto map = hash_map(1, 100, 2, 200);
   constexpr auto present_entry = try_find(map, 2);
   constexpr auto absent_entry = try_find(map, 9);
   static_assert(present(present_entry));
   static_assert(!present(absent_entry));
   static_assert(deref(present_entry) == map_entry(2, 200));
   static_assert(deref(absent_entry, map_entry(9, 90)) == map_entry(9, 90));

   const auto runtime_map = hash_map(1, 100, 2, 200);
   const auto runtime_key = 2;
   const auto runtime_result = try_find(runtime_map, runtime_key);

   if (runtime_result) {
     const auto entry = deref(runtime_result);
     return equal(entry, map_entry(2, 200)) ? 0 : 1;
   }
   return 1;
 }
 ~~~~~
 */
template <typename M, typename K>
    requires find_detail::FindKeyAdmissible<M, K>
[[nodiscard]] constexpr auto try_find(const M& map, const K& key) noexcept -> TryResult<typename M::value_type> {
    using Key = M::key_type;
    using Entry = M::value_type;
    const Key converted_key{key};
    for (const auto& entry : map) {
        if (entry.key == converted_key) {
            return TryResult<Entry>{entry, true};
        }
    }
    return TryResult<Entry>{Entry{}, false};
}

template <typename M, typename K>
    requires(!find_detail::FindKeyAdmissible<M, K>)
constexpr auto try_find([[maybe_unused]] const M& map, [[maybe_unused]] const K& key) noexcept -> void {
    find_detail::diagnose_try_find_key<M, K>();
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto try_find([[maybe_unused]] Args&&... args) noexcept -> void {
    find_detail::diagnose_try_find_arity<Args...>();
}

} // namespace cljonic::core
