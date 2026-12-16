#pragma once

#include <cstddef>
#include <ranges>
#include <utility>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>

namespace cljonic::core {

/** \anchor TakeNth
 * The \b take_nth free function returns a finite owning TakeNthProducer. It emits elements at every requested
 * zero-based stride from one cljonic source. Use \c take_nth(n, source) with any cljonic source.
 *
 * The result begins with the first observed element and then includes offsets \c n, \c 2n, and so on within the
 * source's original bounded observation window. A stride of one returns the complete window. Zero or negative strides
 * return an empty typed vector. \ref Map "Map" and \ref Set "Set" traversal order is semantically unordered.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4, 5);
   constexpr auto selected = take_nth(2, values);
   static_assert(equal(selected, vector(1, 3, 5)));
   static_assert(equal(take_nth(1, values), values));
   static_assert(is_empty(take_nth(0, values)));
   constexpr auto nested = take_nth(2, take_nth(2, vector(1, 2, 3, 4, 5, 6)));
   static_assert(equal(nested, vector(1, 5)));

   const auto source = queue(10, 20, 30, 40);
   return equal(take_nth(2, source), vector(10, 30)) &&
                  equal(source, queue(10, 20, 30, 40))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class TakeNthProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Source>
struct producer_traits<cljonic::core::TakeNthProducer<Count, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::take_nth;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class TakeNthProducer {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    class const_iterator {
      public:
        using value_type = TakeNthProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        constexpr const_iterator(const Source& source, std::size_t stride) noexcept
            : iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(TakeNthProducer::observed_count(source)), stride_(stride) {
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return *iterator_;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U || iterator_ == end_) {
                remaining_ = 0U;
                return *this;
            }
            advance_to_next_emission();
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
        constexpr void advance_to_next_emission() noexcept {
            for (std::size_t offset = 0U; offset < stride_; ++offset) {
                advance_one();
            }
        }

        constexpr void advance_one() noexcept {
            if (iterator_ == end_ || remaining_ == 0U) {
                remaining_ = 0U;
                return;
            }
            ++iterator_;
            --remaining_;
        }
        std::ranges::iterator_t<const Source> iterator_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
        std::size_t stride_{1U};
    };

    constexpr explicit TakeNthProducer(Count stride, const Source& source) noexcept
        : stride_(concepts_detail::normalize_producer_count(stride)), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return stride_ == 0U ? const_iterator{} : const_iterator{source_, stride_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] static constexpr auto observed_count(const Source& source) noexcept -> std::size_t {
        if (std::ranges::begin(source) == std::ranges::end(source)) {
            return 0U;
        }
        return std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                     CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        if (stride_ == 0U) {
            return 0U;
        }
        const auto observed = observed_count(source_);
        return observed == 0U ? 0U : 1U + ((observed - 1U) / stride_);
    }

  private:
    std::size_t stride_{0U};
    std::remove_cvref_t<Source> source_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto take_nth(Count stride, const Source& source) noexcept
    -> TakeNthProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>> {
    return TakeNthProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>{stride, source};
}

template <typename Count, typename Source>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto take_nth([[maybe_unused]] Count stride, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<Count, Source>,
        "cljonic::take_nth: expected a non-boolean, non-character integer stride whose nonnegative range fits "
        "std::size_t, followed by exactly one cljonic source. "
        "MapEntry inputs and external C++ ranges are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto take_nth([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::take_nth: expected exactly two arguments: a non-boolean, non-character integer stride "
                  "whose nonnegative range fits std::size_t and one cljonic source.");
}

} // namespace cljonic::core
