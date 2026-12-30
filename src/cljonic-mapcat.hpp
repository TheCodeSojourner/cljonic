#pragma once

#include <cljonic-concepts.hpp>

#include <algorithm>
#include <optional>
#include <tuple>
#include <utility>

namespace cljonic::concepts_detail {

template <typename Params, typename IndexSequence, typename... Sources>
struct MapcatParametersSafe;

template <typename Params, std::size_t... Index, typename... Sources>
struct MapcatParametersSafe<Params, std::index_sequence<Index...>, Sources...>
    : std::bool_constant<(concepts::SafeImplicitConversion<std::tuple_element_t<Index, Params>,
                                                           std::ranges::range_reference_t<const Sources>> &&
                          ...)> {};

template <typename F, typename... Sources>
concept MapcatCallable =
    sizeof...(Sources) >= 1U && (concepts::CljonicSource<std::remove_cvref_t<Sources>> && ...) &&
    std::copy_constructible<std::decay_t<F>> && std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    requires(const std::decay_t<F>& callback,
             std::ranges::range_reference_t<const std::remove_cvref_t<Sources>>... args) {
        { std::invoke(callback, args...) } noexcept;
    } &&
    [] constexpr {
        using Parameters = CallableParameters<std::decay_t<F>>::type;
        if constexpr (!CallableParameters<std::decay_t<F>>::known) {
            return true;
        } else if constexpr (std::tuple_size_v<Parameters> < sizeof...(Sources)) {
            return false;
        } else {
            return MapcatParametersSafe<Parameters, std::index_sequence_for<Sources...>,
                                        std::remove_cvref_t<Sources>...>::value;
        }
    }();

template <typename F, typename... Sources>
using MapcatResultType =
    std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const std::remove_cvref_t<Sources>>...>;

template <typename F, typename... Sources>
using MapcatElementType = std::ranges::range_value_t<const std::remove_cvref_t<MapcatResultType<F, Sources...>>>;

template <typename F, typename... Sources>
concept MapcatCallableComplete =
    MapcatCallable<F, Sources...> && concepts::CljonicSource<std::remove_cvref_t<MapcatResultType<F, Sources...>>> &&
    concepts::NothrowCollectionElement<std::remove_cvref_t<MapcatElementType<F, Sources...>>>;

template <typename F, typename... Sources>
[[nodiscard]] constexpr auto mapcat_exact_count(const F& callback, const Sources&... sources) noexcept -> std::size_t {
    using Result = MapcatResultType<F, Sources...>;
    std::size_t remaining = std::min({
        static_cast<std::size_t>(sources.count())...,
        static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
    });
    std::size_t total = 0U;
    auto iterators =
        std::tuple<std::ranges::iterator_t<const std::remove_cvref_t<Sources>>...>{std::ranges::begin(sources)...};
    while (remaining != 0U) {
        Result result =
            std::apply([&callback](const auto&... iterator) { return std::invoke(callback, *iterator...); }, iterators);
        total = std::min(static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
                         total + std::min(static_cast<std::size_t>(result.count()),
                                          static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)));
        std::apply([](auto&... iterator) { (++iterator, ...); }, iterators);
        --remaining;
    }
    return total;
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor MapcatFunction
 * The \b mapcat free function maps corresponding elements of one or more admitted cljonic sources and lazily
 * concatenates each callback-returned collection or producer. Sources are owned and traversal stops at the first
 * exhausted source.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto repeated = [](const auto value) noexcept { return repeat(2, value); };
  constexpr auto result = mapcat(repeated, vector(1, 2, 3));
  static_assert(equal(count(result), 6U));
  static_assert(equal(result, vector(1, 1, 2, 2, 3, 3)));

  constexpr auto runtime_source = vector(7, 8);
  const auto runtime_result =
      mapcat([](const auto value) noexcept { return vector(value, add(value, 1)); },
             runtime_source);
  return equal(count(runtime_result), 4U) &&
                 equal(runtime_result, vector(7, 8, 8, 9))
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename... Sources>
    requires concepts_detail::MapcatCallableComplete<F, Sources...>
class MapcatProducer;

template <typename F, typename... Sources>
    requires concepts_detail::MapcatCallableComplete<F, Sources...>
class MapcatProducer {
  public:
    using value_type = concepts_detail::MapcatElementType<F, Sources...>;

