#include "cljonic-test-api.hpp"
#include <array>
#include <catch2/catch_test_macros.hpp>
#include <span>
#include <vector>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {

struct Pixel {
    int x;
    int y;

    [[nodiscard]] constexpr auto operator==(const Pixel& other) const noexcept -> bool {
        return x == other.x && y == other.y;
    }
};

struct ThrowingPixel {
    int x;
    [[nodiscard]] auto operator==(const ThrowingPixel& other) const -> bool {
        return x == other.x;
    }
};

} // namespace

TEST_CASE("is_distinct implements unary, binary, and all-pair variadic distinctness", "[is-distinct][core]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsDistinctFunction");
    TRACE_ID("invariant.IsDistinctFunction.CanonicalNamedDistinctnessOperation");
    TRACE_ID("invariant.IsDistinctFunction.AtLeastOneArgumentRequired");
    TRACE_ID("invariant.IsDistinctFunction.UnaryFormReturnsTrue");
    TRACE_ID("invariant.IsDistinctFunction.BinaryFormNegatesEqualWhenPairIsCompatible");
    TRACE_ID("invariant.IsDistinctFunction.VariadicFormChecksEveryPairIncludingNonadjacentPairs");
    TRACE_ID("invariant.IsDistinctFunction.VariadicEvaluationLeftToRightShortCircuit");
    TRACE_ID("invariant.IsDistinctFunction.EveryArgumentIndividuallyCompileTimeGated");
    TRACE_ID("invariant.IsDistinctFunction.HeterogeneousAdmittedTypesAllowed");
    TRACE_ID("invariant.IsDistinctFunction.IncompatibleOrCrossFamilyPairsAreDistinct");
    TRACE_ID("invariant.IsDistinctFunction.ReusableEqualFamilyAndSafeConversionRules");
    TRACE_ID("invariant.IsDistinctFunction.OpaqueUserTypeEqualityIsAuthorResponsibility");
    TRACE_ID("invariant.IsDistinctFunction.UnsupportedThrowingOrFloatOperandsRejected");
    TRACE_ID("invariant.IsDistinctFunction.ConstexprNoexceptNonmutatingNonallocating");

    STATIC_REQUIRE(is_distinct(1));
    STATIC_REQUIRE(is_distinct(Pixel{1, 2}));
    STATIC_REQUIRE(!is_distinct(1, 1));
    STATIC_REQUIRE(is_distinct(1, 2));
    STATIC_REQUIRE(!is_distinct(1, 1L));
    STATIC_REQUIRE(is_distinct(1, 2L));
    STATIC_REQUIRE(is_distinct(1, cljonic::Vector<int, 2>{1}));
    STATIC_REQUIRE(is_distinct(cljonic::Vector<int, 2>{1, 2}, cljonic::Queue<int, 2>{1, 3}));
    STATIC_REQUIRE(!is_distinct(cljonic::Vector<int, 2>{1, 2}, cljonic::Queue<int, 2>{1, 2}));

    STATIC_REQUIRE(is_distinct(1, 2, 3));
    STATIC_REQUIRE(!is_distinct(1, 1, 2));
    STATIC_REQUIRE(!is_distinct(1, 2, 1));
    STATIC_REQUIRE(!is_distinct(1, 1L, 2));
    STATIC_REQUIRE(is_distinct(1, cljonic::Vector<int, 2>{1}, 2));
    STATIC_REQUIRE(
        !is_distinct(cljonic::Vector<int, 2>{1, 2}, cljonic::Range<int>{1, 3, 1}, cljonic::Queue<int, 2>{1, 2}));

    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::IsDistinctDomainValue<double>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::IsDistinctDomainValue<std::vector<int>>);
    STATIC_REQUIRE_FALSE(cljonic::concepts_detail::IsDistinctDomainValue<ThrowingPixel>);

    const auto first = 1;
    const auto second = 2;
    const auto runtime_vector = cljonic::core::vector(first, second);
    CHECK(is_distinct(first));
    CHECK(!is_distinct(first, first));
    CHECK(is_distinct(first, second));
    CHECK(!is_distinct(first, first, second));
    CHECK(!is_distinct(first, second, first));
    CHECK(is_distinct(first, runtime_vector));
    CHECK(is_distinct(first, second, 3L));
}
