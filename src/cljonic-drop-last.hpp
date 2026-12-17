#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>

#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {

/** \anchor DropLast
 * The \b drop_last free function removes the requested final elements from one cljonic source and lazily returns the
 * retained prefix in a finite owning \b DropLastProducer. Use \c drop_last(count, source), or \c drop_last(source) to
 * remove the final element.
 *
 * Counts follow the \ref implicit-conversions "safe count conversion rules". Zero or negative counts retain the
 * complete observation window. Construction copies the source and count without source traversal or callbacks.
 * Independent count and iteration traversals may repeat pure callback work and use no cache or ring buffer.
 *
 * Map and Set traversal is semantically unordered; Queue is FIFO, String yields characters, and Map yields MapEntry
 * values. Unsupported sources, invalid counts, wrong arities, and MapEntry inputs are rejected with targeted
 * compile-time diagnostics. The operation is constexpr, non-throwing, non-allocating, and uses no RTTI.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = vector(1, 2, 3, 4);
  constexpr auto result = drop_last(2, values);
  static_assert(result.count() == 2);
  static_assert(equal(result, vector(1, 2)));
  static_assert(equal(drop_last(values), vector(1, 2, 3)));
  static_assert(equal(drop_last(-1, values), values));

  const auto source = queue(10, 20, 30, 40);
  const auto runtime_result = drop_last(2, source);
  return equal(runtime_result, vector(10, 20)) &&
                 equal(drop_last(source), vector(10, 20, 30))
             ? 0
             : 1;
}
~~~~~
*/
template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class DropLastProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Source>
struct producer_traits<cljonic::core::DropLastProducer<Count, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = true;
    static constexpr producer_kind kind = producer_kind::drop_last;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
class DropLastProducer {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    class const_iterator {
      public:
        using value_type = DropLastProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        constexpr const_iterator(const Source& source, std::size_t retained) noexcept
            : iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)), remaining_(retained) {
            if (iterator_ == end_) {
                remaining_ = 0U;
            }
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

    constexpr explicit DropLastProducer(Count count, const Source& source) noexcept
        : count_(concepts_detail::normalize_producer_count(count)), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{source_, retained_count()};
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
        return retained_count();
    }

  private:
    [[nodiscard]] constexpr auto window_bound() const noexcept -> std::size_t {
        return std::min<std::size_t>(source_.count(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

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

    [[nodiscard]] constexpr auto retained_count() const noexcept -> std::size_t {
        const auto bound = window_bound();
        if (bound == 0U) {
            return 0U;
        }
        const auto actual = observed_count(bound);
        return actual > count_ ? actual - count_ : 0U;
    }

    std::size_t count_{0U};
    std::remove_cvref_t<Source> source_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto drop_last(Count count, const Source& source) noexcept
    -> DropLastProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>> {
    return DropLastProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>{count, source};
}

template <typename Source>
    requires concepts::CljonicSource<Source> &&
             concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>>
[[nodiscard]] constexpr auto drop_last(const Source& source) noexcept
    -> DropLastProducer<int, std::remove_cvref_t<Source>> {
    return DropLastProducer<int, std::remove_cvref_t<Source>>{1, source};
}

template <typename Count, typename Source>
    requires(!concepts_detail::CountedSourceArguments<Count, Source>)
constexpr auto drop_last([[maybe_unused]] Count count, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<Count, Source>,
        "cljonic::drop_last: expected a non-boolean, non-character integer count whose nonnegative range fits "
        "std::size_t, followed by exactly one cljonic source. "
        "MapEntry inputs and external C++ ranges are not supported.");
}

template <typename Source>
    requires(!concepts::CljonicSource<Source>)
constexpr auto drop_last([[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Source>,
                  "cljonic::drop_last: expected exactly one cljonic source for the default-one overload.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1 && sizeof...(Args) != 2)
constexpr auto drop_last([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::drop_last: expected (count, source) or exactly one source.");
}

} // namespace cljonic::core
