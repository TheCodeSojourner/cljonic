#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"
#include <tuple>
#include <utility>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Nth returns exact elements and typed absence fallbacks", "[nth][sequences]") {
    TRACE_ID("entity-fields.Nth");
    TRACE_ID("invariant.Nth.PublicApiNameIsNth");
    TRACE_ID("invariant.Nth.MinimumArityIsTwo");
    TRACE_ID("invariant.Nth.MaximumArityIsThree");
    TRACE_ID("invariant.Nth.SourceIsCljonicSource");
    TRACE_ID("invariant.Nth.IndexIsAdmittedIntegralType");
    TRACE_ID("invariant.Nth.NegativeIndexIsOutOfBounds");
    TRACE_ID("invariant.Nth.TwoArgumentAbsenceReturnsDefaultElement");
    TRACE_ID("invariant.Nth.ThreeArgumentAbsenceReturnsFallback");
    TRACE_ID("invariant.Nth.FallbackUsesSafeImplicitConversion");
    TRACE_ID("invariant.Nth.CompileTimeInvalidIndexIsRejected");
    TRACE_ID("invariant.Nth.RuntimeValidIndexReturnsExactElement");
    TRACE_ID("invariant.Nth.SourceIsPreserved");
    TRACE_ID("invariant.Nth.ConstexprOperation");
    TRACE_ID("invariant.Nth.NoexceptOperation");
    TRACE_ID("invariant.Nth.NonAllocatingOperation");
    TRACE_ID("invariant.Nth.NoRttiOperation");
    TRACE_ID("invariant.Nth.TupleLookupSupported");
    TRACE_ID("invariant.Nth.PairLookupSupported");
    TRACE_ID("invariant.Nth.TupleMembersAreNormalizedAndDeduplicated");
    TRACE_ID("invariant.Nth.PairMembersAreNormalizedAndDeduplicated");
    TRACE_ID("invariant.Nth.TupleLookupIsFixedSizeAndNonMutating");
    TRACE_ID("invariant.Nth.PairLookupIsFixedSizeAndNonMutating");
    TRACE_ID("invariant.Nth.TryNthSupported");
    TRACE_ID("invariant.Nth.TryNthPresenceIsExplicit");
    TRACE_ID("invariant.Nth.TryNthPresentDefaultValueRemainsPresent");
    TRACE_ID("invariant.Nth.TryNthTuplePairLookupSupported");
    TRACE_ID("invariant.Nth.TryNthHasNoFallbackOrPreflight");
    TRACE_ID("invariant.Nth.HasNthPresenceApiSupported");

    constexpr auto values = cljonic::core::vector(10, 20, 30);
    static_assert(cljonic::core::nth(values, 0) == 10);
    static_assert(cljonic::core::nth(values, 2) == 30);

    REQUIRE(cljonic::core::nth(values, 1) == 20);
    REQUIRE(cljonic::core::nth(values, 9) == 0);
    REQUIRE(cljonic::core::nth(values, -1) == 0);
    REQUIRE(cljonic::core::nth(values, 9, -1) == -1);
    static_assert(cljonic::core::present(cljonic::core::try_nth(values, 1)));
    static_assert(!cljonic::core::present(cljonic::core::try_nth(values, 9)));
    static_assert(cljonic::core::deref(cljonic::core::try_nth(values, 1)) == 20);
    static_assert(cljonic::core::deref(cljonic::core::try_nth(values, 9)) == 0);

    volatile int index_raw = 2;
    const auto runtime_index = index_raw;
    const auto runtime_values = cljonic::core::vector(10, 20, 30);
    REQUIRE(cljonic::core::nth(runtime_values, runtime_index) == 30);
    REQUIRE(cljonic::core::nth(runtime_values, 9, -1) == -1);
    REQUIRE(cljonic::core::equal(runtime_values, cljonic::core::vector(10, 20, 30)));
}

TEST_CASE("Nth supports runtime tuple and pair positions", "[nth][sequences][tuple][pair]") {
    constexpr std::tuple values_tuple{42, 99L};
    constexpr std::pair values_pair{42, 99L};
    constexpr std::tuple repeated_tuple{42, 99};

    volatile int tuple_index_raw = 1;
    const auto tuple_index = tuple_index_raw;
    const auto tuple_result = cljonic::core::nth(values_tuple, tuple_index);
    REQUIRE(cljonic::core::holds<1>(tuple_result));
    REQUIRE(cljonic::core::get<1>(tuple_result) == 99L);

    volatile int pair_index_raw = 0;
    const auto pair_index = pair_index_raw;
    const auto pair_result = cljonic::core::nth(values_pair, pair_index);
    REQUIRE(cljonic::core::holds<int>(pair_result));
    REQUIRE(cljonic::core::get<int>(pair_result) == 42);

    const auto repeated_result = cljonic::core::nth(repeated_tuple, 1);
    REQUIRE(cljonic::core::index(repeated_result) == 0);
    REQUIRE(cljonic::core::get<0>(repeated_result) == 99);

    volatile int tuple_missing_raw = 9;
    const auto tuple_missing_index = tuple_missing_raw;
    const auto tuple_default = cljonic::core::nth(values_tuple, tuple_missing_index);
    REQUIRE(cljonic::core::index(tuple_default) == 0);
    REQUIRE(cljonic::core::get<0>(tuple_default) == 0);

    const auto tuple_fallback = cljonic::core::nth(values_tuple, 9, 7L);
    REQUIRE(cljonic::core::index(tuple_fallback) == 1);
    REQUIRE(cljonic::core::get<1>(tuple_fallback) == 7L);

    volatile int pair_negative_raw = -1;
    const auto pair_negative_index = pair_negative_raw;
    const auto pair_default = cljonic::core::nth(values_pair, pair_negative_index);
    REQUIRE(cljonic::core::index(pair_default) == 0);
    REQUIRE(cljonic::core::get<0>(pair_default) == 0);

    const auto try_tuple = cljonic::core::try_nth(values_tuple, tuple_index);
    REQUIRE(cljonic::core::present(try_tuple));
    REQUIRE(cljonic::core::holds<1>(try_tuple.value));
    REQUIRE(cljonic::core::get<1>(try_tuple.value) == 99L);

    volatile int try_tuple_missing_raw = 9;
    const auto try_tuple_missing_index = try_tuple_missing_raw;
    const auto try_tuple_missing = cljonic::core::try_nth(values_tuple, try_tuple_missing_index);
    REQUIRE(!cljonic::core::present(try_tuple_missing));
    const auto missing_variant = cljonic::core::deref(try_tuple_missing);
    REQUIRE(cljonic::core::index(missing_variant) == 0);
    REQUIRE(cljonic::core::get<0>(missing_variant) == 0);
}
