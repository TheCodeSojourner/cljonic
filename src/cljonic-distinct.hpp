#pragma once

#include <cljonic-concepts.hpp>

#include <array>
#include <optional>
#include <ranges>
#include <type_traits>

namespace cljonic {

/** \anchor Distinct
 * \c distinct(source) returns an owning producer that yields every source element once, preserving source order and
 * removing later repetitions according to stable equality. It accepts any supported cljonic source.
 *
 * Creating the producer copies the source and does not traverse or materialize it. Every traversal starts from the
 * source copy. \ref Count "count" and \ref IsEmpty "is_empty" perform fresh bounded traversals.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto values = distinct(vector(1, 2, 1, 3, 2));
  static_assert(count(values) == 3);
  static_assert(equal(values, vector(1, 2, 3)));
  static_assert(equal(into(vector<int, 3>(), values), vector(1, 2, 3)));
  static_assert(equal(rest(values), vector(2, 3)));

  const auto runtime_value = 2;
  const auto runtime_values =
      distinct(vector(1, runtime_value, 1, 3, runtime_value));
  return equal(runtime_values, vector(1, 2, 3)) ? 0 : 1;
}
~~~~~
 */

namespace concepts_detail {

template <typename Source>
concept DistinctSourceArguments =
    concepts::CljonicSource<Source> && std::is_nothrow_copy_constructible_v<Source> &&
    concepts::NothrowStableEqualityComparable<std::ranges::range_value_t<const Source>> &&
    (concepts::CljonicVector<Source> || concepts::CljonicQueue<Source> || concepts::CljonicString<Source> ||
     (concepts::CljonicProducer<Source> &&
      (producer_kind_of_v<Source> == producer_kind::range || producer_kind_of_v<Source> == producer_kind::repeat ||
       producer_kind_of_v<Source> == producer_kind::cycle || producer_kind_of_v<Source> == producer_kind::iterate ||
       producer_kind_of_v<Source> == producer_kind::repeatedly ||
       producer_kind_of_v<Source> == producer_kind::take_while ||
       producer_kind_of_v<Source> == producer_kind::drop_while || producer_kind_of_v<Source> == producer_kind::dedupe ||
       producer_kind_of_v<Source> == producer_kind::distinct || producer_kind_of_v<Source> == producer_kind::map ||
       producer_kind_of_v<Source> == producer_kind::filter || producer_kind_of_v<Source> == producer_kind::take_nth ||
       producer_kind_of_v<Source> == producer_kind::take || producer_kind_of_v<Source> == producer_kind::drop ||
       producer_kind_of_v<Source> == producer_kind::drop_last)));

template <typename Source>
    requires DistinctSourceArguments<Source>
class Distinct {
  public:
    using value_type = std::ranges::range_value_t<const Source>;

    class const_iterator {
      public:
        using value_type = Distinct::value_type;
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

        constexpr auto operator=(const const_iterator& other) noexcept -> const_iterator& = default;

        [[nodiscard]] constexpr auto operator*() const noexcept -> decltype(auto) {
            return *current_;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            advance_output();
            finish_at_endpoint();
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
        [[nodiscard]] constexpr bool is_repeated(const value_type& candidate) const noexcept {
            for (std::size_t index = 0U; index < yielded_count_; ++index) {
                if (yielded_[index] && candidate == *yielded_[index]) {
                    return true;
                }
            }
            return false;
        }

        constexpr void initialize_first_output() noexcept {
            find_next_output();
        }

        constexpr void skip_requested_outputs(std::size_t output_skip) noexcept {
            while (output_skip != 0U && remaining_ != 0U) {
                ++(*this);     // LCOV_EXCL_LINE
                --output_skip; // LCOV_EXCL_LINE
            }
        }

        constexpr void find_next_output() noexcept {
            while (remaining_ != 0U && current_ != end_) {
                const auto candidate = *current_;
                if (!is_repeated(candidate)) {
                    yielded_[yielded_count_].emplace(candidate);
                    ++yielded_count_;
                    return;
                }
                --remaining_;
                ++current_;
            }
            remaining_ = 0U;
        }

        constexpr void advance_output() noexcept {
            if (remaining_ == 0U || current_ == end_) {
                remaining_ = 0U;
                return;
            }
            --remaining_;
            ++current_;
            find_next_output();
        }

        constexpr void finish_at_endpoint() noexcept {
            if (current_ == end_) {
                remaining_ = 0U;
            }
        }

        std::ranges::iterator_t<const Source> current_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
        std::size_t yielded_count_{0U};
        std::array<std::optional<value_type>, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE> yielded_{};
    };

    constexpr Distinct() noexcept
        requires std::is_nothrow_default_constructible_v<Source>
        : source_{} {
    }

    constexpr explicit Distinct(const Source& source) noexcept : source_(source) {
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

    [[nodiscard]] friend constexpr auto operator==(const Distinct& lhs, const Distinct& rhs) noexcept -> bool
        requires concepts::StableEqualityComparable<Source>
    {
        return lhs.source_ == rhs.source_;
    }

  private:
    constexpr Distinct(const Source& source, std::size_t output_skip) noexcept
        : source_(source), output_skip_(output_skip) {
    }

    Source source_;
    std::size_t output_skip_{0U};

    friend struct DistinctNextAccess;
};

struct DistinctNextAccess {
    template <typename Source>
    [[nodiscard]] static constexpr auto tail(const Distinct<Source>& producer) noexcept -> Distinct<Source> {
        const auto next_skip = producer.output_skip_ == CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                                   ? producer.output_skip_
                                   : producer.output_skip_ + 1U;
        return Distinct<Source>{producer.source_, next_skip};
    }
};

template <typename Source>
struct producer_traits<Distinct<Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = true;
    static constexpr producer_kind kind = producer_kind::distinct;
};

template <typename Source>
struct contains_floating_point<Distinct<Source>> : contains_floating_point<Source> {};

template <typename Source>
struct contains_callable<Distinct<Source>> : contains_callable<Source> {};

template <typename Source>
struct contains_standard_range<Distinct<Source>> : contains_standard_range<Source> {};

template <typename Source>
struct walker_coverage<Distinct<Source>> {
    static constexpr bool declared = true;
};

} // namespace concepts_detail

template <typename Source>
using Distinct = concepts_detail::Distinct<Source>;

} // namespace cljonic

namespace cljonic::core {

template <typename Source>
    requires concepts_detail::DistinctSourceArguments<std::remove_cvref_t<Source>>
[[nodiscard]] constexpr auto distinct(const Source& source) noexcept -> Distinct<std::remove_cvref_t<Source>> {
    return Distinct<std::remove_cvref_t<Source>>{source};
}

template <typename... Args>
constexpr auto distinct([[maybe_unused]] const Args&... args) noexcept -> concepts_detail::RejectedProducerFactory {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::distinct: expected exactly one supported cljonic source. "
                  "Map, Set, MapEntry, external ranges, containers, arrays, and elements without stable "
                  "non-throwing equality are not supported.");
    return {};
}

} // namespace cljonic::core
