#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsOdd free function operations", "[is-odd]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsOdd");
    TRACE_ID("invariant.IsOdd.IsOddAcceptsExactlyOneSupportedIntegralScalar");
    TRACE_ID("invariant.IsOdd.IsOddValue");
    TRACE_ID("invariant.IsOdd.IsOddRejectsUnsupportedDomains");
    TRACE_ID("invariant.IsOdd.IsOddResourceContract");

    STATIC_REQUIRE(is_odd(1));
    STATIC_REQUIRE(is_odd(-3));
    STATIC_REQUIRE(!is_odd(4));
    STATIC_REQUIRE(!is_odd(4U));
    STATIC_REQUIRE(noexcept(is_odd(1)));

    volatile int runtime_value = 7;
    REQUIRE(is_odd(runtime_value));
    runtime_value = 8;
    REQUIRE(!is_odd(runtime_value));
}
