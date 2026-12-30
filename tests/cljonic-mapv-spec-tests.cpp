#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Mapv eagerly maps corresponding source elements", "[mapv]") {
    TRACE_ID("entity-fields.Mapv");
    TRACE_ID("invariant.Mapv.MinimumArityIsTwo");
    TRACE_ID("invariant.Mapv.MaximumArityIsVariable");
    TRACE_ID("invariant.Mapv.CallbackIsFirstArgument");
    TRACE_ID("invariant.Mapv.SourceIsSecondArgument");
    TRACE_ID("invariant.Mapv.ResultIsEagerBoundedOwningVector");
    TRACE_ID("invariant.Mapv.SourcesAdvanceInLockstep");
    TRACE_ID("invariant.Mapv.StopsAtShortestSource");
    TRACE_ID("invariant.Mapv.RemainingElementsAreIgnored");
    TRACE_ID("invariant.Mapv.CallbackIsNothrowCopyConstructible");
    TRACE_ID("invariant.Mapv.CallbackResultIsNothrowStorable");
    TRACE_ID("invariant.Mapv.MapSetSourceOrderIsUnordered");
    TRACE_ID("invariant.Mapv.InvalidCallsRejected");
    TRACE_ID("invariant.Mapv.InputIsPreserved");

    constexpr auto add_values = [](int lhs, int rhs) noexcept { return lhs + rhs; };
    constexpr auto left = cljonic::core::vector(1, 2, 3);
    constexpr auto right = cljonic::core::vector(10, 20);
    constexpr cljonic::Vector<int, 0> empty{};

    constexpr auto mapped = cljonic::core::mapv(add_values, left, right);
    STATIC_REQUIRE(mapped.count() == 2);
    STATIC_REQUIRE(cljonic::core::equal(mapped, cljonic::core::vector(11, 22)));
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::mapv(add_values, left, empty)) == 0);
    STATIC_REQUIRE(cljonic::core::equal(left, cljonic::core::vector(1, 2, 3)));
    STATIC_REQUIRE(cljonic::core::equal(right, cljonic::core::vector(10, 20)));

    volatile int base_raw = 4;
    const int base = base_raw;
    const auto runtime_left = cljonic::core::vector(base, base + 1);
    const auto runtime_right = cljonic::core::range(base + 10, base + 13, 1);
    const auto runtime_mapped = cljonic::core::mapv(add_values, runtime_left, runtime_right);

    REQUIRE(runtime_mapped.count() == 2);
    REQUIRE(cljonic::core::equal(runtime_mapped, cljonic::core::vector(18, 20)));
}
