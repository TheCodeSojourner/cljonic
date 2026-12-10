#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>
#include <cstddef>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("max implements unary, binary, and variadic integral selection", "[max][core]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MaxFunction");
    TRACE_ID("invariant.MaxFunction.MaxAcceptsUnaryBinaryAndVariadic");
    TRACE_ID("invariant.MaxFunction.MaxUnaryIdentity");
    TRACE_ID("invariant.MaxFunction.MaxGreatestCommonTypeSelection");
    TRACE_ID("invariant.MaxFunction.MaxRejectsUnsupportedDomains");
    TRACE_ID("invariant.MaxFunction.MaxResourceContract");

    STATIC_REQUIRE(max(7) == 7);
    STATIC_REQUIRE(max(7, 3) == 7);
    STATIC_REQUIRE(max(5, 1, 4) == 5);
    STATIC_REQUIRE(max(1, 1L, 2) == 2L);
    STATIC_REQUIRE(max(1, 1, 1) == 1);
    STATIC_REQUIRE(noexcept(max(1, 2)));

    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    CHECK(max(runtime_value) == 6);
    CHECK(max(runtime_value, 2, 8) == 8);
}
