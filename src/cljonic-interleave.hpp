#pragma once

#include <cljonic-concepts.hpp>

#include <algorithm>
#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

namespace cljonic {

namespace concepts_detail {

template <typename... Types>
struct InterleaveCommonType;

template <>
struct InterleaveCommonType<> {
    using type = void;
};

template <typename Type>
struct InterleaveCommonType<Type> {
    using type = std::remove_cvref_t<Type>;
};

template <typename First, typename Second, typename... Rest>
struct InterleaveCommonType<First, Second, Rest...> {
    using FirstElement = std::remove_cvref_t<First>;
    using SecondElement = std::remove_cvref_t<Second>;
    using Pair = std::conditional_t<
        std::same_as<FirstElement, SecondElement>, FirstElement,
        std::conditional_t<
            concepts::SafeImplicitConversion<SecondElement, FirstElement>, SecondElement,
            std::conditional_t<concepts::SafeImplicitConversion<FirstElement, SecondElement>, FirstElement, void>>>;
    using type = InterleaveCommonType<Pair, Rest...>::type;
};

template <typename Tuple>
struct InterleaveTupleElementType;

template <typename... Types>
struct InterleaveTupleElementType<std::tuple<Types...>> {
    using type = InterleaveCommonType<Types...>::type;
};

template <typename... Sources>
using InterleaveElementTuple = std::tuple<std::ranges::range_value_t<const std::remove_cvref_t<Sources>>...>;

template <typename... Sources>
using InterleaveValueType = InterleaveTupleElementType<InterleaveElementTuple<Sources...>>::type;

template <typename... Sources>
concept InterleaveSourceArguments =
    (sizeof...(Sources) == 0U ||
     ((sizeof...(Sources) > 0U) && (concepts::CljonicSource<std::remove_cvref_t<Sources>> && ...)));

template <typename... Sources>
concept InterleaveElementType = sizeof...(Sources) == 0U || !std::same_as<InterleaveValueType<Sources...>, void>;

} // namespace concepts_detail

namespace core {

/** \anchor Interleave
 * \c interleave() returns an empty producer. Unary \c interleave(source) preserves source observation order. Binary
 * and variadic calls round-robin elements and stop at the shortest source. Mixed arithmetic element types require a
 * lossless common type. Map and Set traversal order is unordered.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto result = interleave(vector(1, 2, 3), vector(10, 20));
  static_assert(count(result) == 4);
  static_assert(equal(result, vector(1, 10, 2, 20)));

  constexpr auto from_string = interleave(string("abc"), string("defghi"));
  static_assert(count(from_string) == 6);
  constexpr auto string_result = vector('a', 'd', 'b', 'e', 'c', 'f');
  static_assert(equal(from_string, string_result));

  constexpr auto from_collections = interleave(queue(1, 2, 3), vector(10, 20));
  static_assert(equal(from_collections, vector(1, 10, 2, 20)));

  constexpr auto from_producers = interleave(range(1, 4), repeat(2, 7));
  static_assert(equal(from_producers, vector(1, 7, 2, 7)));

  const auto runtime_offset = 100;
  const auto runtime_first = vector(runtime_offset, runtime_offset + 1);
  const auto runtime_second = range(runtime_offset + 10, runtime_offset + 13);
  const auto runtime_result = interleave(runtime_first, runtime_second);

  const auto mixed_result = interleave(queue(5, 6), repeat(1, 30));

  return count(runtime_result) == 4 &&
                 equal(runtime_result, vector(100, 110, 101, 111)) &&
                 equal(mixed_result, vector(5, 30))
             ? 0
             : 1;
}
~~~~~
 */

template <typename... Sources>
    requires concepts_detail::InterleaveSourceArguments<Sources...> &&
             concepts_detail::InterleaveElementType<Sources...>
class Interleave;

} // namespace core

namespace concepts_detail {

template <typename... Sources>
struct producer_traits<cljonic::core::Interleave<Sources...>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::interleave;
};

} // namespace concepts_detail

