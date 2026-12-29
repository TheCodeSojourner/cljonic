#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <ranges>
#include <tuple>
#include <type_traits>

#include <cljonic-concepts.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::core {

template <typename F, typename Source>
inline constexpr bool keep_parameters_safe_v = [] constexpr {
    if constexpr (!cljonic::concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = cljonic::concepts_detail::CallableParameterTypes<F>;
        if constexpr (std::tuple_size_v<Params> >= 1) {
            return cljonic::concepts::SafeImplicitConversion<std::tuple_element_t<0, Params>,
                                                             std::ranges::range_value_t<const Source>>;
        } else {
            return false;
        }
    }
}();

template <typename F, typename Source, typename = void>
struct KeepTransformerResult : std::false_type {};

template <typename F, typename Source>
struct KeepTransformerResult<
    F, Source,
    std::void_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>> {
    using result_type =
        std::remove_cvref_t<std::invoke_result_t<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>>>;
    static constexpr bool value = cljonic::presence_detail::IsTryResult<result_type>::value;
};

template <typename R>
struct KeepOutputElement;

template <typename T>
struct KeepOutputElement<cljonic::TryResult<T>> {
    using type = std::remove_cvref_t<T>;
};

template <typename F, typename Source>
concept KeepCallable =
    cljonic::concepts::CljonicSource<Source> &&
    cljonic::concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>> &&
    std::copy_constructible<std::decay_t<F>> && std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::ranges::range_reference_t<const Source>> &&
    KeepTransformerResult<F, Source>::value && keep_parameters_safe_v<F, Source> &&
    requires { typename KeepOutputElement<typename KeepTransformerResult<F, Source>::result_type>::type; } &&
    cljonic::concepts::NothrowCollectionElement<
        typename KeepOutputElement<typename KeepTransformerResult<F, Source>::result_type>::type>;

template <typename F, typename Source>
inline constexpr bool keep_indexed_parameters_safe_v = [] constexpr {
    if constexpr (!cljonic::concepts_detail::CallableParameters<std::decay_t<F>>::known) {
        return true;
    } else {
        using Params = cljonic::concepts_detail::CallableParameterTypes<F>;
        if constexpr (std::tuple_size_v<Params> >= 2) {
            return cljonic::concepts::SafeImplicitConversion<std::tuple_element_t<0, Params>, std::size_t> &&
                   cljonic::concepts::SafeImplicitConversion<std::tuple_element_t<1, Params>,
                                                             std::ranges::range_value_t<const Source>>;
        } else {
            return false;
        }
    }
}();

template <typename F, typename Source, typename = void>
struct KeepIndexedTransformerResult : std::false_type {};

template <typename F, typename Source>
struct KeepIndexedTransformerResult<F, Source,
                                    std::void_t<std::invoke_result_t<const std::decay_t<F>&, std::size_t,
                                                                     std::ranges::range_reference_t<const Source>>>> {
    using result_type = std::remove_cvref_t<
        std::invoke_result_t<const std::decay_t<F>&, std::size_t, std::ranges::range_reference_t<const Source>>>;
    static constexpr bool value = cljonic::presence_detail::IsTryResult<result_type>::value;
};

template <typename F, typename Source>
concept KeepIndexedCallable =
    cljonic::concepts::CljonicSource<Source> &&
    cljonic::concepts::NothrowCollectionElement<std::ranges::range_value_t<const Source>> &&
    std::copy_constructible<std::decay_t<F>> && std::is_nothrow_copy_constructible_v<std::decay_t<F>> &&
    std::is_nothrow_invocable_v<const std::decay_t<F>&, std::size_t, std::ranges::range_reference_t<const Source>> &&
    KeepIndexedTransformerResult<F, Source>::value && keep_indexed_parameters_safe_v<F, Source> &&
    requires { typename KeepOutputElement<typename KeepIndexedTransformerResult<F, Source>::result_type>::type; } &&
    cljonic::concepts::NothrowCollectionElement<
        typename KeepOutputElement<typename KeepIndexedTransformerResult<F, Source>::result_type>::type>;

template <typename F, typename Source>
    requires KeepCallable<F, Source>
class KeepProducer;

template <typename F, typename Source>
    requires KeepIndexedCallable<F, Source>
class KeepIndexedProducer;

} // namespace cljonic::core

namespace cljonic::concepts_detail {

template <typename F, typename Source>
struct producer_traits<cljonic::core::KeepProducer<F, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::keep;
};

