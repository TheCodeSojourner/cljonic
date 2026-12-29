#pragma once

#include <cstddef>
#include <ranges>
#include <tuple>

#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::concepts_detail {

template <typename F, typename Source>
inline constexpr bool map_indexed_parameters_safe_v = [] constexpr {
    using Parameters = CallableParameters<std::decay_t<F>>::type;
    if constexpr (!CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else if constexpr (std::tuple_size_v<Parameters> != 2) {
        return false;
    } else {
        using IndexParameter = std::tuple_element_t<0, Parameters>;
        using ElementParameter = std::tuple_element_t<1, Parameters>;
        using Element = std::ranges::range_reference_t<const std::remove_cvref_t<Source>>;
        return concepts::SafeImplicitConversion<IndexParameter, std::size_t> &&
               concepts::SafeImplicitConversion<ElementParameter, Element>;
    }
}();

template <typename F, typename Source>
concept MapIndexedCallable =
    concepts::CljonicSource<std::remove_cvref_t<Source>> && std::copy_constructible<std::decay_t<F>> &&
    std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    requires {
        typename std::invoke_result_t<const std::decay_t<F>&, std::size_t,
                                      std::ranges::range_reference_t<const std::remove_cvref_t<Source>>>;
    } &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::size_t,
                                std::ranges::range_reference_t<const std::remove_cvref_t<Source>>> &&
    concepts::NothrowCollectionElement<std::invoke_result_t<
        const std::decay_t<F>&, std::size_t, std::ranges::range_reference_t<const std::remove_cvref_t<Source>>>> &&
    map_indexed_parameters_safe_v<F, Source>;

template <typename F, typename Source>
using MapIndexedResultType = std::invoke_result_t<const std::decay_t<F>&, std::size_t,
                                                  std::ranges::range_reference_t<const std::remove_cvref_t<Source>>>;

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor MapIndexedFunction
 * The \b map_indexed free function applies a callback to a zero-based index and each element of exactly one cljonic
 * collection or producer. The result is an owning finite lazy \c MapIndexedProducer.
 *
 * The callback is invoked as \c callback(index, element), with the index starting at zero and restarting for each
 * independent traversal. The callback and source are copied by value. Construction, count, and repeated traversals
 * perform no heap allocation.
 *
 * ~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
    constexpr auto indexed = map_indexed(
        [](const auto index, const auto value) noexcept -> decltype(value) {
          return static_cast<decltype(value)>(index) + value;
        },
        vector(10, 20, 30));
    static_assert(equal(indexed, vector(10, 21, 32)));

    const auto start = 4;
    const auto runtime_source = vector(start, inc(start), add(start, 2));
    const auto runtime_indexed =
        map_indexed([](const auto index, int value) noexcept {
            return static_cast<decltype(value)>(index) + value;
        }, runtime_source);
    return count(runtime_indexed) == 3U &&
           equal(runtime_indexed, vector(4, 6, 8))
               ? 0
               : 1;
}
 * ~~~~~
 */
template <typename F, typename Source>
    requires concepts_detail::MapIndexedCallable<F, Source>
class MapIndexedProducer;

template <typename F, typename Source>
    requires concepts_detail::MapIndexedCallable<F, Source>
class MapIndexedProducer {
  public:
    using value_type = concepts_detail::MapIndexedResultType<F, Source>;

    class const_iterator {
      public:
        using value_type = MapIndexedProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        constexpr const_iterator(const F& callback, const Source& source) noexcept
            : iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)), callback_(&callback),
              remaining_(static_cast<std::size_t>(source.count())) {
            remaining_ = std::min(remaining_, static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE));
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return std::invoke(*callback_, index_, *iterator_);
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ != 0U) {
                ++iterator_;
                ++index_;
                --remaining_;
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
            return iterator.remaining_ == 0U || iterator.iterator_ == iterator.end_;
        }

      private:
        std::ranges::iterator_t<const std::remove_cvref_t<Source>> iterator_{};
        std::ranges::sentinel_t<const std::remove_cvref_t<Source>> end_{};
        const F* callback_{nullptr};
        std::size_t index_{0U};
        std::size_t remaining_{0U};
    };

    constexpr explicit MapIndexedProducer(const F& callback, const Source& source) noexcept
        : callback_(callback), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{callback_, source_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        return std::min(static_cast<std::size_t>(source_.count()),
                        static_cast<std::size_t>(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE));
    }

  private:
    std::remove_cvref_t<F> callback_;
    std::remove_cvref_t<Source> source_;
};

template <typename F, typename Source>
    requires concepts_detail::MapIndexedCallable<F, Source>
[[nodiscard]] constexpr auto map_indexed(const F& callback, const Source& source) noexcept
    -> MapIndexedProducer<std::decay_t<F>, std::remove_cvref_t<Source>> {
    return MapIndexedProducer<std::decay_t<F>, std::remove_cvref_t<Source>>{callback, source};
}

template <typename... Args>
constexpr auto map_indexed([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::map_indexed: expected exactly one callback followed by exactly one cljonic source; "
                  "the callback must accept (std::size_t index, const source element), be nothrow-invocable, "
                  "copy-constructible, and return a storable result.");
}

template <typename F, typename Source>
struct MapIndexedProducerTraits;

} // namespace cljonic::core

namespace cljonic::concepts_detail {
template <typename F, typename Source>
struct producer_traits<cljonic::core::MapIndexedProducer<F, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::map_indexed;
};
} // namespace cljonic::concepts_detail
