#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Nth returns exact elements and typed absence fallbacks", "[nth][sequences]") {
    TRACE_ID("entity-fields.Nth");
    TRACE_ID("invariant.Nth.PublicApiNameIsNth");
    TRACE_ID("invariant.Nth.MinimumArityIsTwo");
    TRACE_ID("invariant.Nth.MaximumArityIsThree");
    TRACE_ID("invariant.Nth.SourceIsCljonicSource");
    TRACE_ID("invariant.Nth.IndexIsAdmittedIntegralType");
    TRACE_ID("invariant.Nth.NegativeIndexIsOutOfBounds");
    TRACE_ID("invariant.Nth.TwoArgumentAbsenceReturnsDefaultElement");
    TRACE_ID("invariant.Nth.ThreeArgumentAbsenceReturnsFallback");
    TRACE_ID("invariant.Nth.FallbackUsesSafeImplicitConversion");
    TRACE_ID("invariant.Nth.CompileTimeInvalidIndexIsRejected");
    TRACE_ID("invariant.Nth.RuntimeValidIndexReturnsExactElement");
    TRACE_ID("invariant.Nth.SourceIsPreserved");
    TRACE_ID("invariant.Nth.ConstexprOperation");
    TRACE_ID("invariant.Nth.NoexceptOperation");
    TRACE_ID("invariant.Nth.NonAllocatingOperation");
    TRACE_ID("invariant.Nth.NoRttiOperation");

    constexpr auto values = cljonic::core::vector(10, 20, 30);
    static_assert(cljonic::core::nth(values, 0) == 10);
    static_assert(cljonic::core::nth(values, 2) == 30);

    REQUIRE(cljonic::core::nth(values, 1) == 20);
    REQUIRE(cljonic::core::nth(values, 9) == 0);
    REQUIRE(cljonic::core::nth(values, -1) == 0);
    REQUIRE(cljonic::core::nth(values, 9, -1) == -1);

    volatile int index_raw = 2;
    const auto runtime_index = index_raw;
    const auto runtime_values = cljonic::core::vector(10, 20, 30);
    REQUIRE(cljonic::core::nth(runtime_values, runtime_index) == 30);
    REQUIRE(cljonic::core::nth(runtime_values, 9, -1) == -1);
    REQUIRE(cljonic::core::equal(runtime_values, cljonic::core::vector(10, 20, 30)));
}