template <typename F, typename Source>
struct producer_traits<cljonic::core::KeepIndexedProducer<F, Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::keep_indexed;
};

} // namespace cljonic::concepts_detail

namespace cljonic::core {

template <typename F, typename Source>
    requires KeepCallable<F, Source>
class KeepProducer {
  public:
    using ResultType = KeepTransformerResult<F, Source>::result_type;
    using value_type = KeepOutputElement<ResultType>::type;
    using Transformer = std::decay_t<F>;

    class const_iterator {
      public:
        using value_type = KeepProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        constexpr const_iterator(const Transformer& transformer, const Source& source) noexcept
            : transformer_(&transformer), iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                               CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)) {
            advance_to_present();
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> const value_type& {
            return output_.value;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U || iterator_ == end_) {
                remaining_ = 0U;
                return *this;
            }
            ++iterator_;
            --remaining_;
            advance_to_present();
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
        constexpr void advance_to_present() noexcept {
            while (remaining_ != 0U && iterator_ != end_) {
                output_ = std::invoke(*transformer_, *iterator_);
                if (output_.present) {
                    return;
                }
                ++iterator_;
                --remaining_;
            }
        }

        const Transformer* transformer_{nullptr};
        std::ranges::iterator_t<const Source> iterator_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
        TryResult<value_type> output_{};
    };

    constexpr explicit KeepProducer(const F& transformer, const Source& source) noexcept
        : transformer_(transformer), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{transformer_, source_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        auto transformer = transformer_;
        auto source = source_;
        std::size_t remaining = std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                                      CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
        std::size_t present = 0U;
        auto iterator = std::ranges::begin(source);
        const auto end = std::ranges::end(source);
        while (remaining != 0U && iterator != end) {
            if (std::invoke(transformer, *iterator).present) {
                ++present;
            }
            ++iterator;
            --remaining;
        }
        return present;
    }

  private:
    Transformer transformer_;
    std::remove_cvref_t<Source> source_;
};

template <typename F, typename Source>
    requires KeepIndexedCallable<F, Source>
class KeepIndexedProducer {
  public:
    using ResultType = KeepIndexedTransformerResult<F, Source>::result_type;
    using value_type = KeepOutputElement<ResultType>::type;
    using Transformer = std::decay_t<F>;

