#include "cljonic-test-api.hpp"
#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("merge conjoins Maps from left to right", "[merge][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MergeFunction");
    TRACE_ID("invariant.MergeFunction.CanonicalMergeOperation");
    TRACE_ID("invariant.MergeFunction.AcceptsOneOrMoreMaps");
    TRACE_ID("invariant.MergeFunction.AcceptsTypedEmptyMapForm");
    TRACE_ID("invariant.MergeFunction.ResultIsOwningBoundedMap");
    TRACE_ID("invariant.MergeFunction.LeftToRightMappingApplies");
    TRACE_ID("invariant.MergeFunction.LaterDuplicateKeyWins");
    TRACE_ID("invariant.MergeFunction.InputMapsRemainUnchanged");
    TRACE_ID("invariant.MergeFunction.SumCapacityOrExplicitCapacityApplies");
    TRACE_ID("invariant.MergeFunction.InvalidCallsHaveTargetedMergeDiagnostic");

    constexpr auto first = hash_map(1, 10, 2, 20);
    constexpr auto second = hash_map(2, 200, 3, 30);
    constexpr auto result = merge(first, second);

    STATIC_REQUIRE(result(1) == 10);
    STATIC_REQUIRE(result(2) == 200);
    STATIC_REQUIRE(result(3) == 30);
    STATIC_REQUIRE(count(result) == 3);
    STATIC_REQUIRE(count(first) == 2);
    STATIC_REQUIRE(count(second) == 2);

    constexpr auto sole = merge(first);
    STATIC_REQUIRE(count(sole) == 2);
    STATIC_REQUIRE(sole(1) == 10);
    STATIC_REQUIRE(sole(2) == 20);

    constexpr auto empty = merge<int, int, 4>();
    STATIC_REQUIRE(is_empty(empty));
    STATIC_REQUIRE(count(empty) == 0);

    constexpr auto reserved = merge<int, int, 8>(first);
    STATIC_REQUIRE(count(reserved) == 2);
    STATIC_REQUIRE(reserved(1) == 10);
}
