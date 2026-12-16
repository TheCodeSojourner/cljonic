#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>

#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {

/** \anchor Take
 * The \b take free function returns a finite owning \b TakeProducer for the first requested elements of one cljonic
 * source. Use \c take(count, source) with any cljonic source.
 *
 * Counts follow the \ref implicit-conversions "safe count conversion rules": signed or unsigned integers whose
 * nonnegative ranges fit std::size_t, excluding Boolean and character types. Zero or negative counts return an empty
 * producer. A request larger than the source's observable count returns all observable elements.
 *
 * The result follows source traversal order; Map and Set order is not semantically significant. Queue traversal is
 * FIFO, String yields characters, and Map yields MapEntry values. Construction copies the count and source without
 * source traversal or callback invocation. Iteration is lazy and independent count traversals may repeat callback
 * behavior. The source value and callback state held by value are preserved; referenced or static state remains
 * shared. MapEntry inputs and external C++ ranges are not supported. The operation is constexpr, non-throwing,
 * non-allocating, and uses no result cache or ring buffer.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4);
   constexpr auto prefix = take(2, values);
   static_assert(prefix.is_finite());
   static_assert(prefix.count() == 2);
   static_assert(equal(prefix, vector(1, 2)));
   static_assert(is_empty(take(-1, values)));
   static_assert(equal(values, vector(1, 2, 3, 4)));

   const auto requested = 3;
   const auto source = queue(10, 20, 30, 40);
   const auto runtime_prefix = take(requested, source);
   const auto generated =
       take(requested, iterate([](int value) noexcept { return value + 1; }, 5));
   return equal(runtime_prefix, vector(10, 20, 30)) &&
                  equal(generated, vector(5, 6, 7)) &&
                  equal(source, queue(10, 20, 30, 40))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class TakeProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Source>
struct producer_traits<cljonic::core::TakeProducer<Count, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::take;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class TakeProducer {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    class const_iterator {
      public:
        using value_type = TakeProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        constexpr const_iterator(const Source& source, std::size_t remaining) noexcept
            : iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)), remaining_(remaining) {
            if (iterator_ == end_ || remaining_ == 0U) {
                remaining_ = 0U;
            }
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return *iterator_;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ <= 1U) {
                remaining_ = 0U;
                return *this;
            }
            ++iterator_;
            --remaining_;
            if (iterator_ == end_) {
                remaining_ = 0U;
            }
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            const_iterator previous = *this;
            ++(*this);
            return previous;
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       std::default_sentinel_t sentinel) noexcept -> bool {
            (void)sentinel;
            return iterator.remaining_ == 0U || iterator.iterator_ == iterator.end_;
        }

      private:
        std::ranges::iterator_t<const Source> iterator_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
    };

    constexpr explicit TakeProducer(Count count, const Source& source) noexcept
        : count_(concepts_detail::normalize_producer_count(count)), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        if (count_ == 0U) {
            return const_iterator{};
        }
        const auto limit = std::min<std::size_t>(count_, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
        return const_iterator{source_, limit};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto operator()(std::size_t index) const noexcept -> value_type {
        if (index >= count_) {
            return value_type{};
        }
        std::size_t observed = 0U;
        for (const_iterator iterator = begin(); iterator != end(); ++iterator) {
            if (observed++ == index) {
                return *iterator;
            }
        }
        return value_type{};
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        if (count_ == 0U) {
            return 0U;
        }
        std::size_t result = 0U;
        const auto limit = std::min<std::size_t>(count_, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
        for (const auto& element : source_) {
            (void)element;
            ++result;
            if (result == limit) {
                break;
            }
        }
        return result;
    }

  private:
    std::size_t count_{0U};
    std::remove_cvref_t<Source> source_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto take(Count count, const Source& source) noexcept
    -> TakeProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>> {
    return TakeProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>{count, source};
}

template <typename Count, typename Source>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto take([[maybe_unused]] Count count, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Count, Source>,
                  "cljonic::take: expected a non-boolean, non-character integer count whose nonnegative range fits "
                  "std::size_t, followed by exactly one cljonic source. MapEntry inputs and "
                  "external C++ ranges are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto take([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::take: expected exactly two arguments: a non-boolean, non-character integer count whose "
                  "nonnegative range fits std::size_t and one cljonic source.");
}

} // namespace cljonic::core
