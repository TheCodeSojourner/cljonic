#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsNegative free function operations", "[is-negative]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsNegative");
    TRACE_ID("invariant.IsNegative.IsNegativeAcceptsExactlyOneSupportedIntegralScalar");
    TRACE_ID("invariant.IsNegative.IsNegativeValue");
    TRACE_ID("invariant.IsNegative.IsNegativeRejectsUnsupportedDomains");
    TRACE_ID("invariant.IsNegative.IsNegativeResourceContract");

    STATIC_REQUIRE(is_negative(-1));
    STATIC_REQUIRE(!is_negative(0));
    STATIC_REQUIRE(!is_negative(1));
    STATIC_REQUIRE(!is_negative(1U));
    STATIC_REQUIRE(noexcept(is_negative(-1)));

    volatile int runtime_value = -2;
    REQUIRE(is_negative(runtime_value));
    runtime_value = 1;
    REQUIRE(!is_negative(runtime_value));
}
