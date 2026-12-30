#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Concat sequentially traverses admitted sources", "[concat][core]") {
    TRACE_ID("entity-fields.Concat");
    TRACE_ID("invariant.Concat.ConcatFreeFunctionSupported");
    TRACE_ID("invariant.Concat.MinimumArityIsZero");
    TRACE_ID("invariant.Concat.MaximumArityIsVariable");
    TRACE_ID("invariant.Concat.SourcesAreOwnedArguments");
    TRACE_ID("invariant.Concat.SupportedSourcesAdmitted");
    TRACE_ID("invariant.Concat.UnsupportedSourcesRejected");
    TRACE_ID("invariant.Concat.ArgumentOrderTraversal");
    TRACE_ID("invariant.Concat.SourceExhaustionBeforeNext");
    TRACE_ID("invariant.Concat.ZeroSourceEmptyProducer");
    TRACE_ID("invariant.Concat.UnarySourcePreserved");
    TRACE_ID("invariant.Concat.LosslessMixedTypePolicy");
    TRACE_ID("invariant.Concat.SourceCopiesOwned");
    TRACE_ID("invariant.Concat.NoHeapAllocation");
    TRACE_ID("invariant.Concat.NoDynamicTraversalState");
    TRACE_ID("invariant.Concat.NoRtti");
    TRACE_ID("invariant.Concat.NoExceptions");
    TRACE_ID("invariant.Concat.InputsArePreserved");

    using namespace cljonic;
    using namespace cljonic::core;

    constexpr auto empty = concat();
    STATIC_REQUIRE(concepts::CljonicProducer<decltype(empty)>);
    STATIC_REQUIRE(count(empty) == 0U);
    STATIC_REQUIRE(is_empty(empty));

    constexpr auto unary = concat(vector(1, 2, 3));
    STATIC_REQUIRE(count(unary) == 3U);
    STATIC_REQUIRE(equal(unary, vector(1, 2, 3)));

    constexpr auto binary = concat(vector(1, 2), range(10, 13));
    STATIC_REQUIRE(count(binary) == 5U);
    STATIC_REQUIRE(equal(binary, vector(1, 2, 10, 11, 12)));
    auto binary_iterator = binary.begin();
    while (binary_iterator != binary.end()) {
        ++binary_iterator;
    }
    ++binary_iterator;
    CHECK(binary_iterator == binary.end());

    constexpr Vector<int, 2> first{1, 2};
    constexpr Vector<long, 2> second{10L, 20L};
    constexpr auto widening = concat(first, second);
    STATIC_REQUIRE(std::same_as<typename decltype(widening)::value_type, long>);
    STATIC_REQUIRE(equal(widening, vector(1L, 2L, 10L, 20L)));

    constexpr auto producer = concat(repeat(2, 7), range(1, 3));
    STATIC_REQUIRE(equal(producer, vector(7, 7, 1, 2)));

    const auto runtime_first = 7;
    const auto runtime_second = 8;
    const auto runtime = concat(vector(runtime_first, runtime_second), vector(9));
    CHECK(count(runtime) == 3U);
    CHECK(equal(runtime, vector(7, 8, 9)));

    STATIC_REQUIRE(noexcept(concat()));
    STATIC_REQUIRE(noexcept(concat(vector(1, 2))));
}
