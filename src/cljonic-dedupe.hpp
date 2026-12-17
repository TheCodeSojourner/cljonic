#pragma once

#include <cljonic-concepts.hpp>

#include <optional>
#include <ranges>
#include <type_traits>

namespace cljonic {

/** \anchor Dedupe
 * \c dedupe(source) returns an owning producer that removes consecutive duplicate values while preserving source
 * order. It accepts a cljonic collection or producer. Values need stable, non-throwing equality and storage.
 *
 * Creating the producer copies the source and does not traverse or materialize it. Every traversal starts from the
 * source copy. Vector index order, Queue FIFO order, and String character order are preserved. Map and Set traversal
 * order is unspecified. Unbounded sources remain limited by the configured collection maximum.
 *
 * Materialize the result with \ref Into "into" or \ref FitsInto "fits_into". \ref Count "count" and \ref IsEmpty
 * "is_empty" perform fresh bounded traversals.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = dedupe(vector(1, 1, 2, 2, 1));
  static_assert(count(values) == 3);
  static_assert(equal(values, vector(1, 2, 1)));
  static_assert(equal(into(vector<int, 3>(), values), vector(1, 2, 1)));
  static_assert(equal(rest(values), vector(2, 1)));

  const auto runtime_value = 3;
  const auto runtime_values =
      dedupe(vector(1, runtime_value, runtime_value, 2));
  return equal(runtime_values, vector(1, 3, 2)) ? 0 : 1;
}
~~~~~
 */

namespace concepts_detail {

template <typename Source>
concept DedupeSourceArguments = concepts::CljonicSource<Source> &&
                                concepts::NothrowStableEqualityComparable<std::ranges::range_value_t<const Source>> &&
                                std::is_nothrow_copy_constructible_v<Source>;

template <typename Source>
    requires DedupeSourceArguments<Source>
class Dedupe {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    class const_iterator {
      public:
        using value_type = Dedupe::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        constexpr const_iterator(const Source& source, std::size_t output_skip) noexcept
            : current_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE) {
            initialize_first_output();
            skip_requested_outputs(output_skip);
            finish_at_endpoint();
        }

        constexpr const_iterator(const const_iterator&) noexcept = default;

        constexpr auto operator=(const const_iterator& other) noexcept -> const_iterator& {
            if (this != &other) {
                current_ = other.current_;
                end_ = other.end_;
                remaining_ = other.remaining_;
                previous_.reset();
                if (other.previous_) {
                    previous_.emplace(*other.previous_);
                }
            }
            return *this;
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> decltype(auto) {
            return *current_;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            advance_output();
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            auto previous = *this;
            ++(*this);
            return previous;
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       [[maybe_unused]] std::default_sentinel_t sentinel) noexcept
            -> bool {
            return iterator.remaining_ == 0U;
        }

      private:
        constexpr void advance_output() noexcept {
            if (remaining_ == 0U || current_ == end_) {
                remaining_ = 0U;
                return;
            }
            consume_one();
            skip_duplicate_run();
            finish_at_endpoint();
            retain_new_previous();
        }

        constexpr void initialize_first_output() noexcept {
            if (remaining_ == 0U || current_ == end_) {
                remaining_ = 0U;
            } else {
                previous_.emplace(*current_);
            }
        }

        constexpr void skip_requested_outputs(std::size_t output_skip) noexcept {
            while (output_skip != 0U && remaining_ != 0U) {
                advance_output(); // LCOV_EXCL_LINE
                --output_skip;    // LCOV_EXCL_LINE
            }
        }

        constexpr void consume_one() noexcept {
            --remaining_;
            ++current_;
        }

        constexpr void skip_duplicate_run() noexcept {
            while (is_current_duplicate()) {
                --remaining_;
                ++current_;
            }
        }

        [[nodiscard]] constexpr bool is_current_duplicate() const noexcept {
            return remaining_ != 0U && current_ != end_ && previous_ && *current_ == *previous_;
        }

        constexpr void finish_at_endpoint() noexcept {
            if (current_ == end_) {
                remaining_ = 0U;
            }
        }

        constexpr void retain_new_previous() noexcept {
            if (previous_ && current_ != end_) {
                previous_.reset();
                previous_.emplace(*current_);
            }
        }

        std::ranges::iterator_t<const Source> current_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
        std::optional<value_type> previous_{};
    };

    constexpr Dedupe() noexcept
        requires std::is_nothrow_default_constructible_v<Source>
        : source_{} {
    }

    constexpr explicit Dedupe(const Source& source) noexcept : source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{source_, output_skip_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return {};
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        std::size_t result = 0U;
        for ([[maybe_unused]] const auto& element : *this) {
            ++result;
        }
        return result;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] friend constexpr auto operator==(const Dedupe& lhs, const Dedupe& rhs) noexcept -> bool
        requires concepts::StableEqualityComparable<Source>
    {
        return lhs.source_ == rhs.source_;
    }

  private:
    constexpr Dedupe(const Source& source, std::size_t output_skip) noexcept
        : source_(source), output_skip_(output_skip) {
    }

    Source source_;
    std::size_t output_skip_{0U};

    friend struct DedupeNextAccess;
};

struct DedupeNextAccess {
    template <typename Source>
    [[nodiscard]] static constexpr auto tail(const Dedupe<Source>& producer) noexcept -> Dedupe<Source> {
        const auto next_skip = producer.output_skip_ == CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                                   ? producer.output_skip_
                                   : producer.output_skip_ + 1U;
        return Dedupe<Source>{producer.source_, next_skip};
    }
};

template <typename Source>
struct producer_traits<Dedupe<Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = true;
    static constexpr producer_kind kind = producer_kind::dedupe;
};

template <typename Source>
struct contains_floating_point<Dedupe<Source>> : contains_floating_point<Source> {};

template <typename Source>
struct contains_callable<Dedupe<Source>> : contains_callable<Source> {};

template <typename Source>
struct contains_standard_range<Dedupe<Source>> : contains_standard_range<Source> {};

template <typename Source>
struct walker_coverage<Dedupe<Source>> {
    static constexpr bool declared = true;
};

} // namespace concepts_detail

template <typename Source>
using Dedupe = concepts_detail::Dedupe<Source>;

} // namespace cljonic

namespace cljonic::core {

template <typename Source>
    requires concepts_detail::DedupeSourceArguments<std::remove_cvref_t<Source>>
[[nodiscard]] constexpr auto dedupe(const Source& source) noexcept -> Dedupe<std::remove_cvref_t<Source>> {
    return Dedupe<std::remove_cvref_t<Source>>{source};
}

template <typename... Args>
constexpr auto dedupe([[maybe_unused]] const Args&... args) noexcept -> concepts_detail::RejectedProducerFactory {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::dedupe: expected exactly one cljonic collection or producer. External C++ ranges, "
                  "containers, arrays, MapEntry values, and elements without stable non-throwing equality are not "
                  "supported.");
    return {};
}

} // namespace cljonic::core
