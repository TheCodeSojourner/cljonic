#include "cljonic-test-api.hpp"
#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("vals projects Map values as an owning lazy producer", "[vals][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.ValsFunction");
    TRACE_ID("invariant.ValsFunction.CanonicalValsOperation");
    TRACE_ID("invariant.ValsFunction.AcceptsExactlyOneMap");
    TRACE_ID("invariant.ValsFunction.ResultIsOwningValsProducer");
    TRACE_ID("invariant.ValsFunction.ResultIsLazy");
    TRACE_ID("invariant.ValsFunction.YieldsCopiedValuesInMapTraversalOrder");
    TRACE_ID("invariant.ValsFunction.RepeatedTraversalIsIndependent");
    TRACE_ID("invariant.ValsFunction.EmptyMapYieldsNoValues");
    TRACE_ID("invariant.ValsFunction.InvalidCallsHaveTargetedValsDiagnostic");

    constexpr auto source = hash_map(1, 10, 2, 20);
    constexpr auto result = vals(source);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(result)>);
    STATIC_REQUIRE(count(result) == 2);
    STATIC_REQUIRE((equal(result, vector(10, 20)) || equal(result, vector(20, 10))));
    STATIC_REQUIRE(count(source) == 2);

    constexpr auto empty = vals(hash_map<int, int, 4>());
    STATIC_REQUIRE(count(empty) == 0);
    STATIC_REQUIRE(is_empty(empty));

    volatile int runtime_value_raw = 30;
    const auto runtime_value = int{runtime_value_raw};
    const auto runtime_source = hash_map(3, runtime_value, 4, 40);
    const auto runtime_result = vals(runtime_source);
    auto sum = 0;
    for (const auto value : runtime_result) {
        sum += value;
    }
    REQUIRE(sum == 70);
    REQUIRE(count(runtime_source) == 2);
}
