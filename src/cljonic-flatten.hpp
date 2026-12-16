#pragma once

#include <cljonic-concepts.hpp>

#include <optional>
#include <ranges>
#include <type_traits>

namespace cljonic {

namespace concepts_detail {

template <typename T>
struct flatten_leaf_type {
    using type = std::remove_cvref_t<T>;
};

template <typename T>
    requires concepts::CljonicVector<std::remove_cvref_t<T>> || concepts::CljonicQueue<std::remove_cvref_t<T>>
struct flatten_leaf_type<T> {
    using element_type = std::ranges::range_value_t<const std::remove_cvref_t<T>>;
    using type = flatten_leaf_type<element_type>::type;
};

template <typename T>
    requires concepts::CljonicString<std::remove_cvref_t<T>>
struct flatten_leaf_type<T> {
    using type = char;
};

template <typename T>
    requires concepts::CljonicProducer<std::remove_cvref_t<T>>
struct flatten_leaf_type<T> {
    using element_type = std::ranges::range_value_t<const std::remove_cvref_t<T>>;
    using type = flatten_leaf_type<element_type>::type;
};

template <typename T>
using FlattenLeafType = flatten_leaf_type<std::remove_cvref_t<T>>::type;

constexpr auto saturating_multiply(std::size_t lhs, std::size_t rhs) noexcept -> std::size_t {
    if (lhs == 0U || rhs == 0U) {
        return 0U;
    }
    if (lhs > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE / rhs) {
        return CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE + 1U;
    }
    return lhs * rhs;
}

template <typename T>
struct flatten_maximum_output_count_traits {
    static constexpr std::size_t value = 1U;
};

template <typename T>
    requires concepts::CljonicVector<std::remove_cvref_t<T>> || concepts::CljonicQueue<std::remove_cvref_t<T>>
struct flatten_maximum_output_count_traits<T> {
    using Type = std::remove_cvref_t<T>;
    using Element = std::ranges::range_value_t<const Type>;
    static constexpr std::size_t value =
        saturating_multiply(Type::capacity(), flatten_maximum_output_count_traits<Element>::value);
};

template <typename T>
    requires concepts::CljonicString<std::remove_cvref_t<T>>
struct flatten_maximum_output_count_traits<T> {
    using Type = std::remove_cvref_t<T>;
    static constexpr std::size_t value = Type::capacity();
};

template <typename T>
    requires concepts::CljonicProducer<std::remove_cvref_t<T>>
struct flatten_maximum_output_count_traits<T> {
    using Type = std::remove_cvref_t<T>;
    using Element = std::ranges::range_value_t<const Type>;
    static constexpr std::size_t value = saturating_multiply(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE,
                                                             flatten_maximum_output_count_traits<Element>::value);
};

template <typename T>
constexpr std::size_t flatten_maximum_output_count() noexcept {
    return flatten_maximum_output_count_traits<std::remove_cvref_t<T>>::value;
}

template <typename T>
concept FlattenScalarLeaf =
    concepts::NothrowCollectionElement<std::remove_cvref_t<T>> && !std::ranges::range<std::remove_cvref_t<T>>;

template <typename T>
concept FlattenSupportedProducer =
    concepts::CljonicProducer<std::remove_cvref_t<T>> &&
    ((producer_kind_of_v<T> >= producer_kind::range && producer_kind_of_v<T> <= producer_kind::distinct) ||
     producer_kind_of_v<T> == producer_kind::flatten || producer_kind_of_v<T> == producer_kind::map ||
     producer_kind_of_v<T> == producer_kind::filter || producer_kind_of_v<T> == producer_kind::take_nth ||
     producer_kind_of_v<T> == producer_kind::take || producer_kind_of_v<T> == producer_kind::drop);

template <typename T>
concept FlattenNestedArguments = FlattenScalarLeaf<T> || concepts::CljonicVector<std::remove_cvref_t<T>> ||
                                 concepts::CljonicQueue<std::remove_cvref_t<T>> ||
                                 concepts::CljonicString<std::remove_cvref_t<T>> || FlattenSupportedProducer<T>;

template <typename T>
concept FlattenSourceArguments =
    std::is_nothrow_copy_constructible_v<std::remove_cvref_t<T>> &&
    (concepts::CljonicVector<std::remove_cvref_t<T>> || concepts::CljonicQueue<std::remove_cvref_t<T>> ||
     concepts::CljonicString<std::remove_cvref_t<T>> || FlattenSupportedProducer<T>) &&
    []<typename U> {
        if constexpr (concepts::CljonicVector<std::remove_cvref_t<U>>) {
            return FlattenNestedArguments<std::ranges::range_value_t<const std::remove_cvref_t<U>>>;
        } else if constexpr (concepts::CljonicQueue<std::remove_cvref_t<U>>) {
            return FlattenNestedArguments<std::ranges::range_value_t<const std::remove_cvref_t<U>>>;
        } else if constexpr (concepts::CljonicString<std::remove_cvref_t<U>>) {
            return true;
        } else {
            using Element = std::ranges::range_value_t<const std::remove_cvref_t<U>>;
            return FlattenNestedArguments<Element>;
        }
    }.template operator()<std::remove_cvref_t<T>>();

template <typename Source>
concept FlattenNestedSequence =
    concepts::CljonicVector<std::remove_cvref_t<Source>> || concepts::CljonicQueue<std::remove_cvref_t<Source>> ||
    concepts::CljonicString<std::remove_cvref_t<Source>> || concepts::CljonicProducer<std::remove_cvref_t<Source>>;

template <typename Source, typename Leaf>
    requires(!FlattenNestedSequence<Source>)
constexpr bool collect_flatten_leaves(const Source& source, std::size_t target, std::size_t& seen,
                                      std::optional<Leaf>& result) noexcept {
    if (seen != target) {
        ++seen;
        return false;
    }
    result.emplace(static_cast<Leaf>(source));
    return true;
}

template <typename Source, typename Leaf>
    requires FlattenNestedSequence<Source>
constexpr bool collect_flatten_leaves(const Source& source, std::size_t target, std::size_t& seen,
                                      std::optional<Leaf>& result) noexcept {
    for (const auto& element : source) {
        if (collect_flatten_leaves(element, target, seen, result)) {
            return true;
        }
    }
    return false;
}

template <typename Source>
    requires FlattenSourceArguments<Source>
class Flatten {
  public:
    using value_type = FlattenLeafType<Source>;
    static constexpr std::size_t maximum_output_count = flatten_maximum_output_count<Source>();

