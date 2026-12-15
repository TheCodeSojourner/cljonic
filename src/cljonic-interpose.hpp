#pragma once

#include <cljonic-concepts.hpp>

#include <ranges>
#include <type_traits>

namespace cljonic {

namespace concepts_detail {

template <typename Separator, typename SourceElement>
using InterposeValueType = std::conditional_t<
    std::same_as<std::remove_cvref_t<Separator>, std::remove_cvref_t<SourceElement>>,
    std::remove_cvref_t<SourceElement>,
    std::conditional_t<
        concepts::SafeImplicitConversion<std::remove_cvref_t<SourceElement>, std::remove_cvref_t<Separator>>,
        std::remove_cvref_t<SourceElement>,
        std::conditional_t<
            concepts::SafeImplicitConversion<std::remove_cvref_t<Separator>, std::remove_cvref_t<SourceElement>>,
            std::remove_cvref_t<Separator>, void>>>;

template <typename Separator, typename Source>
concept InterposeSourceArguments =
    concepts::CljonicSource<std::remove_cvref_t<Source>> &&
    !std::same_as<InterposeValueType<Separator, std::ranges::range_value_t<const std::remove_cvref_t<Source>>>, void>;

} // namespace concepts_detail

namespace core {

/** \anchor Interpose
 * \c interpose(separator, source) returns a finite owning producer that inserts one copy of the separator between
 * adjacent observed source elements. It emits no separator before the first or after the last element.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto from_vector = interpose(',', vector('a', 'b', 'c'));
  static_assert(count(from_vector) == 5);
  static_assert(equal(from_vector, vector('a', ',', 'b', ',', 'c')));

  constexpr auto from_string = interpose('-', string("abc"));
  static_assert(count(from_string) == 5);
  static_assert(equal(from_string, vector('a', '-', 'b', '-', 'c')));

  constexpr auto from_queue = interpose(0, queue(1, 2, 3));
  static_assert(equal(from_queue, vector(1, 0, 2, 0, 3)));

  constexpr auto from_range = interpose(10, range(1, 4));
  static_assert(equal(from_range, vector(1, 10, 2, 10, 3)));

  constexpr auto from_repeat = interpose(0, repeat(3, 7));
  static_assert(equal(from_repeat, vector(7, 0, 7, 0, 7)));

  constexpr auto separator_entry = map_entry(0, 0);
  constexpr auto from_map = interpose(separator_entry, hash_map(1, 10, 2, 20));
  static_assert(count(from_map) == 3);
  static_assert(equal(from_map, vector(map_entry(1, 10), separator_entry,
                                       map_entry(2, 20))) ||
                equal(from_map, vector(map_entry(2, 20), separator_entry,
                                       map_entry(1, 10))));

  constexpr auto singleton = interpose(0, vector(7));
  static_assert(equal(singleton, vector(7)));

  constexpr auto empty = interpose(0, range(1, 1));
  static_assert(count(empty) == 0);

  const auto runtime_separator = 9;
  const auto runtime_source = vector(1, 2, 3);
  const auto runtime_result = interpose(runtime_separator, runtime_source);
  return equal(runtime_result, vector(1, 9, 2, 9, 3)) ? 0 : 1;
}
~~~~~
 */

template <typename Separator, typename Source>
    requires concepts_detail::InterposeSourceArguments<Separator, Source>
class Interpose;

} // namespace core

namespace concepts_detail {

template <typename Separator, typename Source>
struct producer_traits<cljonic::core::Interpose<Separator, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::interpose;
};

} // namespace concepts_detail

namespace core {

template <typename Separator, typename Source>
    requires concepts_detail::InterposeSourceArguments<Separator, Source>
class Interpose {
  public:
    using value_type =
        concepts_detail::InterposeValueType<Separator, std::ranges::range_value_t<const std::remove_cvref_t<Source>>>;

    class const_iterator {
      public:
        using value_type = Interpose::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const Source& source, const Separator& separator) noexcept
            : current_(std::ranges::begin(source)), end_(std::ranges::end(source)), separator_(separator) {
            const std::size_t source_count =
                std::min(static_cast<std::size_t>(source.count()),
                         static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE));
            if (source_count == 0U) {
                remaining_ = 0U;
            } else if (source_count >= (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE + 1U) / 2U) {
                remaining_ = CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
            } else {
                remaining_ = (source_count * 2U) - 1U;
            }
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            if (separator_turn_) {
                return static_cast<value_type>(separator_);
            }
            return static_cast<value_type>(*current_);
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U) {
                return *this;
            }
            --remaining_;
            advance_output_position();
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            const_iterator previous = *this;
            ++(*this);
            return previous;
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       [[maybe_unused]] std::default_sentinel_t sentinel) noexcept
            -> bool {
            return iterator.remaining_ == 0U;
        }

      private:
        constexpr void advance_output_position() noexcept {
            if (separator_turn_) {
                separator_turn_ = false;
                if (current_ != end_) {
                    ++current_;
                }
            } else {
                separator_turn_ = true;
            }
        }

        std::ranges::iterator_t<const std::remove_cvref_t<Source>> current_{};
        std::ranges::sentinel_t<const std::remove_cvref_t<Source>> end_{};
        std::remove_cvref_t<Separator> separator_{};
        std::size_t remaining_{0U};
        bool separator_turn_{false};
    };

    constexpr explicit Interpose(const Separator& separator, const Source& source) noexcept
        : separator_(separator), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{source_, separator_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        const std::size_t source_count =
            std::min(static_cast<std::size_t>(source_.count()),
                     static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE));
        if (source_count == 0U) {
            return 0U;
        }
        if (source_count >= (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE + 1U) / 2U) {
            return CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
        }
        return (source_count * 2U) - 1U;
    }

  private:
    std::remove_cvref_t<Separator> separator_;
    std::remove_cvref_t<Source> source_;
};

template <typename Separator, typename Source>
    requires concepts_detail::InterposeSourceArguments<Separator, Source>
[[nodiscard]] constexpr auto interpose(const Separator& separator, const Source& source) noexcept
    -> core::Interpose<std::remove_cvref_t<Separator>, std::remove_cvref_t<Source>> {
    return core::Interpose<std::remove_cvref_t<Separator>, std::remove_cvref_t<Source>>{separator, source};
}

template <typename Separator, typename Source>
    requires(!concepts_detail::InterposeSourceArguments<Separator, Source>)
constexpr auto interpose([[maybe_unused]] const Separator& separator, [[maybe_unused]] const Source& source) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<Separator, Source>,
                  "cljonic::interpose: separator and source require admitted cljonic sources and one lossless common "
                  "element type.");
}

template <typename... Arguments>
    requires(sizeof...(Arguments) != 2U)
constexpr auto interpose([[maybe_unused]] Arguments&&... arguments) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Arguments...>,
                  "cljonic::interpose: exactly two arguments are required: separator, source.");
}

} // namespace core

} // namespace cljonic
