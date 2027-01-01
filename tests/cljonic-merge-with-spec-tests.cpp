#include "cljonic-test-api.hpp"
#include <catch2/catch_test_macros.hpp>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("merge_with combines duplicate Map values left-to-right", "[merge-with][core]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.MergeWithFunction");
    TRACE_ID("invariant.MergeWithFunction.CanonicalMergeWithOperation");
    TRACE_ID("invariant.MergeWithFunction.CallbackIsNothrowCopyConstructible");
    TRACE_ID("invariant.MergeWithFunction.CallbackCombinesDuplicateValues");
    TRACE_ID("invariant.MergeWithFunction.UniqueKeysAreCopied");
    TRACE_ID("invariant.MergeWithFunction.MapsAreProcessedLeftToRight");
    TRACE_ID("invariant.MergeWithFunction.ResultIsBoundedOwnedMap");
    TRACE_ID("invariant.MergeWithFunction.ZeroMapsRequireExplicitResultDomain");
    TRACE_ID("invariant.MergeWithFunction.SourceMapsRemainUnchanged");
    TRACE_ID("invariant.MergeWithFunction.MapTraversalIsUnordered");
    TRACE_ID("invariant.MergeWithFunction.InvalidCallsHaveTargetedDiagnostic");

    constexpr auto add_values = [](int lhs, int rhs) noexcept { return lhs + rhs; };
    constexpr auto left = hash_map(1, 10, 2, 20);
    constexpr auto right = hash_map(1, 3, 3, 30);
    constexpr auto merged = merge_with(add_values, left, right);

    STATIC_REQUIRE(count(merged) == 3);
    STATIC_REQUIRE(merged(1) == 13);
    STATIC_REQUIRE(merged(2) == 20);
    STATIC_REQUIRE(merged(3) == 30);
    STATIC_REQUIRE(count(left) == 2);
    STATIC_REQUIRE(count(right) == 2);

    constexpr auto empty = merge_with<int, int, 4>(add_values);
    STATIC_REQUIRE(count(empty) == 0);

    volatile int base_raw = 40;
    const int base = base_raw;
    const auto runtime_left = hash_map(base, base + 1, base + 1, base + 1);
    const auto runtime_right = hash_map(base, 7, base + 2, base + 20);
    const auto runtime = merge_with(add_values, runtime_left, runtime_right);
    REQUIRE(runtime(base) == 48);
    REQUIRE(runtime(base + 1) == 41);
    REQUIRE(runtime(base + 2) == 60);
    REQUIRE(count(runtime_left) == 2);
    REQUIRE(count(runtime_right) == 2);
}
