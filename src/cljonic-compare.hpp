#pragma once

#include <cljonic-concepts.hpp>
#include <cljonic-config.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <type_traits>

namespace cljonic::concepts_detail {

enum class compare_family { none, sequential, string, map, set, map_entry, variant };

template <typename T>
inline constexpr compare_family compare_family_of_v = [] constexpr -> compare_family {
    if constexpr (is_cljonic_variant_v<T>) {
        return compare_family::variant;
    } else if constexpr (is_cljonic_collection_v<T>) {
        switch (collection_kind_of_v<T>) {
        case collection_kind::vector:
        case collection_kind::queue:
        case collection_kind::string:
            return compare_family::sequential;
        case collection_kind::map:
            return compare_family::map;
        case collection_kind::set:
            return compare_family::set;
        default:
            return compare_family::none;
        }
    } else if constexpr (is_cljonic_producer_v<T>) {
        return compare_family::sequential;
    } else if constexpr (is_cljonic_map_entry_v<T>) {
        return compare_family::map_entry;
    } else {
        return compare_family::none;
    }
}();

template <typename T, typename = void>
struct compare_value_type {
    using type = void;
};

template <typename T>
struct compare_value_type<T, std::void_t<typename T::value_type>> {
    using type = T::value_type;
};

template <typename T>
using compare_value_type_t = compare_value_type<T>::type;

template <typename Lhs, typename Rhs>
concept CompareSafelyConvertiblePair =
    std::same_as<std::remove_cvref_t<Lhs>, std::remove_cvref_t<Rhs>> ||
    concepts::SafeImplicitConversion<std::remove_cvref_t<Lhs>, std::remove_cvref_t<Rhs>> ||
    concepts::SafeImplicitConversion<std::remove_cvref_t<Rhs>, std::remove_cvref_t<Lhs>>;

template <typename T>
concept PlainAsciiCharacter = std::same_as<std::remove_cvref_t<T>, char>;

template <typename Lhs, typename Rhs>
concept PlainCharPair = PlainAsciiCharacter<Lhs> && PlainAsciiCharacter<Rhs>;

template <typename Lhs, typename Rhs>
concept BooleanPair = std::same_as<std::remove_cvref_t<Lhs>, bool> && std::same_as<std::remove_cvref_t<Rhs>, bool>;

template <typename T>
concept SupportedIntegralScalar =
    std::is_integral_v<std::remove_cvref_t<T>> && !std::same_as<std::remove_cvref_t<T>, bool> &&
    !std::same_as<std::remove_cvref_t<T>, char> && !std::same_as<std::remove_cvref_t<T>, signed char> &&
    !std::same_as<std::remove_cvref_t<T>, unsigned char>;

template <typename Lhs, typename Rhs>
concept IntegralPair =
    SupportedIntegralScalar<Lhs> && SupportedIntegralScalar<Rhs> && CompareSafelyConvertiblePair<Lhs, Rhs>;

template <typename Lhs, typename Rhs>
concept ScopedEnumerationPair =
    std::is_scoped_enum_v<std::remove_cvref_t<Lhs>> && std::is_scoped_enum_v<std::remove_cvref_t<Rhs>> &&
    std::same_as<std::remove_cvref_t<Lhs>, std::remove_cvref_t<Rhs>>;

template <typename Lhs, typename Rhs>
concept UserDefinedOrderedPair =
    compare_family_of_v<Lhs> == compare_family::none && compare_family_of_v<Rhs> == compare_family::none &&
    std::same_as<std::remove_cvref_t<Lhs>, std::remove_cvref_t<Rhs>> &&
    concepts::TotallyOrdered<std::remove_cvref_t<Lhs>> && std::is_class_v<std::remove_cvref_t<Lhs>> &&
    !std::is_union_v<std::remove_cvref_t<Lhs>>;

template <typename Lhs, typename Rhs>
concept ScalarPair = PlainCharPair<Lhs, Rhs> || BooleanPair<Lhs, Rhs> || IntegralPair<Lhs, Rhs> ||
                     ScopedEnumerationPair<Lhs, Rhs> || UserDefinedOrderedPair<Lhs, Rhs>;

template <typename Lhs, typename Rhs>
concept SequentialPair = (compare_family_of_v<Lhs> == compare_family::sequential &&
                          compare_family_of_v<Rhs> == compare_family::sequential) &&
                         CompareSafelyConvertiblePair<compare_value_type_t<Lhs>, compare_value_type_t<Rhs>> &&
                         concepts::TotallyOrdered<std::remove_cvref_t<compare_value_type_t<Lhs>>> &&
                         concepts::TotallyOrdered<std::remove_cvref_t<compare_value_type_t<Rhs>>>;

template <typename Lhs, typename Rhs>
concept VariantPair =
    compare_family_of_v<Lhs> == compare_family::variant && compare_family_of_v<Rhs> == compare_family::variant &&
    std::same_as<std::remove_cvref_t<Lhs>, std::remove_cvref_t<Rhs>> &&
    requires(const std::remove_cvref_t<Lhs>& lhs, const std::remove_cvref_t<Rhs>& rhs) {
        { lhs < rhs } noexcept -> std::convertible_to<bool>;
        { rhs < lhs } noexcept -> std::convertible_to<bool>;
    };

template <typename Lhs, typename Rhs>
concept ComparePairAdmissible = ScalarPair<Lhs, Rhs> || SequentialPair<Lhs, Rhs> || VariantPair<Lhs, Rhs>;

template <typename Lhs, typename Rhs>
struct compare_common_type {
    using lhs_type = std::remove_cvref_t<Lhs>;
    using rhs_type = std::remove_cvref_t<Rhs>;
    using type = std::conditional_t<
        std::same_as<lhs_type, rhs_type>, lhs_type,
        std::conditional_t<concepts::SafeImplicitConversion<rhs_type, lhs_type>, rhs_type,
                           std::conditional_t<concepts::SafeImplicitConversion<lhs_type, rhs_type>, lhs_type, void>>>;
};

template <typename Lhs, typename Rhs>
using compare_common_type_t = compare_common_type<Lhs, Rhs>::type;

template <typename Lhs, typename Rhs>
[[nodiscard]] constexpr auto compare_values(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    using Common = compare_common_type_t<Lhs, Rhs>;
    const Common lhs_value{lhs};
    const Common rhs_value{rhs};
    if (lhs_value < rhs_value) {
        return -1;
    }
    if (lhs_value > rhs_value) {
        return 1;
    }
    return 0;
}

[[nodiscard]] constexpr auto compare_plain_char_values(char lhs, char rhs) noexcept -> int {
    const auto lhs_code = static_cast<unsigned char>(lhs);
    const auto rhs_code = static_cast<unsigned char>(rhs);
    if (lhs_code < rhs_code) {
        return -1;
    }
    return rhs_code < lhs_code ? 1 : 0;
}

template <typename LhsElement, typename RhsElement>
    requires(std::same_as<std::remove_cvref_t<LhsElement>, char> && std::same_as<std::remove_cvref_t<RhsElement>, char>)
[[nodiscard]] constexpr auto compare_element_values(const LhsElement& lhs, const RhsElement& rhs) noexcept -> int {
    return compare_plain_char_values(lhs, rhs);
}

template <typename LhsElement, typename RhsElement>
    requires(std::same_as<std::remove_cvref_t<LhsElement>, std::remove_cvref_t<RhsElement>> &&
             !std::same_as<std::remove_cvref_t<LhsElement>, char>)
[[nodiscard]] constexpr auto compare_element_values(const LhsElement& lhs, const RhsElement& rhs) noexcept -> int {
    if (lhs < rhs) {
        return -1;
    }
    return rhs < lhs ? 1 : 0;
}

template <typename LhsElement, typename RhsElement>
    requires(!std::same_as<std::remove_cvref_t<LhsElement>, std::remove_cvref_t<RhsElement>>)
[[nodiscard]] constexpr auto compare_element_values(const LhsElement& lhs, const RhsElement& rhs) noexcept -> int {
    using Common = compare_common_type_t<LhsElement, RhsElement>;
    return compare_values(Common{lhs}, Common{rhs});
}

template <typename LhsIterator, typename RhsIterator>
[[nodiscard]] constexpr auto compare_observed_prefix(LhsIterator lhs_iterator, RhsIterator rhs_iterator,
                                                     std::size_t observed_count) noexcept -> int {
    for (std::size_t index = 0U; index < observed_count; ++index) {
        const auto element_result = compare_element_values(*lhs_iterator, *rhs_iterator);
        if (element_result != 0) {
            return element_result;
        }
        if (index + 1U < observed_count) {
            ++lhs_iterator;
            ++rhs_iterator;
        }
    }
    return 0;
}

template <typename Lhs, typename Rhs>
[[nodiscard]] constexpr auto compare_prefix_walk(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    const std::size_t lhs_count = lhs.count();
    const std::size_t rhs_count = rhs.count();
    const std::size_t observed_count = std::min(lhs_count, rhs_count);
    const auto prefix_result = compare_observed_prefix(lhs.begin(), rhs.begin(), observed_count);
    if (prefix_result != 0) {
        return prefix_result;
    }
    if (lhs_count == rhs_count) {
        return 0;
    }
    return lhs_count < rhs_count ? -1 : 1;
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor Compare
 * The \b compare free function compares two admitted values and returns only a sign: negative for less, zero for
 * equivalent, and positive for greater. The magnitude of the return value is not specified.
 *
 * Supported operands include Boolean pairs, pairs of C++ \c char values compared by unsigned byte code, losslessly
 * convertible integral pairs, same-type scoped enumerations, and user-defined types that provide stable equality and
 * total ordering. Floating-point values, signed or unsigned \c char aliases, mixed character/integer pairs, maps,
 * sets, map entries, pointers, standard-library containers/ranges/views, wrappers, and standard-library variants are
 * rejected.
 *
 * \ref Vector "Vectors", \ref Queue "Queues", \ref String "Strings", and compatible producers compare
 * lexicographically with each other by their produced elements, for example Vector-to-Queue, String-to-Vector, or
 * Vector-to-Range. The element types must satisfy the applicable safe-conversion and total-order rules. Producer
 * comparison is lazy and observes no more than \b CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE elements. \ref
 * Variant "Variants" are supported only when every alternative is totally ordered.
 *
 * \b Examples
 *
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto less_bool = compare(false, true);
   constexpr auto greater_bool = compare(true, false);
   constexpr auto char_less = compare('a', 'b');
   constexpr auto numbers = vector(1, 2, 3);
   constexpr auto prefix = vector(1, 2);
   constexpr auto produced = range(1, 4);
   constexpr auto queued = queue(1, 2, 3);
   constexpr auto text = string("Hi");
   constexpr auto text_characters = vector<char, 2>('H', 'i');
   constexpr auto variant_low = variant<int, long>(1);
   constexpr auto variant_high = variant<int, long>(2L);

   static_assert(less_bool < 0);
   static_assert(greater_bool > 0);
   static_assert(char_less < 0);
   static_assert(compare(prefix, numbers) < 0);
   static_assert(compare(numbers, produced) == 0);
   static_assert(compare(numbers, queued) == 0);
   static_assert(compare(text, string("Hi")) == 0);
   static_assert(compare(text, text_characters) == 0);
   static_assert(compare(variant_low, variant_high) < 0);

   const auto runtime_left = 7;
   const auto runtime_result = compare(runtime_left, 8);
   const auto runtime_numbers =
       vector(runtime_left, runtime_left + 1, runtime_left + 2);
   const auto runtime_queue =
       queue(runtime_left, runtime_left + 1, runtime_left + 2);
   const auto runtime_range = range(runtime_left, runtime_left + 3);
   const auto runtime_text = string("Hi");
   const auto runtime_characters = vector<char, 2>('H', 'i');
   const auto runtime_variant = variant<int, long>(runtime_left);
   const auto runtime_variant_higher = variant<int, long>(8L);
   const auto runtime_collection_result =
       compare(runtime_numbers, runtime_queue);
   const auto runtime_producer_result = compare(runtime_numbers, runtime_range);
   const auto runtime_string_result = compare(runtime_text, runtime_characters);
   const auto runtime_variant_result =
       compare(runtime_variant, runtime_variant_higher);

   return less_bool < 0 && greater_bool > 0 && char_less < 0 &&
                  runtime_result < 0 && runtime_collection_result == 0 &&
                  runtime_producer_result == 0 && runtime_string_result == 0 &&
                  runtime_variant_result < 0
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::BooleanPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    if (lhs == rhs) {
        return 0;
    }
    return lhs ? 1 : -1;
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::PlainCharPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    const auto lhs_code = static_cast<unsigned char>(lhs);
    const auto rhs_code = static_cast<unsigned char>(rhs);
    if (lhs_code < rhs_code) {
        return -1;
    }
    if (rhs_code < lhs_code) {
        return 1;
    }
    return 0;
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::IntegralPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    return cljonic::concepts_detail::compare_values(lhs, rhs);
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::ScopedEnumerationPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    using Enum = std::remove_cvref_t<Lhs>;
    using Underlying = std::underlying_type_t<Enum>;
    const auto lhs_value = static_cast<Underlying>(lhs);
    const auto rhs_value = static_cast<Underlying>(rhs);
    return cljonic::concepts_detail::compare_values(lhs_value, rhs_value);
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::UserDefinedOrderedPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    if (lhs < rhs) {
        return -1;
    }
    if (rhs < lhs) {
        return 1;
    }
    return 0;
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::SequentialPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    return cljonic::concepts_detail::compare_prefix_walk(lhs, rhs);
}

template <typename Lhs, typename Rhs>
    requires cljonic::concepts_detail::VariantPair<Lhs, Rhs>
[[nodiscard]] constexpr auto compare(const Lhs& lhs, const Rhs& rhs) noexcept -> int {
    if (lhs < rhs) {
        return -1;
    }
    if (rhs < lhs) {
        return 1;
    }
    return 0;
}

template <typename Lhs, typename Rhs>
    requires(!cljonic::concepts_detail::ComparePairAdmissible<Lhs, Rhs>)
constexpr auto compare([[maybe_unused]] const Lhs& lhs, [[maybe_unused]] const Rhs& rhs) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Lhs, Rhs>,
                  "cljonic::compare: requires exactly two admitted scalar, sequential, String, or Variant operands.");
}

} // namespace cljonic::core
