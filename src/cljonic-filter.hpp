#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <tuple>
#include <type_traits>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Params, typename Source>
struct FilterParametersSafe : std::false_type {};

template <typename Params, typename Source>
    requires(std::tuple_size_v<Params> >= 1)
struct FilterParametersSafe<Params, Source>
    : std::bool_constant<
          concepts::SafeImplicitConversion<std::tuple_element_t<0, Params>, std::ranges::range_value_t<const Source>>> {
};

template <typename F, typename Source>
inline constexpr bool filter_parameters_safe_v = [] constexpr {
    if constexpr (!CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        return FilterParametersSafe<CallableParameterTypes<F>, Source>::value;
    }
}();

template <typename F, typename Source, typename = void>
struct FilterPredicateReturnsBool : std::false_type {};

template <typename F, typename Source>
struct FilterPredicateReturnsBool<
    F, Source, std::void_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>>
    : std::bool_constant<std::same_as<
          std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>, bool>> {};

template <typename F, typename Source>
concept FilterCallable =
    concepts::CljonicSource<Source> && concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>> &&
    std::copy_constructible<std::decay_t<F>> && std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> &&
    FilterPredicateReturnsBool<F, Source>::value && filter_parameters_safe_v<F, Source>;

template <typename Source>
[[nodiscard]] constexpr auto filter_source_bound() noexcept -> std::size_t {
    if constexpr (concepts::CljonicCollection<Source>) {
        return std::min<std::size_t>(Source::capacity(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    } else {
        return CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
    }
}

template <typename Source>
inline constexpr std::size_t FilterResultCapacity = filter_source_bound<Source>();

template <typename F, typename Element, typename Result>
constexpr void filter_append_if_matching(const F& predicate, const Element& element, Result& result) noexcept {
    if (predicate(element)) {
        result = result.conj(element);
    }
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor FilterFunction
 * The \b filter free function lazily selects matching elements from one cljonic source. It returns an owning \ref
 * FilterProducer "FilterProducer" whose element type is the source element type.
 *
 * FilterProducer owns copies of the predicate and source. Construction does not traverse the source or invoke the
 * predicate. Traversal, count observation, and materialization evaluate matches incrementally in source order. Map and
 * Set traversal order is semantically unordered.
 *
 * The predicate should be a pure function (i.e., with no side effects) returning a bool. It must be
 * copy-constructible, callable without throwing on each const source element, and return exactly bool. When its
 * parameter type is statically inspectable, it must accept the source element through a safe implicit conversion: an
 * identical type or a value-preserving arithmetic conversion. Narrowing conversions and conversions into or out of the
 * Boolean, character, enumeration, pointer, or user-defined domains are rejected. Generic callables are admitted when
 * their invocation is non-throwing and returns exactly bool. Standard-library ranges and containers are not supported.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
  constexpr auto values = vector(1, 2, 3, 4);
  constexpr auto evens = filter(even_value, values);
  static_assert(equal(evens, vector(2, 4)));
  constexpr auto callable_predicate = vector(true, false, true);
  static_assert(
      equal(filter(callable_predicate, vector(0, 1, 2)), vector(0, 2)));
  constexpr auto entry_is_even = [](const auto &entry) noexcept {
    return last(entry) % 2 == 0;
  };
  static_assert(
      equal(count(filter(even_value, hash_set(1, 2, 3))), std::size_t{1}));
  static_assert(equal(count(filter(entry_is_even, hash_map(1, 2, 2, 4))),
                      std::size_t{2}));
  static_assert(equal(filter(even_value, queue(1, 2, 3)), vector(2)));
  static_assert(count(filter([](char value) noexcept { return value == 'b'; },
                             string("abc"))) == 1);
  static_assert(equal(filter(even_value, range(1, 5, 1)), vector(2, 4)));
  static_assert(equal(count(filter(even_value, repeat(3, 2))), std::size_t{3}));
  static_assert(count(filter([](int) noexcept { return true; },
                             cycle(vector(1, 2)))) > 0);
  static_assert(
      count(filter(even_value,
                   iterate([](int n) noexcept { return n + 1; }, 0))) > 0);
  static_assert(count(filter(even_value,
                             repeatedly(3, []() noexcept { return 2; }))) == 3);

  const auto base = 1;
  const auto runtime_values = vector(base, base + 1, base + 2, base + 3);
  const auto runtime_evens = filter(even_value, runtime_values);
  return count(runtime_evens) == 2 && equal(runtime_evens, vector(2, 4)) ? 0
                                                                         : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires concepts_detail::FilterCallable<F, Source>
class FilterProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename F, typename Source>
struct producer_traits<cljonic::core::FilterProducer<F, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::filter;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename F, typename Source>
    requires concepts_detail::FilterCallable<F, Source>
class FilterProducer {
  public:
    using value_type = std::ranges::range_value_t<const Source>;
    using Predicate = std::decay_t<F>;

    class const_iterator {
      public:
        using value_type = FilterProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        constexpr const_iterator(const Predicate& predicate, const Source& source) noexcept
            : predicate_(&predicate), iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                               CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)) {
            advance_to_match();
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return *iterator_;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U || iterator_ == end_) {
                remaining_ = 0U;
                return *this;
            }
            ++iterator_;
            --remaining_;
            advance_to_match();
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
        constexpr void advance_to_match() noexcept {
            while (remaining_ != 0U && iterator_ != end_) {
                if (std::invoke(*predicate_, *iterator_)) {
                    return;
                }
                ++iterator_;
                --remaining_;
            }
        }

        const Predicate* predicate_{nullptr};
        std::ranges::iterator_t<const Source> iterator_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
    };

    constexpr explicit FilterProducer(const F& predicate, const Source& source) noexcept
        : predicate_(predicate), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{predicate_, source_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        auto predicate = predicate_;
        auto source = source_;
        std::size_t remaining = std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                                      CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
        std::size_t matches = 0U;
        auto iterator = std::ranges::begin(source);
        const auto end = std::ranges::end(source);
        while (remaining != 0U && iterator != end) {
            if (std::invoke(predicate, *iterator)) {
                ++matches;
            }
            ++iterator;
            --remaining;
        }
        return matches;
    }

  private:
    Predicate predicate_;
    std::remove_cvref_t<Source> source_;
};

template <typename F, typename Source>
    requires concepts_detail::FilterCallable<F, Source>
[[nodiscard]] constexpr auto filter(const F& predicate, const Source& source) noexcept
    -> core::FilterProducer<std::decay_t<F>, std::remove_cvref_t<Source>> {
    return core::FilterProducer<std::decay_t<F>, std::remove_cvref_t<Source>>{predicate, source};
}

template <typename F, typename... Sources>
    requires(sizeof...(Sources) != 1)
constexpr auto filter([[maybe_unused]] const F& predicate, [[maybe_unused]] const Sources&... sources) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<F, Sources...>,
                  "cljonic::filter: expected a copy-constructible predicate and exactly one cljonic "
                  "source.");
}

