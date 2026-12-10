#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("less implements unary, binary, and variadic boolean ordering", "[less][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.LessFunction");
    TRACE_ID("invariant.LessFunction.LessAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.LessFunction.LessUnaryTrue");
    TRACE_ID("invariant.LessFunction.LessBinaryStrictRelation");
    TRACE_ID("invariant.LessFunction.LessVariadicAdjacency");
    TRACE_ID("invariant.LessFunction.LessUsesCompareDomain");
    TRACE_ID("invariant.LessFunction.LessBoolResourceContract");

    STATIC_REQUIRE(less(1));
    STATIC_REQUIRE(less(1, 2));
    STATIC_REQUIRE(less(1, 2, 3));
    STATIC_REQUIRE_FALSE(less(3, 2));
    STATIC_REQUIRE(less(vector(1, 2, 3), vector(2, 3, 4)));
    STATIC_REQUIRE(less(range(1, 4), vector(2, 3, 4)));

    volatile int runtime_raw = 1;
    const int runtime_value = runtime_raw;
    CHECK(less(runtime_value, 2, 3));
    CHECK_FALSE(less(runtime_value, 0));
    CHECK(noexcept(less(runtime_value, 2)));
}
