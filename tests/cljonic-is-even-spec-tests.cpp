#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsEven free function operations", "[is-even]") {
    using namespace cljonic::core;

    TRACE_ID("entity-fields.IsEven");
    TRACE_ID("invariant.IsEven.IsEvenAcceptsExactlyOneSupportedIntegralScalar");
    TRACE_ID("invariant.IsEven.IsEvenValue");
    TRACE_ID("invariant.IsEven.IsEvenRejectsUnsupportedDomains");
    TRACE_ID("invariant.IsEven.IsEvenResourceContract");

    STATIC_REQUIRE(is_even(0));
    STATIC_REQUIRE(is_even(-4));
    STATIC_REQUIRE(!is_even(3));
    STATIC_REQUIRE(is_even(4U));
    STATIC_REQUIRE(noexcept(is_even(2)));

    volatile int runtime_value = 6;
    REQUIRE(is_even(runtime_value));
    runtime_value = 5;
    REQUIRE(!is_even(runtime_value));
}