    class const_iterator {
      public:
        using value_type = KeepIndexedProducer::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        constexpr const_iterator(const Transformer& transformer, const Source& source) noexcept
            : transformer_(&transformer), iterator_(std::ranges::begin(source)), end_(std::ranges::end(source)),
              remaining_(std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                               CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)) {
            advance_to_present();
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> const value_type& {
            return output_.value;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (remaining_ == 0U || iterator_ == end_) {
                remaining_ = 0U;
                return *this;
            }
            ++iterator_;
            ++index_;
            --remaining_;
            advance_to_present();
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
        constexpr void advance_to_present() noexcept {
            while (remaining_ != 0U && iterator_ != end_) {
                output_ = std::invoke(*transformer_, index_, *iterator_);
                if (output_.present) {
                    return;
                }
                ++iterator_;
                ++index_;
                --remaining_;
            }
        }

        const Transformer* transformer_{nullptr};
        std::ranges::iterator_t<const Source> iterator_{};
        std::ranges::sentinel_t<const Source> end_{};
        std::size_t remaining_{0U};
        std::size_t index_{0U};
        TryResult<value_type> output_{};
    };

    constexpr explicit KeepIndexedProducer(const F& transformer, const Source& source) noexcept
        : transformer_(transformer), source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{transformer_, source_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return std::default_sentinel;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        auto transformer = transformer_;
        auto source = source_;
        std::size_t remaining = std::min<std::size_t>(static_cast<std::size_t>(source.count()),
                                                      CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
        std::size_t present = 0U;
        std::size_t index = 0U;
        auto iterator = std::ranges::begin(source);
        const auto end = std::ranges::end(source);
        while (remaining != 0U && iterator != end) {
            if (std::invoke(transformer, index, *iterator).present) {
                ++present;
            }
            ++iterator;
            ++index;
            --remaining;
        }
        return present;
    }

  private:
    Transformer transformer_;
    std::remove_cvref_t<Source> source_;
};

/** \anchor KeepFunction
 * \c keep(transformer, source) returns an owning lazy producer. The transformer must return \ref TryResult
 * "TryResult<T>"; only present values are yielded. Traversal and count stay within the source's bounded observation
 * window.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto keep_even = [](const auto value) noexcept {
    using T = std::remove_cvref_t<decltype(value)>;
    return is_even(value) ? TryResult{value, true} : TryResult{T{}, false};
  };
  constexpr auto kept = keep(keep_even, vector(1, 2, 3, 4));
  constexpr auto repeated = keep(keep_even, repeat(6, 2));
  constexpr auto ranged = keep(keep_even, range(1, 6));
  static_assert(equal(count(kept), std::size_t{2}));
  static_assert(equal(kept, vector(2, 4)));
  static_assert(equal(next(kept), vector(4)));
  static_assert(equal(repeated, vector(2, 2, 2, 2, 2, 2)));
  static_assert(equal(ranged, vector(2, 4)));

  const auto start = 1;
  const auto runtime_values = vector(start, start + 1, start + 2, start + 3);
  const auto runtime_kept = keep(keep_even, runtime_values);
  const auto runtime_repeated = keep(keep_even, repeat(start + 1, start + 1));
  const auto runtime_ranged = keep(keep_even, range(start, start + 5));

  return equal(count(runtime_kept), 2U) &&
                 equal(runtime_kept, vector(start + 1, start + 3)) &&
                 equal(next(runtime_kept), vector(start + 3)) &&
                 equal(count(runtime_repeated), start + 1U) &&
                 equal(runtime_ranged, vector(start + 1, start + 3))
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires KeepCallable<F, Source>
[[nodiscard]] constexpr auto keep(const F& transformer, const Source& source) noexcept
    -> KeepProducer<std::decay_t<F>, std::remove_cvref_t<Source>> {
    return KeepProducer<std::decay_t<F>, std::remove_cvref_t<Source>>{transformer, source};
}

/** \anchor KeepIndexedFunction
 * \c keep_indexed(transformer, source) invokes the transformer as \c transformer(index, element), with a zero-based
 * index, and retains only present TryResult values.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto keep_even_at_odd_index = [](const auto index,
                                             const auto value) noexcept {
    using T = std::remove_cvref_t<decltype(value)>;
    return is_odd(index) && is_even(value) ? TryResult{value, true}
                                           : TryResult{T{}, false};
  };
  constexpr auto indexed =
      keep_indexed(keep_even_at_odd_index, vector(1, 2, 3, 4));
  constexpr auto repeated = keep_indexed(keep_even_at_odd_index, repeat(6, 2));
  constexpr auto ranged = keep_indexed(keep_even_at_odd_index, range(1, 6));
  static_assert(equal(count(indexed), 2U));
  static_assert(equal(indexed, vector(2, 4)));
  static_assert(equal(next(indexed), vector(4)));
  static_assert(equal(repeated, vector(2, 2, 2)));
  static_assert(equal(ranged, vector(2, 4)));

  const auto start = 1;
  const auto runtime_values = vector(start, start + 1, start + 2, start + 3);
  const auto runtime_indexed =
      keep_indexed(keep_even_at_odd_index, runtime_values);
  const auto runtime_repeated =
      keep_indexed(keep_even_at_odd_index, repeat(start + 1, start + 1));
  const auto runtime_ranged =
      keep_indexed(keep_even_at_odd_index, range(start, start + 5));

  return equal(count(runtime_indexed), 2U) &&
                 equal(runtime_indexed, vector(start + 1, start + 3)) &&
                 equal(next(runtime_indexed), vector(start + 3)) &&
                 equal(count(runtime_repeated), 1U) &&
                 equal(runtime_ranged, vector(start + 1, start + 3))
             ? 0
             : 1;
}
~~~~~
 */
template <typename F, typename Source>
    requires KeepIndexedCallable<F, Source>
[[nodiscard]] constexpr auto keep_indexed(const F& transformer, const Source& source) noexcept
    -> KeepIndexedProducer<std::decay_t<F>, std::remove_cvref_t<Source>> {
    return KeepIndexedProducer<std::decay_t<F>, std::remove_cvref_t<Source>>{transformer, source};
}

template <typename... Args>
constexpr auto keep_indexed([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::keep_indexed: expected a transformer and one cljonic source; the transformer must accept "
                  "(std::size_t, const source element) and return TryResult<T>, with no storage or index conversion "
                  "narrowing.");
}

template <typename... Args>
constexpr auto keep([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::keep: expected a transformer and one cljonic source; the transformer must return "
                  "TryResult<T>, and T and source elements must satisfy cljonic nothrow storage.");
}

} // namespace cljonic::core
