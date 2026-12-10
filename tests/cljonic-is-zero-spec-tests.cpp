#include <catch2/catch_test_macros.hpp>

#include <cstddef>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsZero free function operations", "[is-zero]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsZero");
    TRACE_ID("invariant.IsZero.IsZeroAcceptsExactlyOneSupportedIntegralScalar");
    TRACE_ID("invariant.IsZero.IsZeroValue");
    TRACE_ID("invariant.IsZero.IsZeroRejectsUnsupportedDomains");
    TRACE_ID("invariant.IsZero.IsZeroResourceContract");

    STATIC_REQUIRE(is_zero(0));
    STATIC_REQUIRE(!is_zero(1));
    STATIC_REQUIRE(is_zero(0U));
    STATIC_REQUIRE(noexcept(is_zero(0)));

    volatile int runtime_value = 0;
    REQUIRE(is_zero(runtime_value));
    runtime_value = -1;
    REQUIRE(!is_zero(runtime_value));
}
