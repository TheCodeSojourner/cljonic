#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("greater implements unary, binary, and variadic boolean ordering", "[greater][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.GreaterFunction");
    TRACE_ID("invariant.GreaterFunction.GreaterAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.GreaterFunction.GreaterUnaryTrue");
    TRACE_ID("invariant.GreaterFunction.GreaterBinaryStrictRelation");
    TRACE_ID("invariant.GreaterFunction.GreaterVariadicAdjacency");
    TRACE_ID("invariant.GreaterFunction.GreaterUsesCompareDomain");
    TRACE_ID("invariant.GreaterFunction.GreaterBoolResourceContract");

    STATIC_REQUIRE(greater(3));
    STATIC_REQUIRE(greater(3, 2));
    STATIC_REQUIRE(greater(3, 2, 1));
    STATIC_REQUIRE_FALSE(greater(1, 2));
    STATIC_REQUIRE(greater(vector(3, 2, 1), vector(2, 1, 0)));
    STATIC_REQUIRE(greater(range(3, 0, -1), vector(2, 1, 0)));

    volatile int runtime_raw = 3;
    const int runtime_value = runtime_raw;
    CHECK(greater(runtime_value, 2, 1));
    CHECK_FALSE(greater(runtime_value, 4));
    CHECK(noexcept(greater(runtime_value, 2)));
}
