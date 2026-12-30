#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Mapcat maps and lazily concatenates callback results", "[mapcat][core]") {
    TRACE_ID("entity-fields.Mapcat");
    TRACE_ID("invariant.Mapcat.CallbackIsFirstArgument");
    TRACE_ID("invariant.Mapcat.SourceIsSecondArgument");
    TRACE_ID("invariant.Mapcat.ResultIsOwningFiniteLazyProducer");
    TRACE_ID("invariant.Mapcat.TraversalIsLockstepAndOneLevel");
    TRACE_ID("invariant.Mapcat.ExactCountUsesIndependentTraversal");
    TRACE_ID("invariant.Mapcat.InvalidCallsRejected");
    TRACE_ID("invariant.Mapcat.InputsArePreserved");

    using namespace cljonic;
    using namespace cljonic::core;

    constexpr auto repeated = [](const auto value) noexcept { return repeat(2, value); };
    constexpr auto result = mapcat(repeated, vector(1, 2, 3));
    STATIC_REQUIRE(concepts::CljonicProducer<decltype(result)>);
    STATIC_REQUIRE(equal(count(result), 6U));
    STATIC_REQUIRE(equal(result, vector(1, 1, 2, 2, 3, 3)));

    constexpr auto pair = [](const auto lhs, const auto rhs) noexcept { return vector(lhs, rhs); };
    constexpr auto multi = mapcat(pair, vector(1, 2), vector(10, 20, 30));
    STATIC_REQUIRE(equal(count(multi), 4U));
    STATIC_REQUIRE(equal(multi, vector(1, 10, 2, 20)));

    constexpr Vector<int, 3> source{4, 5, 6};
    constexpr auto preserved = mapcat(repeated, source);
    STATIC_REQUIRE(equal(source, vector(4, 5, 6)));
    STATIC_REQUIRE(equal(count(preserved), 6U));

    STATIC_REQUIRE(noexcept(mapcat(repeated, vector(1, 2))));
}
