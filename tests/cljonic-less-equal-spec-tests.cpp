#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("less_equal implements unary, binary, and variadic boolean ordering", "[less-equal][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.LessEqualFunction");
    TRACE_ID("invariant.LessEqualFunction.LessEqualAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.LessEqualFunction.LessEqualUnaryTrue");
    TRACE_ID("invariant.LessEqualFunction.LessEqualBinaryRelation");
    TRACE_ID("invariant.LessEqualFunction.LessEqualVariadicAdjacency");
    TRACE_ID("invariant.LessEqualFunction.LessEqualUsesCompareDomain");
    TRACE_ID("invariant.LessEqualFunction.LessEqualBoolResourceContract");

    STATIC_REQUIRE(less_equal(1));
    STATIC_REQUIRE(less_equal(1, 1));
    STATIC_REQUIRE(less_equal(1, 1, 2));
    STATIC_REQUIRE_FALSE(less_equal(3, 2));
    STATIC_REQUIRE(less_equal(vector(1, 2), vector(1, 2)));
    STATIC_REQUIRE(less_equal(string("ab"), string("ba")));

    volatile int runtime_raw = 1;
    const int runtime_value = runtime_raw;
    CHECK(less_equal(runtime_value, runtime_value, 2));
    CHECK_FALSE(less_equal(runtime_value, 0));
    CHECK(noexcept(less_equal(runtime_value, runtime_value)));
}