    class const_iterator {
      public:
        using value_type = Flatten::value_type;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;

        constexpr const_iterator(const Source* source, std::size_t output_skip) noexcept
            : source_(source), output_skip_(output_skip), remaining_(maximum_output_count()) {
            initialize();
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> value_type {
            return current_.value();
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            ++output_skip_;
            initialize();
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            auto previous = *this;
            ++(*this);
            return previous;
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& iterator,
                                                       [[maybe_unused]] std::default_sentinel_t sentinel) noexcept
            -> bool {
            return !iterator.current_.has_value();
        }

      private:
        static constexpr std::size_t maximum_output_count() noexcept {
            return Flatten::maximum_output_count > CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                       ? 0U
                       : Flatten::maximum_output_count;
        }

        constexpr void initialize() noexcept {
            current_.reset();
            if (source_ == nullptr || remaining_ == 0U) {
                return;
            }
            std::size_t seen = 0U;
            collect_flatten_leaves(*source_, output_skip_, seen, current_);
            if (!current_) {
                remaining_ = 0U;
            }
        }

        const Source* source_{nullptr};
        std::size_t output_skip_{0U};
        std::size_t remaining_{0U};
        std::optional<value_type> current_{};
    };

    constexpr Flatten() noexcept
        requires std::is_nothrow_default_constructible_v<Source>
    = default;

