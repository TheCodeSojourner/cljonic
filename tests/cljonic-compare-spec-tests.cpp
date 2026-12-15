#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>
#include <optional>
#include <span>
#include <tuple>
#include <variant>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {

struct OrderedPoint {
    int x;
    int y;

    [[nodiscard]] constexpr auto operator==(const OrderedPoint& other) const noexcept -> bool {
        return x == other.x && y == other.y;
    }

    [[nodiscard]] constexpr auto operator<(const OrderedPoint& other) const noexcept -> bool {
        return x != other.x ? x < other.x : y < other.y;
    }

    [[nodiscard]] constexpr auto operator>(const OrderedPoint& other) const noexcept -> bool {
        return other < *this;
    }

    [[nodiscard]] constexpr auto operator<=(const OrderedPoint& other) const noexcept -> bool {
        return !(other < *this);
    }

    [[nodiscard]] constexpr auto operator>=(const OrderedPoint& other) const noexcept -> bool {
        return !(*this < other);
    }
};

enum class Priority : int { Low = 1, High = 10 };

} // namespace

TEST_CASE("compare implements scalar sign-only ordering", "[compare][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.CompareFunction");
    TRACE_ID("invariant.CompareFunction.CompareAcceptsExactlyTwoOperands");
    TRACE_ID("invariant.CompareFunction.CompareReturnsSignOnly");
    TRACE_ID("invariant.CompareFunction.CompareBooleanFalseBeforeTrue");
    TRACE_ID("invariant.CompareFunction.ComparePlainCharUnsignedByteCodes");
    TRACE_ID("invariant.CompareFunction.CompareIntegralLosslessDomain");
    TRACE_ID("invariant.CompareFunction.CompareRejectsIncompatibleScalarPairs");
    TRACE_ID("invariant.CompareFunction.CompareScopedEnumerations");
    TRACE_ID("invariant.CompareFunction.CompareUserDefinedTypes");
    TRACE_ID("invariant.CompareFunction.CompareResourceAndMutationContract");
    TRACE_ID("invariant.CompareFunction.CompareNoRuntimePreflight");

    STATIC_REQUIRE(compare(false, false) == 0);
    STATIC_REQUIRE(compare(false, true) < 0);
    STATIC_REQUIRE(compare(true, false) > 0);
    STATIC_REQUIRE(compare('a', 'a') == 0);
    STATIC_REQUIRE(compare('a', 'b') < 0);
    STATIC_REQUIRE(compare('z', 'a') > 0);
    STATIC_REQUIRE(compare(static_cast<char>(0x80), 'x') > 0);
    STATIC_REQUIRE(compare('x', static_cast<char>(0x80)) < 0);

    STATIC_REQUIRE(compare(1, 1) == 0);
    STATIC_REQUIRE(compare(1, 2) < 0);
    STATIC_REQUIRE(compare(2, 1) > 0);
    STATIC_REQUIRE(compare(1, 1L) == 0);
    STATIC_REQUIRE(compare(1L, 1) == 0);

    STATIC_REQUIRE(compare(Priority::Low, Priority::Low) == 0);
    STATIC_REQUIRE(compare(Priority::Low, Priority::High) < 0);
    STATIC_REQUIRE(compare(Priority::High, Priority::Low) > 0);

    STATIC_REQUIRE(compare(OrderedPoint{1, 2}, OrderedPoint{1, 2}) == 0);
    STATIC_REQUIRE(compare(OrderedPoint{1, 2}, OrderedPoint{1, 3}) < 0);
    STATIC_REQUIRE(compare(OrderedPoint{2, 0}, OrderedPoint{1, 9}) > 0);

    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<int, unsigned>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<unsigned, int>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<bool, int>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<char, int>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<int, double>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<signed char, signed char>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<unsigned char, unsigned char>);

    volatile int runtime_left_raw = 7;
    volatile int runtime_right_raw = 8;
    const int runtime_left = runtime_left_raw;
    const int runtime_right = runtime_right_raw;
    CHECK(compare(runtime_left, runtime_right) < 0);
    CHECK(compare(runtime_right, runtime_left) > 0);
    CHECK(compare(runtime_left, runtime_left) == 0);
    CHECK(noexcept(compare(runtime_left, runtime_right)));
}

