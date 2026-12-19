#pragma once

#include <utility>

#include <cljonic-concepts.hpp>
#include <cljonic-drop.hpp>
#include <cljonic-take.hpp>

namespace cljonic::core {

/** \anchor SplitAt
 * The \b split_at free function returns a pair of finite owning producer views for one cljonic source. Use \c
 * split_at(count, source) with a count followed by a cljonic source.
 *
 * The first view is exactly the result of \c take(count, source), and the second view is exactly the result of \c
 * drop(count, source). The two views own independent source copies and use the same original bounded observation
 * window. Construction performs no source traversal or callback invocation.
 *
 * The returned \c std::pair supports cljonic \ref First "first" and \ref Second "second" projections: \c first(pair)
 * returns the prefix view and \c second(pair) returns the suffix view. C++ structured bindings also provide direct
 * destructuring of the returned pair, for example \c{const auto [prefix, suffix] = split_at(count, source);}. Direct
 * \c .first and \c .second access remains available for C++ interoperability. All of these forms preserve the same
 * pair and producer values; none performs an eager source traversal or constructs a nested result.
 *
 * Count normalization, source admission, exact counting, callback timing, and callback-state behavior follow \ref Take
 * "take" and \ref Drop "drop". Negative counts produce an empty prefix and a complete suffix. A count beyond the
 * source window produces a complete prefix and an empty suffix. Independent traversals may repeat pure callback work.
 * The result uses no cross-view cache or ring buffer.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(1, 2, 3, 4);
  constexpr auto pair = split_at(2, values);
  constexpr auto prefix = first(pair);
  constexpr auto suffix = second(pair);
  static_assert(equal(prefix, vector(1, 2)));
  static_assert(equal(suffix, vector(3, 4)));
  static_assert(is_empty(first(split_at(-1, values))));
  static_assert(equal(second(split_at(-1, values)), values));

  const auto requested = 2;
  const auto source = queue(10, 20, 30, 40);
  const auto [runtime_prefix, runtime_suffix] = split_at(requested, source);
  return equal(runtime_prefix, vector(10, 20)) &&
                 equal(runtime_suffix, vector(30, 40)) &&
                 equal(source, queue(10, 20, 30, 40))
             ? 0
             : 1;
}
~~~~~
 */
template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto split_at(Count count, const Source& source) noexcept
    -> std::pair<TakeProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>,
                 DropProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>> {
    using CountType = std::remove_cvref_t<Count>;
    using SourceType = std::remove_cvref_t<Source>;
    return std::pair<TakeProducer<CountType, SourceType>, DropProducer<CountType, SourceType>>{
        take(count, source),
        drop(count, source),
    };
}

template <typename Count, typename Source>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto split_at([[maybe_unused]] Count count, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Count, Source>,
                  "cljonic::split_at: expected a non-boolean, non-character integer count whose nonnegative range fits "
                  "std::size_t, followed by exactly one cljonic source. MapEntry inputs and "
                  "external C++ ranges are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto split_at([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::split_at: expected exactly two arguments: a non-boolean, non-character integer count whose "
                  "nonnegative range fits std::size_t and one cljonic source.");
}

} // namespace cljonic::core
