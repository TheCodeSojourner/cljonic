#pragma once

#include <cstddef>
#include <ranges>
#include <type_traits>

#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>

namespace cljonic::core {

/** \anchor PartitionAll
 * The \b partition_all free function lazily divides one cljonic source into bounded owning \ref Vector "Vector" chunks
 * and includes the final nonempty short chunk.
 *
 * Use \c partition_all(n, source) or \c partition_all(n, step, source). The two-argument form uses \c step equal to \c
 * n. A step greater than \c n leaves gaps; a step less than \c n permits overlap.
 *
 \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"

 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(1, 2, 3, 4, 5);
   constexpr auto chunks = partition_all(2, values);

   static_assert(equal(count(chunks), 3U));
   static_assert(equal(first(chunks), vector(1, 2)));
   static_assert(equal(second(chunks), vector(3, 4)));
   static_assert(equal(first(drop(2, chunks)), vector(5)));

   constexpr auto queue_values = queue(10, 20, 30);
   constexpr auto queue_chunks = partition_all(2, queue_values);
   static_assert(equal(count(queue_chunks), 2U));
   static_assert(equal(first(queue_chunks), vector(10, 20)));
   static_assert(equal(second(queue_chunks), vector(30)));

   constexpr auto text = string("abc");
   constexpr auto text_chunks = partition_all(2, text);
   static_assert(equal(count(text_chunks), 2U));
   static_assert(equal(first(text_chunks), vector('a', 'b')));
   static_assert(equal(second(text_chunks), vector('c')));

   const auto runtime_values = vector(100, 200, 300);
   const auto runtime_chunks = partition_all(2, runtime_values);

   return (equal(count(runtime_chunks), 2U) &&
           equal(first(runtime_chunks), vector(100, 200)) &&
           equal(second(runtime_chunks), vector(300)))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Count, typename Step, typename Source>
class PartitionAllProducer {
  public:
    using SourceElement = std::ranges::range_value_t<const Source>;
    using value_type = Vector<SourceElement, CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE>;

    constexpr PartitionAllProducer(Count size, const Source& source) noexcept
        : size_(concepts_detail::normalize_producer_count(size)), step_(size_), source_(source) {
    }

    constexpr PartitionAllProducer(Count size, Step step, const Source& source) noexcept
        : size_(concepts_detail::normalize_producer_count(size)),
          step_(concepts_detail::normalize_producer_count(step)), source_(source) {
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        if (size_ == 0U || step_ == 0U) {
            return 0U;
        }
        const auto observed = observed_count();
        return observed == 0U ? 0U : emitted_chunk_count(observed);
    }

  private:
    [[nodiscard]] constexpr auto emitted_chunk_count(const std::size_t observed) const noexcept -> std::size_t {
        std::size_t chunks = 0U;
        std::size_t offset = 0U;
        while (offset < observed) {
            ++chunks;
            const auto remaining = observed - offset;
            if (step_ >= remaining) {
                break;
            }
            offset += step_;
        }
        return chunks;
    }

  public:
    class const_iterator {
      public:
        using value_type = PartitionAllProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default; // LCOV_EXCL_LINE

        explicit constexpr const_iterator(const PartitionAllProducer& producer) noexcept : producer_(&producer) {
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            value_type chunk{};
            auto iterator = std::ranges::begin(producer_->source_);
            const auto end = std::ranges::end(producer_->source_);
            advance_to_offset(iterator, end);
            fill_chunk(chunk, iterator, end);
            return chunk;
        }

        template <typename Iterator, typename Sentinel>
        constexpr void advance_to_offset(Iterator& iterator, const Sentinel& end) const noexcept {
            for (std::size_t index = 0U; index < offset_ && iterator != end; ++index) {
                ++iterator;
            }
        }

        template <typename Iterator, typename Sentinel>
        constexpr void fill_chunk(value_type& chunk, Iterator& iterator, const Sentinel& end) const noexcept {
            for (std::size_t filled = 0U; filled < producer_->size_ && iterator != end; ++filled) {
                chunk = chunk.conj(*iterator);
                ++iterator;
            }
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (producer_ == nullptr) {
                return *this;
            }
            const auto observed = producer_->observed_count();
            if (offset_ >= observed) {
                return *this;
            }
            const auto remaining = observed - offset_;
            if (producer_->step_ >= remaining) {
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

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       std::default_sentinel_t sentinel) noexcept -> bool {
            (void)sentinel;
            return iterator.is_exhausted();
        }

        [[nodiscard]] constexpr auto is_exhausted() const noexcept -> bool {
            if (producer_ == nullptr || producer_->size_ == 0U || producer_->step_ == 0U) {
                return true;
            }
            return offset_ >= producer_->observed_count();
        }

      private:
        const PartitionAllProducer* producer_{nullptr};
        std::size_t offset_{0U};
    };

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return count() == 0U ? const_iterator{} : const_iterator{*this};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

  private:
    [[nodiscard]] constexpr auto observed_count() const noexcept -> std::size_t {
        return std::min<std::size_t>(source_.count(), CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    }

    std::size_t size_{0U};
    std::size_t step_{0U};
    std::remove_cvref_t<Source> source_{};
};

template <typename Count, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source>
[[nodiscard]] constexpr auto partition_all(Count size, const Source& source) noexcept
    -> PartitionAllProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Count>, std::remove_cvref_t<Source>> {
    return PartitionAllProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Count>, std::remove_cvref_t<Source>>{
        size,
        source,
    };
}

template <typename Count, typename Step, typename Source>
    requires concepts_detail::CountedSourceArguments<Count, Source> &&
             concepts_detail::CountedSourceArguments<Step, Source>
[[nodiscard]] constexpr auto partition_all(Count size, Step step, const Source& source) noexcept
    -> PartitionAllProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, std::remove_cvref_t<Source>> {
    return PartitionAllProducer<std::remove_cvref_t<Count>, std::remove_cvref_t<Step>, std::remove_cvref_t<Source>>{
        size,
        step,
        source,
    };
}

template <typename... Args>
constexpr auto partition_all([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::partition_all: expected a positive integer size, optional positive step, "
                  "and exactly one supported cljonic source.");
}

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename Count, typename Step, typename Source>
struct producer_traits<cljonic::core::PartitionAllProducer<Count, Step, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::partition_all;
};

} // namespace cljonic::concepts_detail
