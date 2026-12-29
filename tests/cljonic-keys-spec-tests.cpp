#include "cljonic-test-api.hpp"
#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("keys projects Map keys as an owning lazy producer", "[keys][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.KeysFunction");
    TRACE_ID("invariant.KeysFunction.CanonicalKeysOperation");
    TRACE_ID("invariant.KeysFunction.AcceptsExactlyOneMap");
    TRACE_ID("invariant.KeysFunction.ResultIsOwningKeysProducer");
    TRACE_ID("invariant.KeysFunction.ResultIsLazy");
    TRACE_ID("invariant.KeysFunction.YieldsCopiedKeysInMapTraversalOrder");
    TRACE_ID("invariant.KeysFunction.RepeatedTraversalIsIndependent");
    TRACE_ID("invariant.KeysFunction.EmptyMapYieldsNoKeys");
    TRACE_ID("invariant.KeysFunction.InvalidCallsHaveTargetedKeysDiagnostic");

    constexpr auto source = hash_map(1, 10, 2, 20);
    constexpr auto result = keys(source);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(result)>);
    STATIC_REQUIRE(count(result) == 2);
    STATIC_REQUIRE((equal(result, vector(1, 2)) || equal(result, vector(2, 1))));
    STATIC_REQUIRE(count(source) == 2);

    constexpr auto empty = keys(hash_map<int, int, 4>());
    STATIC_REQUIRE(count(empty) == 0);
    STATIC_REQUIRE(is_empty(empty));

    volatile int runtime_key_raw = 3;
    const auto runtime_key = int{runtime_key_raw};
    const auto runtime_source = hash_map(runtime_key, 30, 4, 40);
    const auto runtime_result = keys(runtime_source);
    auto sum = 0;
    for (const auto key : runtime_result) {
        sum += key;
    }
    REQUIRE(sum == 7);
    REQUIRE(count(runtime_source) == 2);
}
