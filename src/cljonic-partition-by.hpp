#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <ranges>
#include <tuple>
#include <type_traits>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

namespace cljonic::core {

namespace partition_by_detail {

template <typename F, typename Source>
inline constexpr bool partition_by_parameters_safe_v = [] constexpr {
    if constexpr (!concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = concepts_detail::CallableParameters<std::decay_t<F>>::type;
        if constexpr (std::tuple_size_v<Params> < 1) {
            return false;
        } else {
            return concepts::SafeImplicitConversion<std::tuple_element_t<0, Params>,
                                                    std::ranges::range_value_t<const Source>>;
        }
    }
}();

template <typename F, typename Source>
concept PartitionByCallable =
    concepts::CljonicSource<Source> && std::copy_constructible<std::decay_t<F>> &&
    std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> &&
    concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>> &&
    concepts::NothrowStableEqualityComparable<
        std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>> &&
    partition_by_parameters_safe_v<F, Source>;

template <typename F, typename Source>
using PartitionByKey = std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>;

template <typename F, typename Source>
using PartitionByElement = std::ranges::range_value_t<const Source>;

} // namespace partition_by_detail

/** \anchor PartitionBy
 * The \b partition_by free function lazily divides one cljonic source into consecutive runs of elements with equal
 * callback keys.
 *
 * Use \c partition_by(callback, source). Each run starts with the first observed element and continues with
 * consecutive elements whose callback keys compare equal to the run's first key. A key change starts another run.
 *
 * The result is an owning finite \ref PartitionByProducer "PartitionByProducer" whose logical elements are bounded
 * owning \ref Vector "Vector" chunks. Construction copies the callback and source and performs no source traversal or
 * callback invocation.
 *
 * \ref Vector "Vector", \ref Queue "Queue", and \ref String "String" sources preserve their logical observation order.
 * \ref Map "Map" and \ref Set "Set" sources follow semantically unordered logical traversal. The callback must accept
 * source elements through the existing safe implicit-conversion policy and return one common stable, non-throwing
 * callback-key type. Pure, non-allocating, non-throwing callbacks are required.
 *
 * External ranges and containers, arrays, scalars, \ref MapEntry "MapEntry", unsupported callbacks or elements,
 * unsuitable callback keys, wrong arities, and unsupported calls are rejected at compile time with targeted
 * diagnostics.
 *
 * \b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto identity = [](const auto value) noexcept { return value; };

  constexpr auto values = vector(1, 1, 2, 2, 1);
  constexpr auto runs = partition_by(identity, values);

  static_assert(equal(count(runs), 3U));
  static_assert(equal(first(runs), vector(1, 1)));
  static_assert(equal(first(drop(1, runs)), vector(2, 2)));
  static_assert(equal(first(drop(2, runs)), vector(1)));

  constexpr auto queue_runs = partition_by(identity, queue(1, 1, 2));
  static_assert(equal(count(queue_runs), 2U));
  static_assert(equal(first(queue_runs), vector(1, 1)));
  static_assert(equal(first(drop(1, queue_runs)), vector(2)));

  constexpr auto text_runs = partition_by(identity, string("aaab"));
  static_assert(equal(count(text_runs), 2U));
  static_assert(equal(first(text_runs), vector('a', 'a', 'a')));
  static_assert(equal(first(drop(1, text_runs)), vector('b')));

  constexpr auto range_runs = partition_by(identity, range(1, 4));
  static_assert(equal(count(range_runs), 3U));
  static_assert(equal(first(range_runs), vector(1)));
  static_assert(equal(first(drop(1, range_runs)), vector(2)));
  static_assert(equal(first(drop(2, range_runs)), vector(3)));

  const int runtime_values_raw = 3;
  const auto runtime_values =
      vector(runtime_values_raw, runtime_values_raw, runtime_values_raw + 1);
  const auto runtime_queue_runs = partition_by(
      identity, queue(runtime_values(0), runtime_values(1), runtime_values(2)));
  const auto runtime_text_runs = partition_by(identity, string("xxxy"));

  const auto ok =
      equal(count(runtime_queue_runs), 2U) &&
      equal(first(runtime_queue_runs),
            vector(runtime_values(0), runtime_values(1))) &&
      equal(first(drop(1, runtime_queue_runs)), vector(runtime_values(2))) &&
      equal(count(runtime_text_runs), 2U) &&
      equal(first(runtime_text_runs), vector('x', 'x', 'x')) &&
      equal(first(drop(1, runtime_text_runs)), vector('y'));

  return ok ? 0 : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires partition_by_detail::PartitionByCallable<F, Source>
class PartitionByProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename F, typename Source>
struct producer_traits<cljonic::core::PartitionByProducer<F, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::partition_by;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename F, typename Source>
    requires partition_by_detail::PartitionByCallable<F, Source>
class PartitionByProducer {
  public:
    using SourceElement = std::ranges::range_value_t<const Source>;
    using Key = partition_by_detail::PartitionByKey<F, Source>;
    using value_type = Vector<SourceElement, concepts_detail::SourceResultCapacity<std::remove_cvref_t<Source>>>;

    constexpr explicit PartitionByProducer(const F& callback, const Source& source) noexcept
        : callback_(callback), source_(source) {
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        const auto observed = observed_count();
        return observed == 0U ? 0U : count_runs(callback_, source_, observed);
    }

    class const_iterator {
      public:
        using value_type = PartitionByProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const PartitionByProducer& producer) noexcept : producer_(&producer) {
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            value_type chunk{};
            const auto observed = producer_->observed_count();
            if (producer_ == nullptr || offset_ >= observed) {
                return chunk;
            }
            fill_chunk(chunk);
            return chunk;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (producer_ == nullptr) {
                return *this;
            }
            offset_ = next_offset();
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
            return iterator.is_exhausted();
        }

        [[nodiscard]] constexpr auto is_exhausted() const noexcept -> bool {
            return producer_ == nullptr || offset_ >= producer_->observed_count();
        }

      private:
        [[nodiscard]] constexpr auto next_offset() const noexcept -> std::size_t {
            const auto observed = producer_->observed_count();
            if (offset_ >= observed) {
                return observed;
            }
            auto iterator = std::ranges::begin(producer_->source_);
            const auto end = std::ranges::end(producer_->source_);
            advance_to_offset(iterator, end, offset_);
            if (iterator == end) {
                return observed;
            }
            const Key first_key = std::invoke(producer_->callback_, *iterator);
            return advance_run_end(producer_->callback_, iterator, end, first_key, offset_, observed);
        }

        constexpr void fill_chunk(value_type& chunk) const noexcept {
            auto iterator = std::ranges::begin(producer_->source_);
            const auto end = std::ranges::end(producer_->source_);
            advance_to_offset(iterator, end, offset_);
            if (iterator == end) {
                return;
            }
            const Key first_key = std::invoke(producer_->callback_, *iterator);
            fill_run(producer_->callback_, chunk, iterator, end, first_key);
        }

        template <typename Iterator, typename Sentinel>
        static constexpr std::size_t advance_run_end(const F& callback, Iterator& iterator, const Sentinel& end,
                                                     const Key& first_key, std::size_t run_end,
                                                     std::size_t observed) noexcept {
            while (iterator != end && run_end < observed) {
                if (std::invoke(callback, *iterator) != first_key) {
                    break;
                }
                ++iterator;
                ++run_end;
            }
            return run_end;
        }

        template <typename Iterator, typename Sentinel>
        static constexpr void fill_run(const F& callback, value_type& chunk, Iterator& iterator, const Sentinel& end,
                                       const Key& first_key) noexcept {
            while (iterator != end && chunk.count() < chunk.capacity()) {
                if (std::invoke(callback, *iterator) != first_key) {
                    break;
                }
                chunk = chunk.conj(*iterator);
                ++iterator;
            }
        }

        template <typename Iterator, typename Sentinel>
        static constexpr void advance_to_offset(Iterator& iterator, const Sentinel& end, std::size_t offset) noexcept {
            for (std::size_t index = 0U; index < offset && iterator != end; ++index) {
                ++iterator;
            }
        }

        const PartitionByProducer* producer_{nullptr};
        std::size_t offset_{0U};
    };

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return count() == 0U ? const_iterator{} : const_iterator{*this};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

  private:
    static constexpr auto count_runs(const F& callback, const Source& source, std::size_t observed) noexcept
        -> std::size_t {
        std::size_t chunks = 0U;
        std::size_t index = 0U;
        auto iterator = std::ranges::begin(source);
        const auto end = std::ranges::end(source);
        while (index < observed && iterator != end) {
            ++chunks;
            const Key first_key = std::invoke(callback, *iterator);
            advance_count_run(callback, iterator, end, first_key, index, observed);
        }
        return chunks;
    }

    template <typename Iterator, typename Sentinel>
    static constexpr void advance_count_run(const F& callback, Iterator& iterator, const Sentinel& end,
                                            const Key& first_key, std::size_t& index, std::size_t observed) noexcept {
        while (iterator != end && index < observed) {
            if (std::invoke(callback, *iterator) != first_key) {
                break;
            }
            ++iterator;
            ++index;
        }
    }

    [[nodiscard]] constexpr auto observed_count() const noexcept -> std::size_t {
        return std::min<std::size_t>(source_.count(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

    std::remove_cvref_t<F> callback_{};
    std::remove_cvref_t<Source> source_{};
};

template <typename F, typename Source>
    requires partition_by_detail::PartitionByCallable<F, Source>
[[nodiscard]] constexpr auto partition_by(const F& callback, const Source& source) noexcept
    -> PartitionByProducer<std::remove_cvref_t<F>, std::remove_cvref_t<Source>> {
    return PartitionByProducer<std::remove_cvref_t<F>, std::remove_cvref_t<Source>>(callback, source);
}

template <typename F, typename Source>
    requires(!partition_by_detail::PartitionByCallable<F, Source>)
constexpr auto partition_by([[maybe_unused]] const F& callback, [[maybe_unused]] const Source& source) noexcept
    -> void {
    static_assert(concepts_detail::dependent_false<F, Source>,
                  "cljonic::partition_by: expected a pure, non-allocating, non-throwing callback "
                  "followed by one cljonic source.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2)
constexpr auto partition_by([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::partition_by: expected exactly a callback and one cljonic source.");
}

} // namespace cljonic::core