TEST_CASE("compare implements bounded lexicographic sequential ordering", "[compare][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("invariant.CompareFunction.CompareSequentialLexicographic");
    TRACE_ID("invariant.CompareFunction.CompareShorterSequentialPrefix");
    TRACE_ID("invariant.CompareFunction.CompareStringCrossFamilyPlainCharCodes");
    TRACE_ID("invariant.CompareFunction.CompareCrossFamilySequentialElements");
    TRACE_ID("invariant.CompareFunction.CompareProducerLazyBounded");
    TRACE_ID("invariant.CompareFunction.CompareFiniteProducerExhaustion");
    TRACE_ID("invariant.CompareFunction.CompareCallbackProducerBoundedCalls");

    constexpr auto left = vector(1, 2, 3);
    constexpr auto right = vector(1, 2, 4);
    constexpr auto prefix = vector(1, 2);
    constexpr auto queued = queue(1, 2, 3);
    constexpr auto produced = range(1, 4);

    STATIC_REQUIRE(compare(left, left) == 0);
    STATIC_REQUIRE(compare(left, right) < 0);
    STATIC_REQUIRE(compare(right, left) > 0);
    STATIC_REQUIRE(compare(prefix, left) < 0);
    STATIC_REQUIRE(compare(left, prefix) > 0);
    STATIC_REQUIRE(compare(left, queued) == 0);
    STATIC_REQUIRE(compare(left, produced) == 0);
    STATIC_REQUIRE(compare(Vector<int, 3>{1, 2, 3}, Vector<long, 4>{1L, 2L, 4L}) < 0);

    STATIC_REQUIRE(compare(string("abc"), string("abc")) == 0);
    STATIC_REQUIRE(compare(string("abc"), string("abd")) < 0);
    STATIC_REQUIRE(compare(string("ab"), string("abc")) < 0);
    STATIC_REQUIRE(compare(string("abc"), Vector<char, 4>{'a', 'b', 'c'}) == 0);
    STATIC_REQUIRE(compare(Vector<char, 4>{'a', 'b', 'd'}, string("abc")) > 0);
    STATIC_REQUIRE(compare(string("abc"), Range<char>{'a', 'd', static_cast<char>(1)}) == 0);
    STATIC_REQUIRE(compare(string("x"), Vector<char, 1>{static_cast<char>(0x80)}) < 0);
    STATIC_REQUIRE(compare(Vector<char, 1>{static_cast<char>(0x80)}, string("x")) > 0);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<String<8>, Vector<int, 8>>);

    std::size_t calls = 0;
    const auto repeated = repeatedly([&calls]() noexcept {
        ++calls;
        return calls <= 3U ? 1 : 2;
    });
    CHECK(compare(repeated, repeat(3U, 1)) > 0);
    CHECK(calls == 3U);

    constexpr auto cap = CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE;
    STATIC_REQUIRE(compare(repeat(1), repeat(static_cast<std::size_t>(cap), 1)) == 0);
    STATIC_REQUIRE(compare(repeat(static_cast<std::size_t>(cap - 1U), 1), repeat(1)) < 0);

    volatile int runtime_value_raw = 2;
    const int runtime_value = runtime_value_raw;
    const auto runtime_left = vector(runtime_value, runtime_value + 1);
    const auto runtime_right = range(runtime_value, runtime_value + 3);
    CHECK(compare(runtime_left, runtime_right) < 0);

    const auto runtime_equal_left = vector(runtime_value, runtime_value + 1);
    const auto runtime_equal_right = queue(runtime_value, runtime_value + 1);
    CHECK(compare(runtime_equal_left, runtime_equal_right) == 0);
    CHECK(compare(runtime_equal_left, vector(runtime_value, runtime_value + 2)) < 0);
    CHECK(compare(vector(runtime_value + 1, runtime_value + 1), vector(runtime_value, runtime_value + 1)) > 0);
    CHECK(compare(Vector<int, 3>{runtime_value, runtime_value + 1},
                  Vector<long, 4>{static_cast<long>(runtime_value), static_cast<long>(runtime_value) + 2L}) < 0);
    CHECK(compare(Vector<int, 2>{runtime_value}, Vector<int, 3>{runtime_value, runtime_value + 1}) < 0);
}

TEST_CASE("compare rejects unsupported domain and MapEntry ordering", "[compare][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("invariant.CompareFunction.CompareRejectsMapSetMapEntry");
    TRACE_ID("invariant.CompareFunction.CompareVariantAlternatives");
    TRACE_ID("invariant.CompareFunction.CompareUnsupportedDomainRejected");
    TRACE_ID("invariant.CompareFunction.CompareOrderingLaws");

    STATIC_REQUIRE_FALSE((cljonic::concepts_detail::ComparePairAdmissible<Map<int, int, 4>, Map<int, int, 4>>));
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<Set<int, 4>, Set<int, 4>>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<MapEntry<int, int>, MapEntry<int, int>>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<double, double>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<std::span<const int>, std::span<const int>>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<std::optional<int>, std::optional<int>>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::ComparePairAdmissible<std::tuple<int>, std::tuple<int>>);
    STATIC_REQUIRE_FALSE(
        cljonic::concepts_detail::ComparePairAdmissible<std::variant<int, long>, std::variant<int, long>>);

    constexpr auto first = variant<int, long>(1);
    constexpr auto second = variant<int, long>(2L);
    STATIC_REQUIRE(cljonic::concepts_detail::ComparePairAdmissible<decltype(first), decltype(first)>);
    STATIC_REQUIRE(compare(first, second) < 0);
    STATIC_REQUIRE(compare(variant<int, long>(2L), variant<int, long>(1)) > 0);
}
