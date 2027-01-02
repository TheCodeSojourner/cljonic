#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>

#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::concepts_detail {

template <typename Count, typename Source>
concept DropProducerDefaultConstructible =
    std::is_nothrow_default_constructible_v<Count> && concepts::NothrowCollectionElement<Source>;

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor Drop
 * The \b drop free function removes a requested prefix from one cljonic source and returns a finite owning \b
 * DropProducer. Use \c drop(count, source) with any cljonic source.
 *
 * Counts follow the \ref implicit-conversions "safe count conversion rules": signed or unsigned integers whose
 * nonnegative ranges fit std::size_t, excluding Boolean and character types. Zero or negative counts drop nothing. The
 * result is lazy and has the source element type.
 *
 * Dropping consumes the original observation window; it does not start a fresh window for a producer. For example,
 * dropping three elements from an unbounded producer with observation cap 100 returns 97 elements, not 100. Requests
 * covering the original window's count bound yield no elements without traversal or callbacks. Otherwise skipped and
 * retained values follow the producer's existing traversal callback timing, without advancing beyond the original
 * window. Empty sources invoke no callbacks, including Cycle over an empty source.
 *
 * The result follows source traversal order; Map and Set order is not semantically significant. Queue traversal is
 * FIFO, String yields characters, and Map yields MapEntry values. The source value is preserved. Repeatedly callback
 * state held by value is preserved; referenced or static state remains shared. MapEntry inputs and external C++ ranges
 * are not supported. The operation is constexpr, non-throwing, and non-allocating.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4);
   constexpr auto suffix = drop(2, values);
   static_assert(equal(suffix, vector(3, 4)));
   static_assert(equal(drop(-1, values), values));
   static_assert(is_empty(drop(10, values)));
   static_assert(equal(values, vector(1, 2, 3, 4)));

   const auto requested = 2;
   const auto source = queue(10, 20, 30, 40);
   const auto runtime_suffix = drop(requested, source);
   const auto generated = drop(requested, range(1, 5));
   return equal(runtime_suffix, vector(30, 40)) &&
                  equal(generated, vector(3, 4)) &&
                  equal(source, queue(10, 20, 30, 40))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class DropProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Source>
struct producer_traits<cljonic::core::DropProducer<Count, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = true;
    static constexpr producer_kind kind = producer_kind::drop;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class DropProducer {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    constexpr DropProducer() noexcept
        requires cljonic::concepts_detail::DropProducerDefaultConstructible<Count, Source>
        : source_(Source{}) {
    }

    class const_iterator {
      public:
        using value_type = DropProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        constexpr const_iterator(const Source& source, const DropProducer& producer) noexcept
            : iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(producer.window_bound() - producer.count_) {
            std::ranges::advance(iterator_, producer.count_, end_);
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return *iterator_;
        }

        [[nodiscard]] constexpr auto operator[](std::size_t index) const noexcept -> value_type {
            return *std::ranges::next(iterator_, index, end_);
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ <= 1U) {
                remaining_ = 0U;
                return *this;
            }
            ++iterator_;
            --remaining_;
            if (iterator_ == end_) {
                remaining_ = 0U; // LCOV_EXCL_LINE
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

    constexpr explicit DropProducer(Count count, const Source& source) noexcept
        : count_(concepts_detail::normalize_producer_count(count)), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        if (count_ >= window_bound()) {
            return const_iterator{};
        }
        return const_iterator{source_, *this};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto operator()(std::size_t index) const noexcept -> value_type {
        if (index >= count()) {
            return value_type{};
        }
        std::size_t observed = 0U;
        for (const_iterator iterator = begin(); iterator != end(); ++iterator) {
            if (observed++ == index) {
                return *iterator;
            }
        }
        return value_type{}; // LCOV_EXCL_LINE
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        const auto bound = window_bound();
        if (count_ >= bound) {
            return 0U;
        }
        const auto actual = observed_count(bound);
        return actual > count_ ? actual - count_ : 0U;
    }

  private:
    [[nodiscard]] constexpr auto observed_count(std::size_t bound) const noexcept -> std::size_t {
        std::size_t actual = 0U;
        for (const auto& element : source_) {
            (void)element;
            ++actual;
            if (actual == bound) {
                break;
            }
        }
        return actual;
    }

    [[nodiscard]] constexpr auto window_bound() const noexcept -> std::size_t {
        return std::min<std::size_t>(source_.count(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

    std::size_t count_{0U};
    std::remove_cvref_t<Source> source_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto drop(Count count, const Source& source) noexcept
    -> DropProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>> {
    return DropProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>{count, source};
}

template <typename Count, typename Source>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto drop([[maybe_unused]] Count count, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Count, Source>,
                  "cljonic::drop: expected a non-boolean, non-character integer count whose nonnegative range fits "
                  "std::size_t, followed by exactly one cljonic source. MapEntry inputs and "
                  "external C++ ranges are not supported.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto drop([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::drop: expected exactly two arguments: a non-boolean, non-character integer count whose "
                  "nonnegative range fits std::size_t and one cljonic source.");
}

} // namespace cljonic::core
