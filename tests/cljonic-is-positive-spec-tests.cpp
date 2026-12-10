#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsPositive free function operations", "[is-positive]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsPositive");
    TRACE_ID("invariant.IsPositive.IsPositiveAcceptsExactlyOneSupportedIntegralScalar");
    TRACE_ID("invariant.IsPositive.IsPositiveValue");
    TRACE_ID("invariant.IsPositive.IsPositiveRejectsUnsupportedDomains");
    TRACE_ID("invariant.IsPositive.IsPositiveResourceContract");

    STATIC_REQUIRE(is_positive(1));
    STATIC_REQUIRE(!is_positive(0));
    STATIC_REQUIRE(!is_positive(-1));
    STATIC_REQUIRE(is_positive(1U));
    STATIC_REQUIRE(noexcept(is_positive(1)));

    volatile int runtime_value = 2;
    REQUIRE(is_positive(runtime_value));
    runtime_value = 0;
    REQUIRE(!is_positive(runtime_value));
}
