#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Interleave round-robins admitted sources", "[interleave][core]") {
    TRACE_ID("entity-fields.Interleave");
    TRACE_ID("invariant.Interleave.InterleaveFreeFunctionSupported");
    TRACE_ID("invariant.Interleave.MinimumArityIsZero");
    TRACE_ID("invariant.Interleave.MaximumArityIsVariable");
    TRACE_ID("invariant.Interleave.SourcesAreOwnedArguments");
    TRACE_ID("invariant.Interleave.SupportedSourcesAdmitted");
    TRACE_ID("invariant.Interleave.UnsupportedSourcesRejected");
    TRACE_ID("invariant.Interleave.RoundRobinOrder");
    TRACE_ID("invariant.Interleave.ShortestSourceTermination");
    TRACE_ID("invariant.Interleave.ZeroSourceEmptyProducer");
    TRACE_ID("invariant.Interleave.UnarySourcePreserved");
    TRACE_ID("invariant.Interleave.LosslessMixedTypePolicy");
    TRACE_ID("invariant.Interleave.SourceCopiesOwned");
    TRACE_ID("invariant.Interleave.NoHeapAllocation");
    TRACE_ID("invariant.Interleave.NoDynamicTraversalState");
    TRACE_ID("invariant.Interleave.NoRtti");
    TRACE_ID("invariant.Interleave.NoExceptions");
    TRACE_ID("invariant.Interleave.InputsArePreserved");

    using namespace cljonic;
    using namespace cljonic::core;

    constexpr auto empty = interleave();
    STATIC_REQUIRE(concepts::CljonicProducer<decltype(empty)>);
    STATIC_REQUIRE(count(empty) == 0);

    constexpr auto unary = interleave(vector(1, 2, 3));
    STATIC_REQUIRE(count(unary) == 3);
    STATIC_REQUIRE(equal(unary, vector(1, 2, 3)));

    constexpr auto binary = interleave(vector(1, 2, 3), vector(10, 20));
    STATIC_REQUIRE(count(binary) == 4);
    STATIC_REQUIRE(equal(binary, vector(1, 10, 2, 20)));
    auto binary_iterator = binary.begin();
    while (binary_iterator != binary.end()) {
        ++binary_iterator;
    }
    ++binary_iterator;
    CHECK(binary_iterator == binary.end());

    const auto saturated = interleave(repeat(7), repeat(7));
    CHECK(count(saturated) == CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE);

    constexpr Vector<int, 2> widening_first{1, 2};
    constexpr Vector<long, 2> widening_second{10L, 20L};
    constexpr auto widening = interleave(widening_first, widening_second);
    STATIC_REQUIRE(std::same_as<typename decltype(widening)::value_type, long>);
    constexpr Vector<long, 4> widening_expected{1L, 10L, 2L, 20L};
    STATIC_REQUIRE(equal(widening, widening_expected));

    constexpr auto producer = interleave(range(1, 4), repeat(2, 9));
    STATIC_REQUIRE(equal(producer, vector(1, 9, 2, 9)));

    const auto runtime_first = 7;
    const auto runtime_second = 8;
    const auto runtime = interleave(vector(runtime_first, runtime_second), repeat(1, 100));
    CHECK(count(runtime) == 2);
    CHECK(equal(runtime, vector(7, 100)));

    STATIC_REQUIRE(noexcept(interleave()));
    STATIC_REQUIRE(noexcept(interleave(vector(1, 2))));
}