namespace core {

template <typename... Sources>
    requires concepts_detail::InterleaveSourceArguments<Sources...> &&
             concepts_detail::InterleaveElementType<Sources...>
class Interleave {
  public:
    using value_type =
        std::conditional_t<sizeof...(Sources) == 0U, void, concepts_detail::InterleaveValueType<Sources...>>;
    static constexpr std::size_t source_count = sizeof...(Sources);

    class const_iterator {
      public:
        using value_type = Interleave::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const Sources&... sources) noexcept
            : iterators_{std::ranges::begin(sources)...}, ends_{std::ranges::end(sources)...} {
            if constexpr (sizeof...(Sources) != 0U) {
                const std::size_t shortest = std::min({
                    static_cast<std::size_t>(sources.count())...,
                    static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
                });
                remaining_ = shortest * sizeof...(Sources);
            }
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type
            requires(sizeof...(Sources) != 0U)
        {
            value_type result{};
            [&]<std::size_t... Index>(std::index_sequence<Index...>) {
                (((Index == phase_) ? (result = static_cast<value_type>(*std::get<Index>(iterators_)), true) : false),
                 ...);
            }(std::index_sequence_for<Sources...>{});
            return result;
        }

        constexpr auto operator++() noexcept -> const_iterator&
            requires(sizeof...(Sources) != 0U)
        {
            if (remaining_ == 0U) {
                return *this;
            }
            [&]<std::size_t... Index>(std::index_sequence<Index...>) {
                (((Index == phase_) ? (++std::get<Index>(iterators_), true) : false), ...);
            }(std::index_sequence_for<Sources...>{});
            --remaining_;
            ++phase_;
            if (phase_ == sizeof...(Sources)) {
                phase_ = 0U;
            }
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

        std::tuple<std::ranges::iterator_t<const std::remove_cvref_t<Sources>>...> iterators_;
        std::tuple<std::ranges::sentinel_t<const std::remove_cvref_t<Sources>>...> ends_;
        std::size_t remaining_{0U};
        std::size_t phase_{0U};
    };

    constexpr explicit Interleave(const Sources&... sources) noexcept : sources_(sources...) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return std::apply([](const auto&... source) { return const_iterator{source...}; }, sources_);
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr bool is_finite() const noexcept {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        if constexpr (sizeof...(Sources) == 0U) {
            return 0U;
        } else {
            const std::size_t shortest = std::apply(
                [](const auto&... source) {
                    return std::min({
                        static_cast<std::size_t>(source.count())...,
                        static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
                    });
                },
                sources_);
            if (shortest > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE / sizeof...(Sources)) {
                return CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
            }
            return shortest * sizeof...(Sources);
        }
    }

  private:
    std::tuple<std::remove_cvref_t<Sources>...> sources_;
};

[[nodiscard]] constexpr auto interleave() noexcept -> core::Interleave<> {
    return core::Interleave<>{};
}

template <typename... Sources>
    requires(sizeof...(Sources) > 0U) && concepts_detail::InterleaveSourceArguments<Sources...> &&
            concepts_detail::InterleaveElementType<Sources...>
[[nodiscard]] constexpr auto interleave(const Sources&... sources) noexcept
    -> core::Interleave<std::remove_cvref_t<Sources>...> {
    return core::Interleave<std::remove_cvref_t<Sources>...>{sources...};
}

template <typename... Sources>
    requires(sizeof...(Sources) > 0U && (!concepts_detail::InterleaveSourceArguments<Sources...> ||
                                         !concepts_detail::InterleaveElementType<Sources...>))
constexpr auto interleave([[maybe_unused]] const Sources&... sources) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Sources...>,
                  "cljonic::interleave: source elements require admitted cljonic sources and one lossless common "
                  "arithmetic type.");
}

} // namespace core

namespace concepts_detail {

template <>
struct producer_traits<cljonic::core::Interleave<>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::interleave;
};

} // namespace concepts_detail

} // namespace cljonic
