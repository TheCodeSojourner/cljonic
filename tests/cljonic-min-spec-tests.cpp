#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>
#include <cstddef>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("min implements unary, binary, and variadic integral selection", "[min][core]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MinFunction");
    TRACE_ID("invariant.MinFunction.MinAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.MinFunction.MinUnaryIdentity");
    TRACE_ID("invariant.MinFunction.MinLeastCommonTypeSelection");
    TRACE_ID("invariant.MinFunction.MinRejectsUnsupportedDomains");
    TRACE_ID("invariant.MinFunction.MinResourceContract");

    STATIC_REQUIRE(min(7) == 7);
    STATIC_REQUIRE(min(7, 3) == 3);
    STATIC_REQUIRE(min(5, 1, 4) == 1);
    STATIC_REQUIRE(min(1, 1L, 2) == 1L);
    STATIC_REQUIRE(min(1, 1, 1) == 1);
    STATIC_REQUIRE(noexcept(min(1, 2)));

    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    CHECK(min(runtime_value) == 6);
    CHECK(min(runtime_value, 2, 5) == 2);
}
