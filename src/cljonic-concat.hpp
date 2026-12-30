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
struct ConcatCommonType;

template <>
struct ConcatCommonType<> {
    using type = void;
};

template <typename Type>
struct ConcatCommonType<Type> {
    using type = std::remove_cvref_t<Type>;
};

template <typename First, typename Second, typename... Rest>
struct ConcatCommonType<First, Second, Rest...> {
    using FirstElement = std::remove_cvref_t<First>;
    using SecondElement = std::remove_cvref_t<Second>;
    using Pair = std::conditional_t<
        std::same_as<FirstElement, SecondElement>, FirstElement,
        std::conditional_t<
            concepts::SafeImplicitConversion<SecondElement, FirstElement>, SecondElement,
            std::conditional_t<concepts::SafeImplicitConversion<FirstElement, SecondElement>, FirstElement, void>>>;
    using type = ConcatCommonType<Pair, Rest...>::type;
};

template <typename Tuple>
struct ConcatTupleElementType;

template <typename... Types>
struct ConcatTupleElementType<std::tuple<Types...>> {
    using type = ConcatCommonType<Types...>::type;
};

template <typename... Sources>
using ConcatElementTuple = std::tuple<std::ranges::range_value_t<const std::remove_cvref_t<Sources>>...>;

template <typename... Sources>
using ConcatValueType = ConcatTupleElementType<ConcatElementTuple<Sources...>>::type;

template <typename... Sources>
concept ConcatSourceArguments =
    sizeof...(Sources) == 0U ||
    ((sizeof...(Sources) > 0U) && (concepts::CljonicSource<std::remove_cvref_t<Sources>> && ...));

template <typename... Sources>
concept ConcatElementType =
    sizeof...(Sources) == 0U || (concepts::NothrowCollectionElement<ConcatValueType<Sources...>> &&
                                 !std::same_as<ConcatValueType<Sources...>, void>);

} // namespace concepts_detail

namespace core {

/** \anchor ConcatFunction
 * The \b concat free function returns an owning finite lazy producer that yields supplied source elements
 * sequentially. `concat()` yields no elements. Unary `concat(source)` preserves source traversal order. Binary and
 * variadic calls exhaust each source in argument order before continuing with the next source.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto result = concat(vector(1, 2), range(10, 13));
  static_assert(count(result) == 5U);
  static_assert(equal(result, vector(1, 2, 10, 11, 12)));

  constexpr auto empty = concat();
  static_assert(is_empty(empty));

  const auto runtime_source = vector(7, 8);
  const auto runtime_result = concat(runtime_source, vector(9));
  return equal(count(runtime_result), 3U) &&
                 equal(runtime_result, vector(7, 8, 9))
             ? 0
             : 1;
}
~~~~~
 */
template <typename... Sources>
    requires concepts_detail::ConcatSourceArguments<Sources...> && concepts_detail::ConcatElementType<Sources...>
class Concat;

template <typename... Sources>
    requires concepts_detail::ConcatSourceArguments<Sources...> && concepts_detail::ConcatElementType<Sources...>
class Concat {
  public:
    using value_type = std::conditional_t<sizeof...(Sources) == 0U, void, concepts_detail::ConcatValueType<Sources...>>;
    static constexpr std::size_t source_count = sizeof...(Sources);

    class const_iterator {
      public:
        using value_type = Concat::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const Sources&... sources) noexcept
            : iterators_{std::ranges::begin(sources)...}, ends_{std::ranges::end(sources)...},
              remaining_{sum_count(sources...)} {
            if constexpr (sizeof...(Sources) != 0U) {
                advance_to_available_source();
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
            advance_to_available_source();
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
        constexpr void advance_to_available_source() noexcept {
            if constexpr (sizeof...(Sources) != 0U) {
                [&]<std::size_t... Index>(std::index_sequence<Index...>) {
                    ((phase_ == Index && std::get<Index>(iterators_) == std::get<Index>(ends_) ? (++phase_, true)
                                                                                               : false),
                     ...);
                }(std::index_sequence_for<Sources...>{});
            }
        }

        std::tuple<std::ranges::iterator_t<const std::remove_cvref_t<Sources>>...> iterators_{};
        std::tuple<std::ranges::sentinel_t<const std::remove_cvref_t<Sources>>...> ends_{};
        std::size_t remaining_{0U};
        std::size_t phase_{0U};
    };

    constexpr explicit Concat(const Sources&... sources) noexcept : sources_(sources...) {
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
        return std::apply(
            [](const auto&... source) {
                std::size_t total = 0U;
                ((total = total >= CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                              ? CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                              : std::min(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE,
                                         total + std::min(static_cast<std::size_t>(source.count()),
                                                          static_cast<std::size_t>(
                                                              CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)))),
                 ...);
                return total;
            },
            sources_);
    }

  private:
    template <typename... Args>
    static constexpr std::size_t sum_count(const Args&... source) noexcept {
        std::size_t total = 0U;
        ((total = total >= CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                      ? CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                      : std::min(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE,
                                 total + std::min(static_cast<std::size_t>(source.count()),
                                                  static_cast<std::size_t>(
                                                      CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)))),
         ...);
        return total;
    }

    std::tuple<std::remove_cvref_t<Sources>...> sources_;
};

[[nodiscard]] constexpr auto concat() noexcept -> core::Concat<> {
    return core::Concat<>{};
}

template <typename... Sources>
    requires(sizeof...(Sources) > 0U) && concepts_detail::ConcatSourceArguments<Sources...> &&
            concepts_detail::ConcatElementType<Sources...>
[[nodiscard]] constexpr auto concat(const Sources&... sources) noexcept
    -> core::Concat<std::remove_cvref_t<Sources>...> {
    return core::Concat<std::remove_cvref_t<Sources>...>{sources...};
}

template <typename... Sources>
    requires(sizeof...(Sources) > 0U &&
             (!concepts_detail::ConcatSourceArguments<Sources...> || !concepts_detail::ConcatElementType<Sources...>))
constexpr auto concat([[maybe_unused]] const Sources&... sources) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Sources...>,
                  "cljonic::concat: expected admitted cljonic sources with one nothrow storable lossless common "
                  "element type.");
}

} // namespace core

namespace concepts_detail {

template <typename... Sources>
struct producer_traits<cljonic::core::Concat<Sources...>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::concat;
};

} // namespace concepts_detail

} // namespace cljonic
