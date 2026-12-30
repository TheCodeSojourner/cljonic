#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("max_key implements unary, binary, and variadic key selection", "[max-key][core]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MaxKeyFunction");
    TRACE_ID("invariant.MaxKeyFunction.MaxKeyAcceptsCandidates");
    TRACE_ID("invariant.MaxKeyFunction.MaxKeyUnaryIdentity");
    TRACE_ID("invariant.MaxKeyFunction.MaxKeyGreatestKeySelection");
    TRACE_ID("invariant.MaxKeyFunction.MaxKeyRejectsUnsupportedDomains");
    TRACE_ID("invariant.MaxKeyFunction.MaxKeyResourceContract");

    STATIC_REQUIRE(equal(max_key([](const int value) noexcept { return value; }, 7), 7));
    STATIC_REQUIRE(equal(max_key([](const int value) noexcept { return rem(value, 5); }, 4, 9), 9));
    STATIC_REQUIRE(equal(max_key([](const int value) noexcept { return rem(value, 2); }, 3, 1, 5), 5));
    STATIC_REQUIRE(noexcept(max_key([](const int value) noexcept { return value; }, 1, 2)));

    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    CHECK(equal(max_key([](const int value) noexcept { return mult(value, 2); }, runtime_value, 4), 6));
    CHECK(equal(max_key([](const int value) noexcept { return rem(value, 5); }, 4, 9), 9));
}
