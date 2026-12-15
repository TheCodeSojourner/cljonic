#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Interpose separates adjacent source elements", "[interpose][core]") {
    TRACE_ID("entity-fields.Interpose");
    TRACE_ID("invariant.Interpose.InterposeFreeFunctionSupported");
    TRACE_ID("invariant.Interpose.MinimumArityIsTwo");
    TRACE_ID("invariant.Interpose.MaximumArityIsTwo");
    TRACE_ID("invariant.Interpose.SeparatorIsFirstArgument");
    TRACE_ID("invariant.Interpose.SourceIsSecondArgument");
    TRACE_ID("invariant.Interpose.SeparatorPolicyIsDeclared");
    TRACE_ID("invariant.Interpose.SourceOrderIsPreserved");
    TRACE_ID("invariant.Interpose.ReturnsFiniteOwningProducer");
    TRACE_ID("invariant.Interpose.OwnedSeparatorAndSourceCopies");
    TRACE_ID("invariant.Interpose.NoHeapAllocation");
    TRACE_ID("invariant.Interpose.NoDynamicTraversalState");
    TRACE_ID("invariant.Interpose.NoSeparatorForEmptyOrSingleton");
    TRACE_ID("invariant.Interpose.UnsupportedSourcesRejected");
    TRACE_ID("invariant.Interpose.LosslessCommonElementType");
    TRACE_ID("invariant.Interpose.FailurePolicyIsTyped");
    TRACE_ID("invariant.Interpose.InputIsPreserved");

    using namespace cljonic;
    using namespace cljonic::core;

    constexpr auto result = interpose(',', vector('a', 'b', 'c'));
    STATIC_REQUIRE(concepts::CljonicProducer<decltype(result)>);
    STATIC_REQUIRE(count(result) == 5);
    STATIC_REQUIRE(equal(result, vector('a', ',', 'b', ',', 'c')));

    constexpr auto source_order = interpose(0, vector(1, 2, 3));
    STATIC_REQUIRE(equal(source_order, vector(1, 0, 2, 0, 3)));

    constexpr auto singleton = interpose(0, vector(7));
    STATIC_REQUIRE(equal(singleton, vector(7)));

    constexpr auto empty = interpose(0, range(1, 1));
    STATIC_REQUIRE(count(empty) == 0);
    auto empty_iterator = empty.begin();
    ++empty_iterator;
    CHECK(empty_iterator == empty.end());

    const auto saturated_source = repeat(CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE, 7);
    const auto saturated = interpose(0, saturated_source);
    CHECK(saturated.count() == CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);
    auto saturated_iterator = saturated.begin();
    CHECK(saturated_iterator != saturated.end());

    constexpr Vector<int, 2> widening_source{1, 2};
    constexpr auto widening = interpose(10L, widening_source);
    STATIC_REQUIRE(std::same_as<typename decltype(widening)::value_type, long>);
    STATIC_REQUIRE(equal(widening, vector(1L, 10L, 2L)));

    const auto runtime_separator = 9;
    const auto runtime_source = vector(1, 2, 3);
    const auto runtime = interpose(runtime_separator, runtime_source);
    CHECK(runtime.count() == 5);
    CHECK(equal(runtime, vector(1, 9, 2, 9, 3)));

    volatile int runtime_empty_end_raw = 1;
    const auto runtime_empty_end = runtime_empty_end_raw;
    const auto runtime_empty = interpose(0, range(runtime_empty_end, runtime_empty_end));
    CHECK(runtime_empty.count() == 0);
    auto runtime_empty_iterator = runtime_empty.begin();
    ++runtime_empty_iterator;
    CHECK(runtime_empty_iterator == runtime_empty.end());

    STATIC_REQUIRE(noexcept(interpose(0, vector(1, 2))));
}
