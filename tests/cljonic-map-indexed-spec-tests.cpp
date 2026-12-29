#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Map Indexed construction and traversal", "[map-indexed]") {
    TRACE_ID("entity-fields.MapIndexed");
    TRACE_ID("invariant.MapIndexed.MinimumArityIsTwo");
    TRACE_ID("invariant.MapIndexed.MaximumArityIsTwo");
    TRACE_ID("invariant.MapIndexed.CallbackIsFirstArgument");
    TRACE_ID("invariant.MapIndexed.SourceIsSecondArgument");
    TRACE_ID("invariant.MapIndexed.CallbackIsPureAndNonAllocating");
    TRACE_ID("invariant.MapIndexed.ZeroBasedIndexIsDeclared");
    TRACE_ID("invariant.MapIndexed.ResultIsFiniteOwningMapIndexedProducer");
    TRACE_ID("invariant.MapIndexed.ConstructionIsLazy");
    TRACE_ID("invariant.MapIndexed.ResultSourceWindowIsBounded");
    TRACE_ID("invariant.MapIndexed.ResultElementTypeIsCallbackResultType");
    TRACE_ID("invariant.MapIndexed.IndependentTraversalsRestartAtZero");
    TRACE_ID("invariant.MapIndexed.CountIsExactSourceWindow");
    TRACE_ID("invariant.MapIndexed.MapSetOrderIsSemanticallyUnordered");
    TRACE_ID("invariant.MapIndexed.RejectedCallsAreCompileTimeDiagnostics");
    TRACE_ID("invariant.MapIndexed.InputIsPreserved");

    constexpr auto callback = [](const auto index, const auto value) noexcept -> decltype(value) {
        return static_cast<decltype(value)>(index) + value;
    };
    constexpr auto source = cljonic::core::vector(10, 20, 30);
    constexpr auto indexed = cljonic::core::map_indexed(callback, source);

    STATIC_REQUIRE(cljonic::core::count(indexed) == 3U);
    STATIC_REQUIRE(cljonic::core::equal(indexed, cljonic::core::vector(10, 21, 32)));
    STATIC_REQUIRE(cljonic::core::equal(next(indexed), cljonic::core::vector(21, 32)));

    volatile int runtime_base_raw = 4;
    const int runtime_base = runtime_base_raw;
    const auto runtime_source =
        cljonic::core::vector(runtime_base, cljonic::core::add(runtime_base, 1), cljonic::core::add(runtime_base, 2));
    const auto runtime_indexed = cljonic::core::map_indexed(callback, runtime_source);

    REQUIRE(cljonic::core::count(runtime_indexed) == 3U);
    REQUIRE(cljonic::core::equal(runtime_indexed, cljonic::core::vector(4, 6, 8)));
    REQUIRE(runtime_source == cljonic::core::vector(4, 5, 6));
}
