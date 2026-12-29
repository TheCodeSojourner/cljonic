#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
constexpr auto keep_even_string = [](const auto value) noexcept {
    using T = std::remove_cvref_t<decltype(value)>;
    if (cljonic::core::is_even(value)) {
        return cljonic::TryResult{value, true};
    }
    return cljonic::TryResult{T{}, false};
};
} // namespace

TEST_CASE("Keep yields present TryResult outputs and rejects absent inputs lazily", "[keep]") {
    TRACE_ID("entity-fields.KeepFunction");
    TRACE_ID("invariant.KeepFunction.ResultIsOwningKeepProducer");
    TRACE_ID("invariant.KeepFunction.CanonicalKeepOperation");
    TRACE_ID("invariant.KeepFunction.SourceIsSecondArgument");
    TRACE_ID("invariant.KeepFunction.PresenceIsExplicit");
    TRACE_ID("invariant.KeepFunction.InputOutputTypesMayDiffer");
    TRACE_ID("invariant.KeepFunction.AbsentResultsEmitNothing");
    TRACE_ID("invariant.KeepFunction.CountIsExactPresentCardinality");
    TRACE_ID("invariant.KeepFunction.BoundedObservation");
    TRACE_ID("invariant.KeepFunction.ResultIsLazy");
    TRACE_ID("invariant.KeepFunction.ConstructionHasNoTraversalOrCallback");
    TRACE_ID("invariant.KeepFunction.RepeatedTraversalIsIndependent");
    TRACE_ID("invariant.KeepFunction.MapAndSetOrderIsSemanticallyUnordered");
    TRACE_ID("invariant.KeepFunction.InvalidCallsHaveTargetedKeepDiagnostic");

    constexpr auto kept = cljonic::core::keep(keep_even_string, cljonic::core::vector(1, 2, 3, 4));
    STATIC_REQUIRE(std::same_as<typename decltype(kept)::value_type, int>);
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::count(kept), std::size_t{2}));
    STATIC_REQUIRE(cljonic::core::equal(kept, cljonic::core::vector(2, 4)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::keep(keep_even_string, cljonic::core::repeat(4, 2)),
                                        cljonic::core::vector(2, 2, 2, 2)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::keep(keep_even_string, cljonic::core::range(1, 6, 1)),
                                        cljonic::core::vector(2, 4)));
    STATIC_REQUIRE(cljonic::core::equal(
        cljonic::core::count(cljonic::core::keep([](int) noexcept { return cljonic::TryResult<int>{int{}, false}; },
                                                 cljonic::core::vector(1, 2, 3))),
        std::size_t{0}));
    STATIC_REQUIRE(cljonic::core::equal(
        cljonic::core::keep(
            [](const auto value) noexcept { return cljonic::TryResult<bool>{cljonic::core::is_zero(value), true}; },
            cljonic::core::vector(0, 1)),
        cljonic::core::vector<bool, 4>(true, false)));
    STATIC_REQUIRE(
        cljonic::core::equal(cljonic::core::into(cljonic::core::vector<int, 4>(), kept), cljonic::core::vector(2, 4)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::next(kept), cljonic::core::vector(4)));
}

TEST_CASE("Keep indexed passes zero based indexes and retains explicit present results", "[keep-indexed]") {
    TRACE_ID("entity-fields.KeepIndexed");
    TRACE_ID("invariant.KeepIndexed.CanonicalKeepIndexedOperation");
    TRACE_ID("invariant.KeepIndexed.SourceIsSecondArgument");
    TRACE_ID("invariant.KeepIndexed.ResultIsOwningKeepIndexedProducer");
    TRACE_ID("invariant.KeepIndexed.ResultIsLazy");
    TRACE_ID("invariant.KeepIndexed.ZeroBasedIndexIsDeclared");
    TRACE_ID("invariant.KeepIndexed.PresenceIsExplicit");
    TRACE_ID("invariant.KeepIndexed.InputOutputTypesMayDiffer");
    TRACE_ID("invariant.KeepIndexed.AbsentResultsEmitNothing");
    TRACE_ID("invariant.KeepIndexed.BoundedObservation");
    TRACE_ID("invariant.KeepIndexed.ConstructionHasNoTraversalOrCallback");
    TRACE_ID("invariant.KeepIndexed.CountIsExactPresentCardinality");
    TRACE_ID("invariant.KeepIndexed.RepeatedTraversalIsIndependent");
    TRACE_ID("invariant.KeepIndexed.MapAndSetOrderIsSemanticallyUnordered");
    TRACE_ID("invariant.KeepIndexed.InvalidCallsHaveTargetedKeepIndexedDiagnostic");

    constexpr auto keep_selected = [](const std::size_t index, const int value) noexcept {
        return index == 1U || (index == 3U && value == 4) ? cljonic::TryResult{value, true}
                                                          : cljonic::TryResult<int>{int{}, false};
    };
    constexpr auto indexed = cljonic::core::keep_indexed(keep_selected, cljonic::core::vector(1, 2, 3, 4));

    STATIC_REQUIRE(std::same_as<typename decltype(indexed)::value_type, int>);
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::count(indexed), std::size_t{2}));
    STATIC_REQUIRE(cljonic::core::equal(indexed, cljonic::core::vector(2, 4)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::next(indexed), cljonic::core::vector(4)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::keep_indexed(
                                            [](const std::size_t index, const int value) noexcept {
                                                return index % 2U == 0U ? cljonic::TryResult<bool>{value == 0, true}
                                                                        : cljonic::TryResult<bool>{false, false};
                                            },
                                            cljonic::core::vector(0, 1, 2)),
                                        cljonic::core::vector<bool, 4>(true, false)));
}
