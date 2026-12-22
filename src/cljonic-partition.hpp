#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <type_traits>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>

namespace cljonic::core {

/** \anchor Partition
 * The \b partition free function lazily divides one cljonic source into bounded owning \ref Vector "Vector" chunks.
 * Use \c partition(n, source), \c partition(n, step, source), or \c partition(n, step, pad, source).
 *
 * The two-argument form uses \c step equal to \c n. Without padding, only full chunks are emitted and any final short
 * chunk is omitted. With padding, the final unfinished chunk is filled from the pad source in pad observation order. A
 * \c step smaller than \c n permits overlapping chunks; a \c step larger than \c n leaves gaps.
 *
 * \ref PartitionProducer "PartitionProducer" owns copies of the size, step, pad, and source. Construction performs no
 * source or pad traversal. Each chunk is materialized only when observed, and repeated observations use fresh bounded
 * traversals. \ref Map "Map" and \ref Set "Set" traversal order is semantically unordered; \ref Queue "Queue" is FIFO
 * and \ref String "String" yields characters.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4, 5);

   static constexpr auto no_pad = partition(2, values);
   static_assert(equal(count(no_pad), 2U));
   constexpr auto no_pad_first = first(no_pad);
   constexpr auto no_pad_second = second(no_pad);
   static_assert(equal(no_pad_first, vector(1, 2)));
   static_assert(equal(no_pad_second, vector(3, 4)));

   static constexpr auto overlapping = partition(3, 2, values);
   static_assert(equal(count(overlapping), 2U));
   constexpr auto overlapping_first = first(overlapping);
   constexpr auto overlapping_second = second(overlapping);
   static_assert(equal(overlapping_first, vector(1, 2, 3)));
   static_assert(equal(overlapping_second, vector(3, 4, 5)));

   static constexpr auto padded = partition(3, 2, vector(0, 9), values);
   static_assert(equal(count(padded), 3U));
   constexpr auto padded_first = first(padded);
   constexpr auto padded_second = second(padded);
   constexpr auto padded_third = get(padded, 2);
   static_assert(equal(padded_first, vector(1, 2, 3)));
   static_assert(equal(padded_second, vector(3, 4, 5)));
   static_assert(equal(padded_third, vector(5, 0, 9)));

   const auto runtime_source = vector(10, 20, 30, 40);

   const auto runtime_no_pad = partition(2, runtime_source);
   auto runtime_no_pad_ok = equal(count(runtime_no_pad), 2U);
   const auto runtime_no_pad_first = first(runtime_no_pad);
   const auto runtime_no_pad_second = second(runtime_no_pad);
   const auto runtime_no_pad_first_ok(
       equal(runtime_no_pad_first, vector(10, 20)));
   const auto runtime_no_pad_second_ok(
       equal(runtime_no_pad_second, vector(30, 40)));

   return runtime_no_pad_ok && runtime_no_pad_first_ok &&
                  runtime_no_pad_second_ok
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Count, typename Step, typename Pad, typename Source>
class PartitionProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Step, typename Pad, typename Source>
struct producer_traits<cljonic::core::PartitionProducer<Count, Step, Pad, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::partition;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename Count, typename Step, typename Pad, typename Source>
class PartitionProducer {
  public:
    using SourceElement = std::ranges::range_value_t<const Source>;
    using value_type = Vector<SourceElement, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE>;

    constexpr PartitionProducer(Count size, const Source& source) noexcept
        : size_(concepts_detail::normalize_producer_count(size)), step_(size_), source_(source) {
    }

    constexpr PartitionProducer(Count size, Step step, const Source& source) noexcept
        : size_(concepts_detail::normalize_producer_count(size)),
          step_(concepts_detail::normalize_producer_count(step)), source_(source) {
    }

    template <typename PadArg>
        requires(!std::is_void_v<Pad> && std::same_as<std::remove_cvref_t<PadArg>, std::remove_cvref_t<Pad>>)
    constexpr PartitionProducer(Count size, Step step, const PadArg& pad, const Source& source) noexcept
        : size_(concepts_detail::normalize_producer_count(size)),
          step_(concepts_detail::normalize_producer_count(step)), source_(source), pad_(pad) {
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto observed_count() const noexcept -> std::size_t {
        const auto observed = source_.count();
        return std::min<std::size_t>(observed, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

    [[nodiscard]] constexpr auto partition_chunk_is_emitted(const std::size_t remaining) const noexcept -> bool {
        if constexpr (std::is_void_v<Pad>) {
            return remaining >= size_;
        } else {
            return remaining > 0U;
        }
    }

    [[nodiscard]] constexpr auto partition_iterator_exhausted(const std::size_t observed,
                                                              const std::size_t offset) const noexcept -> bool {
        if constexpr (std::is_void_v<Pad>) {
            return offset >= observed || observed - offset < size_;
        } else {
            return offset >= observed;
        }
    }

    [[nodiscard]] constexpr auto invalid_partition_iterator_state(const std::size_t observed) const noexcept -> bool {
        return size_ == 0U || step_ == 0U || observed == 0U;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        if (size_ == 0U || step_ == 0U) {
            return 0U;
        }
        const auto observed = observed_count();
        if (observed == 0U) {
            return 0U;
        }
        return emitted_chunk_count(observed);
    }

    [[nodiscard]] constexpr auto emitted_chunk_count(const std::size_t observed) const noexcept -> std::size_t {
        std::size_t chunks = 0U;
        std::size_t start = 0U;
        while (start < observed) {
            chunks += partition_chunk_is_emitted(observed - start) ? 1U : 0U;
            if (step_ >= observed - start) {
                break;
            }
            start += step_;
        }
        return chunks;
    }

    class const_iterator {
      public:
        using value_type = PartitionProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        explicit constexpr const_iterator(const PartitionProducer& producer) noexcept : producer_(&producer) {
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            value_type chunk{};
            auto iterator = std::ranges::begin(producer_->source_);
            const auto end = std::ranges::end(producer_->source_);
            advance_source_to_offset(iterator, end);
            const auto filled = fill_source_chunk(chunk, iterator, end);
            if constexpr (!std::is_void_v<Pad>) {
                fill_pad_chunk(chunk, filled);
            }
            return chunk;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (producer_ == nullptr) {
                return *this;
            }
            const auto observed = producer_->observed_count();
            if (producer_->step_ >= observed - (offset_ < observed ? offset_ : observed)) {
                offset_ = observed;
            } else {
                offset_ += producer_->step_;
            }
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            const_iterator previous = *this;
            ++(*this);
            return previous;
        }

        template <typename Iterator, typename Sentinel>
        constexpr void advance_source_to_offset(Iterator& iterator, const Sentinel& end) const noexcept {
            for (std::size_t index = 0U; index < offset_ && iterator != end; ++index) {
                ++iterator;
            }
        }

        template <typename Iterator, typename Sentinel>
        constexpr std::size_t fill_source_chunk(value_type& chunk, Iterator& iterator,
                                                const Sentinel& end) const noexcept {
            std::size_t filled = 0U;
            for (; filled < producer_->size_ && iterator != end; ++filled) {
                chunk = chunk.conj(*iterator);
                ++iterator;
            }
            return filled;
        }

        constexpr void fill_pad_chunk(value_type& chunk, std::size_t filled) const noexcept {
            if constexpr (!std::is_void_v<Pad>) {
                auto pad_iterator = std::ranges::begin(producer_->pad_);
                const auto pad_end = std::ranges::end(producer_->pad_);
                for (; filled < producer_->size_ && pad_iterator != pad_end; ++filled) {
                    chunk = chunk.conj(static_cast<SourceElement>(*pad_iterator));
                    ++pad_iterator;
                }
            } else {
                (void)chunk;
                (void)filled;
            }
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       std::default_sentinel_t sentinel) noexcept -> bool {
            (void)sentinel;
            return iterator.is_exhausted();
        }

        [[nodiscard]] constexpr auto is_exhausted() const noexcept -> bool {
            if (producer_ == nullptr) {
                return true;
            }
            const auto observed = producer_->observed_count();
            if (producer_->invalid_partition_iterator_state(observed)) {
                return true;
            }
            return producer_->partition_iterator_exhausted(observed, offset_);
        }

      private:
        const PartitionProducer* producer_{nullptr};
        std::size_t offset_{0U};
    };

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return count() == 0U ? const_iterator{} : const_iterator{*this};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

  private:
    std::size_t size_{0U};
    std::size_t step_{0U};
    std::remove_cvref_t<Source> source_{};
    std::conditional_t<std::is_void_v<Pad>, void*, std::remove_cvref_t<Pad>> pad_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto partition(Count size, const Source& source) noexcept
    -> PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Count>, void, std::remove_cvref_t<Source>> {
    return PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Count>, void, std::remove_cvref_t<Source>>{
        size,
        source,
    };
}

template <typename Count, typename Step, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source> &&
             concepts_detail::CountedSourceArguments<Step, Source>
[[nodiscard]] constexpr auto partition(Count size, Step step, const Source& source) noexcept
    -> PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, void, std::remove_cvref_t<Source>> {
    return PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, void, std::remove_cvref_t<Source>>{
        size,
        step,
        source,
    };
}

template <typename Count, typename Step, typename Pad, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source> &&
             concepts_detail::CountedSourceArguments<Step, Source> && concepts::CljonicSource<Pad> &&
             concepts::NothrowElementConstruction<std::ranges::range_value_t<const Source>,
                                                  std::ranges::range_reference_t<const Pad>>
[[nodiscard]] constexpr auto partition(Count size, Step step, const Pad& pad, const Source& source) noexcept
    -> PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, std::remove_cvref_t<Pad>,
                         std::remove_cvref_t<Source>> {
    return PartitionProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, std::remove_cvref_t<Pad>,
                             std::remove_cvref_t<Source>>{size, step, pad, source};
}

template <typename... Args>
constexpr auto partition([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::partition: expected a positive integer size, optional positive step and pad, "
                  "and exactly one supported cljonic source.");
}

} // namespace cljonic::core
