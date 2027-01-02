#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("min_key implements unary, binary, and variadic key selection", "[min-key][core]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MinKeyFunction");
    TRACE_ID("invariant.MinKeyFunction.MinKeyAcceptsCandidates");
    TRACE_ID("invariant.MinKeyFunction.MinKeyUnaryIdentity");
    TRACE_ID("invariant.MinKeyFunction.MinKeyLeastKeySelection");
    TRACE_ID("invariant.MinKeyFunction.MinKeyRejectsUnsupportedDomains");
    TRACE_ID("invariant.MinKeyFunction.MinKeyResourceContract");

    STATIC_REQUIRE(equal(min_key([](const int value) noexcept { return value; }, 7), 7));
    STATIC_REQUIRE(equal(min_key([](const int value) noexcept { return rem(value, 5); }, 4, 9), 9));
    STATIC_REQUIRE(equal(min_key([](const int value) noexcept { return value; }, 4, 9), 4));
    STATIC_REQUIRE(equal(min_key([](const int value) noexcept { return rem(value, 2); }, 3, 1, 5), 5));
    STATIC_REQUIRE(noexcept(min_key([](const int value) noexcept { return value; }, 1, 2)));

    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    CHECK(equal(min_key([](const int value) noexcept { return mult(value, 2); }, runtime_value, 4), 4));
    CHECK(equal(min_key([](const int value) noexcept { return rem(value, 5); }, 4, 9), 9));
    CHECK(equal(min_key([](const int value) noexcept { return value; }, runtime_value, 9), 6));
}
