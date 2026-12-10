#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("greater_equal implements unary, binary, and variadic boolean ordering", "[greater-equal][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.GreaterEqualFunction");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualUnaryTrue");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualBinaryRelation");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualVariadicAdjacency");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualUsesCompareDomain");
    TRACE_ID("invariant.GreaterEqualFunction.GreaterEqualBoolResourceContract");

    STATIC_REQUIRE(greater_equal(3));
    STATIC_REQUIRE(greater_equal(3, 3));
    STATIC_REQUIRE(greater_equal(3, 2, 2));
    STATIC_REQUIRE_FALSE(greater_equal(1, 2));
    STATIC_REQUIRE(greater_equal(vector(3, 2), vector(3, 2)));
    STATIC_REQUIRE(greater_equal(string("ba"), string("ab")));

    volatile int runtime_raw = 3;
    const int runtime_value = runtime_raw;
    CHECK(greater_equal(runtime_value, runtime_value, 1));
    CHECK_FALSE(greater_equal(runtime_value, 4));
    CHECK(noexcept(greater_equal(runtime_value, runtime_value)));
}