    class const_iterator {
      public:
        using value_type = MapcatProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const F& callback, const Sources&... sources) noexcept
            : outer_iterators_{std::ranges::begin(sources)...}, callback_(&callback),
              remaining_(std::min({
                  static_cast<std::size_t>(sources.count())...,
                  static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE),
              })) {
            load_next();
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return static_cast<value_type>(*inner_iterator_);
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U) {
                return *this;
            }
            ++inner_iterator_;
            if (inner_iterator_ != inner_end_) {
                return *this;
            }
            advance_outer();
            if (remaining_ != 0U) {
                load_next();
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
            return iterator.remaining_ == 0U && !iterator.inner_result_;
        }

      private:
        using Result = concepts_detail::MapcatResultType<F, Sources...>;
        using InnerIterator = std::ranges::iterator_t<const std::remove_cvref_t<Result>>;
        using InnerSentinel = std::ranges::sentinel_t<const std::remove_cvref_t<Result>>;

        constexpr void load_next() noexcept {
            if (remaining_ == 0U) {
                inner_result_.reset();
                return;
            }
            Result result = std::apply(
                [this](const auto&... iterator) { return std::invoke(*callback_, *iterator...); }, outer_iterators_);
            inner_result_.emplace(std::move(result));
            inner_iterator_ = std::ranges::begin(*inner_result_);
            inner_end_ = std::ranges::end(*inner_result_);
            if (inner_iterator_ == inner_end_) {
                advance_outer();
                if (remaining_ != 0U) {
                    load_next();
                }
            }
        }

        constexpr void advance_outer() noexcept {
            if (remaining_ == 0U) {
                inner_result_.reset();
                return;
            }
            std::apply([](auto&... iterator) { (++iterator, ...); }, outer_iterators_);
            --remaining_;
            if (remaining_ == 0U) {
                inner_result_.reset();
            }
        }

        std::tuple<std::ranges::iterator_t<const std::remove_cvref_t<Sources>>...> outer_iterators_;
        const F* callback_{nullptr};
        std::size_t remaining_{0U};
        std::optional<Result> inner_result_;
        InnerIterator inner_iterator_{};
        InnerSentinel inner_end_{};
    };

    constexpr explicit MapcatProducer(const F& callback, const Sources&... sources) noexcept
        : callback_(callback), sources_(sources...) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return std::apply([this](const auto&... source) { return const_iterator{callback_, source...}; }, sources_);
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        return std::apply(
            [this](const auto&... source) { return concepts_detail::mapcat_exact_count(callback_, source...); },
            sources_);
    }

  private:
    std::remove_cvref_t<F> callback_;
    std::tuple<std::remove_cvref_t<Sources>...> sources_;
};

template <typename F, typename... Sources>
    requires concepts_detail::MapcatCallableComplete<F, Sources...>
[[nodiscard]] constexpr auto mapcat(const F& callback, const Sources&... sources) noexcept
    -> core::MapcatProducer<std::remove_cvref_t<F>, std::remove_cvref_t<Sources>...> {
    return core::MapcatProducer<std::remove_cvref_t<F>, std::remove_cvref_t<Sources>...>{callback, sources...};
}

template <typename... Args>
constexpr auto mapcat([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(
        concepts_detail::dependent_false<Args...>,
        "cljonic::mapcat: expected one nothrow callback followed by one or more admitted cljonic sources; "
        "the callback must return an admitted cljonic collection or producer with a storable result element.");
}

} // namespace cljonic::core

namespace cljonic::concepts_detail {
template <typename F, typename... Sources>
struct producer_traits<cljonic::core::MapcatProducer<F, Sources...>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::mapcat;
};
} // namespace cljonic::concepts_detail