template <typename F, typename Source>
    requires(!concepts_detail::FilterCallable<F, Source>)
constexpr auto filter([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::filter: expected a copy-constructible predicate and one cljonic source. "
                  "The source must be a cljonic collection or producer. The predicate must be non-throwing on a const "
                  "source element "
                  "and return exactly bool. An inspectable parameter must accept the source element through a safe "
                  "implicit conversion; standard-library ranges and containers are not supported.");
}

/** \anchor FiltervFunction
 * The \b filterv free function eagerly returns a bounded owning \ref Vector "Vector" containing the source elements
 * for which the predicate returns logical true. It shares predicate and source admission with \ref FilterFunction
 * "filter", but it is not lazy and does not return a FilterProducer.
 *
 * The result element type is the source element type. Its capacity is the source's declared collection capacity, or
 * the configured observation cap for a producer, saturated at CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE.
 * Traversal follows the source order; Map and Set traversal order is semantically unordered.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
  constexpr auto values = vector(1, 2, 3, 4);
  constexpr auto filtered = filterv(even_value, values);
  static_assert(equal(filtered, vector(2, 4)));

  const auto base = 1;
  const auto runtime_values = vector(base, base + 1, base + 2, base + 3);
  const auto result = filterv(even_value, runtime_values);
  return equal(result, vector(base + 1, base + 3)) &&
                 equal(runtime_values,
                       vector(base, base + 1, base + 2, base + 3))
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires concepts_detail::FilterCallable<F, Source>
[[nodiscard]] constexpr auto filterv(const F& predicate, const Source& source) noexcept
    -> Vector<std::ranges::range_value_t<const Source>, concepts_detail::FilterResultCapacity<Source>> {
    constexpr auto capacity = concepts_detail::FilterResultCapacity<Source>;
    using Element = std::ranges::range_value_t<const Source>;
    const auto observed_count = std::min<std::size_t>(static_cast<std::size_t>(source.count()), capacity);
    Vector<Element, capacity> result{};
    auto iterator = std::ranges::begin(source);
    const auto end = std::ranges::end(source);
    for (std::size_t index = 0U; index < observed_count && iterator != end; ++index) {
        concepts_detail::filter_append_if_matching(predicate, *iterator, result);
        if (index + 1U < observed_count) {
            ++iterator;
        }
    }
    return result;
}

template <typename F, typename... Sources>
    requires(sizeof...(Sources) != 1)
constexpr auto filterv([[maybe_unused]] const F& predicate, [[maybe_unused]] const Sources&... sources) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<F, Sources...>,
                  "cljonic::filterv: expected a copy-constructible predicate and exactly one cljonic "
                  "source.");
}

template <typename F, typename Source>
    requires(!concepts_detail::FilterCallable<F, Source>)
constexpr auto filterv([[maybe_unused]] const F& predicate, [[maybe_unused]] const Source& source) noexcept -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::filterv: expected a copy-constructible predicate and one cljonic source. "
                  "The source must be a cljonic collection or producer. The predicate must be non-throwing on a const "
                  "source element "
                  "and return exactly bool. An inspectable parameter must accept the source element through a safe "
                  "implicit conversion; standard-library ranges and containers are not supported.");
}

} // namespace cljonic::core
