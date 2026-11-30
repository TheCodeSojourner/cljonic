#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>
#include <cstddef>
#include <type_traits>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Dedupe removes only consecutive duplicates", "[dedupe]") {
    TRACE_ID("entity-fields.Dedupe");
    TRACE_ID("invariant.Dedupe.MinimumArityIsOne");
    TRACE_ID("invariant.Dedupe.MaximumArityIsOne");
    TRACE_ID("invariant.Dedupe.SourceIsFirstArgument");
    TRACE_ID("invariant.Dedupe.EqualityGateIsRequired");
    TRACE_ID("invariant.Dedupe.AdjacentDuplicatePolicyIsDeclared");
    TRACE_ID("invariant.Dedupe.SourceOrderIsPreserved");
    TRACE_ID("invariant.Dedupe.ResultIsExplicitOwningProducer");
    TRACE_ID("invariant.Dedupe.NoBoundedOwningCollectionResult");
    TRACE_ID("invariant.Dedupe.NoResultCapacityParameter");
    TRACE_ID("invariant.Dedupe.SourceIsOwnedCopy");
    TRACE_ID("invariant.Dedupe.ConstructionPerformsNoTraversal");
    TRACE_ID("invariant.Dedupe.NoBorrowedSourceOrMaterializedCache");
    TRACE_ID("invariant.Dedupe.ExactCountByFreshTraversal");
    TRACE_ID("invariant.Dedupe.IsEmptyUsesExactCount");
    TRACE_ID("invariant.Dedupe.CompleteConversionUsesInto");
    TRACE_ID("invariant.Dedupe.FitsIntoReportsCompleteResult");
    TRACE_ID("invariant.Dedupe.UnboundedSourceUsesObservationCap");
    TRACE_ID("invariant.Dedupe.DedupeProducerIsAdmittedNestedSource");
    TRACE_ID("invariant.Dedupe.MapAndSetOrderIsSemanticallyUnordered");
    TRACE_ID("invariant.Dedupe.VectorQueueFifoAndStringOrderArePreserved");
    TRACE_ID("invariant.Dedupe.FailurePolicyIsTyped");
    TRACE_ID("invariant.Dedupe.InputIsPreserved");

    constexpr auto result = cljonic::core::dedupe(cljonic::core::vector(1, 1, 2, 2, 1));
    STATIC_REQUIRE(cljonic::concepts::CljonicSource<decltype(result)>);
    STATIC_REQUIRE(cljonic::concepts::SequenceableProducer<decltype(result)>);
    STATIC_REQUIRE(std::same_as<typename decltype(result)::value_type, int>);
    STATIC_REQUIRE(result.count() == 3);
    STATIC_REQUIRE(cljonic::core::equal(result, cljonic::core::vector(1, 2, 1)));
    STATIC_REQUIRE(!cljonic::core::is_empty(result));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::rest(result), cljonic::core::vector(2, 1)));

    constexpr auto nested = cljonic::core::dedupe(cljonic::core::dedupe(cljonic::core::vector(1, 1, 2, 2, 1)));
    STATIC_REQUIRE(nested.count() == 3);

    constexpr auto queue_result = cljonic::core::dedupe(cljonic::core::queue(1, 1, 2));
    STATIC_REQUIRE(cljonic::core::equal(queue_result, cljonic::core::queue(1, 2)));

    constexpr auto string_result = cljonic::core::dedupe(cljonic::core::string<4>("aabb"));
    STATIC_REQUIRE(cljonic::core::equal(string_result, cljonic::core::vector('a', 'b')));

    constexpr auto repeated = cljonic::core::dedupe(cljonic::core::repeat(1));
    STATIC_REQUIRE(repeated.is_finite());
    STATIC_REQUIRE(repeated.count() == 1);

    volatile int first_raw = 1;
    const auto first = first_raw;
    const auto source = cljonic::core::vector(first, first, 2);
    const auto owned = cljonic::core::dedupe(source);
    REQUIRE(owned.count() == 2);
    REQUIRE(cljonic::core::equal(owned, cljonic::core::vector(first, 2)));
    REQUIRE(cljonic::core::equal(cljonic::core::rest(owned), cljonic::core::vector(2)));

    auto owned_iterator = owned.begin();
    while (owned_iterator != owned.end()) {
        ++owned_iterator;
    }
    ++owned_iterator;
    REQUIRE(owned_iterator == owned.end());

    const auto runtime_empty = cljonic::core::dedupe(cljonic::core::vector<int, 0>());
    auto empty_iterator = runtime_empty.begin();
    REQUIRE(empty_iterator == runtime_empty.end());
    ++empty_iterator;
    REQUIRE(empty_iterator == runtime_empty.end());

    auto saturated_tail = owned;
    for (std::size_t offset = 0; offset <= cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE; ++offset) {
        saturated_tail = cljonic::core::rest(saturated_tail);
    }
    REQUIRE(cljonic::core::is_empty(saturated_tail));

    STATIC_REQUIRE(noexcept(cljonic::core::dedupe(cljonic::core::vector(1, 1))));
    STATIC_REQUIRE(cljonic::core::is_empty(cljonic::core::dedupe(cljonic::core::vector<int, 0>())));
}