    constexpr explicit Flatten(const Source& source) noexcept : source_(source) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{&source_, output_skip_};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> std::default_sentinel_t {
        return {};
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        std::size_t result = 0U;
        for ([[maybe_unused]] const auto& value : *this) {
            ++result;
        }
        return result;
    }

    [[nodiscard]] constexpr auto is_finite() const noexcept -> bool {
        return true;
    }

  private:
    constexpr Flatten(const Source& source, std::size_t output_skip) noexcept
        : source_(source), output_skip_(output_skip) {
    }

    Source source_{};
    std::size_t output_skip_{0U};

    friend struct FlattenNextAccess;
};

struct FlattenNextAccess {
    template <typename Source>
    [[nodiscard]] static constexpr auto tail(const Flatten<Source>& producer) noexcept -> Flatten<Source> {
        const auto next_skip = producer.output_skip_ == CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE
                                   ? producer.output_skip_
                                   : producer.output_skip_ + 1U;
        return Flatten<Source>{producer.source_, next_skip};
    }
};

template <typename Source>
struct producer_traits<Flatten<Source>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = true;
    static constexpr producer_kind kind = producer_kind::flatten;
};

template <typename Source>
struct contains_floating_point<Flatten<Source>> : contains_floating_point<Source> {};

template <typename Source>
struct contains_callable<Flatten<Source>> : contains_callable<Source> {};

template <typename Source>
struct contains_standard_range<Flatten<Source>> : contains_standard_range<Source> {};

template <typename Source>
struct walker_coverage<Flatten<Source>> {
    static constexpr bool declared = true;
};

} // namespace concepts_detail

template <typename Source>
using Flatten = concepts_detail::Flatten<Source>;

} // namespace cljonic

namespace cljonic::core {

/** \anchor Flatten
 * \c flatten(source) recursively traverses admitted cljonic sequences in depth-first left-to-right order and returns
 * an owning finite producer that emits each leaf value incrementally. It accepts any supported cljonic source.
 *
 * Nested strings contribute characters. Scalars are leaf values. Map, Set, MapEntry, external ranges and containers,
 * arrays, unsupported nested types, and wrong arity are rejected at compile time.
 *
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto queued_vectors = queue(vector(1, 2), vector(3, 4));
  constexpr auto queued_result = flatten(queued_vectors);
  static_assert(count(queued_result) == 4);
  static_assert(equal(queued_result, vector(1, 2, 3, 4)));

  constexpr auto nested_strings = vector(string("ab"), string("cd"));
  constexpr auto text_result = flatten(nested_strings);
  static_assert(count(text_result) == 4);
  static_assert(equal(text_result, vector<char, 4>('a', 'b', 'c', 'd')));

  const auto runtime_nested = vector(queue(5, 6), queue(7, 8));
  const auto runtime_result = flatten(runtime_nested);
  return equal(runtime_result, vector(5, 6, 7, 8)) ? 0 : 1;
}
~~~~~
 */
template <typename Source>
    requires concepts_detail::FlattenSourceArguments<std::remove_cvref_t<Source>> &&
             (concepts_detail::flatten_maximum_output_count<std::remove_cvref_t<Source>>() <=
              CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE)
[[nodiscard]] constexpr auto flatten(const Source& source) noexcept -> Flatten<std::remove_cvref_t<Source>> {
    return Flatten<std::remove_cvref_t<Source>>{source};
}

template <typename... Args>
constexpr auto flatten([[maybe_unused]] const Args&... args) noexcept -> concepts_detail::RejectedProducerFactory {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::flatten: expected exactly one supported cljonic source. "
                  "Map, Set, MapEntry, external ranges, containers, arrays, unsupported nested types, and "
                  "scalar top-level values are not supported.");
    return {};
}

} // namespace cljonic::core
