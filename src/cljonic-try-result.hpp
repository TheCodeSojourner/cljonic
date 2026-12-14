#pragma once

#include <cljonic-concepts.hpp>

#include <type_traits>

namespace cljonic {

/** \anchor TryResult
 * A bounded, stack-only aggregate carrying a candidate value and explicit presence.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto map = hash_map(1, 100, 2, 0);
   constexpr auto present_entry = try_find(map, 2);
   constexpr auto absent_entry = try_find(map, 9);
   static_assert(present(present_entry));
   static_assert(!present(absent_entry));
   static_assert(deref(present_entry) == map_entry(2, 0));
   static_assert(deref(absent_entry) == MapEntry<int, int>{});
   static_assert(deref(absent_entry, map_entry(9, 90)) == map_entry(9, 90));

   const auto runtime_map = hash_map(1, 100, 2, 200);
   const auto runtime_key = 2;
   const auto result = try_find(runtime_map, runtime_key);
   return result && equal(deref(result), map_entry(2, 200)) ? 0 : 1;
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

namespace presence_detail {

template <typename T>
struct IsTryResult : std::false_type {};

template <typename T>
struct IsTryResult<TryResult<T>> : std::true_type {};

} // namespace presence_detail

} // namespace cljonic
