#pragma once

#include <ranges>

#include <cljonic-concepts.hpp>
#include <cljonic-drop-last.hpp>

namespace cljonic::concepts_detail {

template <typename Source>
concept ButLastSourceArguments =
    concepts::CljonicSource<Source> && concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>>;

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor ButLast
 * The \b butlast free function removes the final element of one cljonic source's bounded observation window and lazily
 * returns all preceding elements in a finite owning \b DropLastProducer. Use \c butlast(source) with any supported
 * cljonic source.
 *
 * Construction copies the source and the count value one without traversal or callbacks. Exact count and iteration
 * independently observe the original bounded window; repeated traversals may repeat pure callback work. No result
 * cache or ring buffer is used.
 *
 * For \ref Map "Map" and \ref Set "Set" sources, logical traversal order is semantically unordered. Queue and String
 * order follow their collection traversal, and Map yields value-semantic MapEntry elements.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4);
   constexpr auto prefix = butlast(values);
   static_assert(prefix.count() == 3);
   static_assert(equal(prefix, vector(1, 2, 3)));
   static_assert(butlast(vector<int, 1>(1)).count() == 0);
   static_assert(equal(values, vector(1, 2, 3, 4)));

   const auto source = queue(10, 20, 30);
   const auto result = butlast(source);
   return equal(result, vector(10, 20)) && equal(source, queue(10, 20, 30)) ? 0
                                                                            : 1;
 }
 ~~~~~
 */
template <typename Source>
    requires concepts_detail::ButLastSourceArguments<Source>
[[nodiscard]] constexpr auto butlast(const Source& source) noexcept
    -> DropLastProducer<int, std::remove_cvref_t<Source>> {
    return DropLastProducer<int, std::remove_cvref_t<Source>>{1, source};
}

template <typename Source>
    requires(!concepts_detail::ButLastSourceArguments<Source>)
constexpr auto butlast([[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source>,
                  "cljonic::butlast: expected exactly one cljonic source. "
                  "MapEntry inputs and external C++ ranges are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1)
constexpr auto butlast([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::butlast: expected exactly one cljonic source.");
}

} // namespace cljonic::core
