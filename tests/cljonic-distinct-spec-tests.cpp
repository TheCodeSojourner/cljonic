#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>
#include <cstddef>
#include <type_traits>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Distinct removes every repeated value in source order", "[distinct]") {
    TRACE_ID("entity-fields.Distinct");
    TRACE_ID("invariant.Distinct.MinimumArityIsOne");
    TRACE_ID("invariant.Distinct.MaximumArityIsOne");
    TRACE_ID("invariant.Distinct.SourceIsFirstArgument");
    TRACE_ID("invariant.Distinct.SourceDomainIsCapabilityCompatibleCljonicSource");
    TRACE_ID("invariant.Distinct.ProducerRegistrationRequiresNoSourceConsumerEdit");
    TRACE_ID("invariant.Distinct.AdmitsCollectionsAndProducers");
    TRACE_ID("invariant.Distinct.EqualityGateIsRequired");
    TRACE_ID("invariant.Distinct.AllRepeatedValuesAreRemoved");
    TRACE_ID("invariant.Distinct.SourceOrderIsPreserved");
    TRACE_ID("invariant.Distinct.ResultIsExplicitOwningProducer");
    TRACE_ID("invariant.Distinct.NoBoundedOwningCollectionResult");
    TRACE_ID("invariant.Distinct.NoResultCapacityParameter");
    TRACE_ID("invariant.Distinct.SourceIsOwnedCopy");
    TRACE_ID("invariant.Distinct.ConstructionPerformsNoTraversal");
    TRACE_ID("invariant.Distinct.NoBorrowedSourceOrMaterializedCache");
    TRACE_ID("invariant.Distinct.ExactCountByFreshTraversal");
    TRACE_ID("invariant.Distinct.IsEmptyUsesExactCount");
    TRACE_ID("invariant.Distinct.CompleteConversionUsesInto");
    TRACE_ID("invariant.Distinct.FitsIntoReportsCompleteResult");
    TRACE_ID("invariant.Distinct.UnboundedSourceUsesObservationCap");
    TRACE_ID("invariant.Distinct.DedupeAndDistinctProducersAreAdmittedNestedSources");
    TRACE_ID("invariant.Distinct.MapSetAndMapEntryAreRejected");
    TRACE_ID("invariant.Distinct.VectorQueueFifoAndStringOrderArePreserved");
    TRACE_ID("invariant.Distinct.FailurePolicyIsTyped");
    TRACE_ID("invariant.Distinct.InputIsPreserved");

    constexpr auto result = cljonic::core::distinct(cljonic::core::vector(1, 2, 1, 3, 2));
    STATIC_REQUIRE(cljonic::concepts::CljonicSource<decltype(result)>);
    STATIC_REQUIRE(cljonic::concepts::SequenceableProducer<decltype(result)>);
    STATIC_REQUIRE(std::same_as<typename decltype(result)::value_type, int>);
    STATIC_REQUIRE(result.count() == 3);
    STATIC_REQUIRE(cljonic::core::equal(result, cljonic::core::vector(1, 2, 3)));
    STATIC_REQUIRE(!cljonic::core::is_empty(result));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::rest(result), cljonic::core::vector(2, 3)));

    constexpr auto nested_dedupe =
        cljonic::core::distinct(cljonic::core::dedupe(cljonic::core::vector(1, 1, 2, 1, 3, 2)));
    STATIC_REQUIRE(cljonic::core::equal(nested_dedupe, cljonic::core::vector(1, 2, 3)));

    constexpr auto nested_distinct =
        cljonic::core::distinct(cljonic::core::distinct(cljonic::core::vector(1, 2, 1, 3)));
    STATIC_REQUIRE(cljonic::core::equal(nested_distinct, cljonic::core::vector(1, 2, 3)));

    constexpr auto queue_result = cljonic::core::distinct(cljonic::core::queue(1, 1, 2, 1));
    STATIC_REQUIRE(cljonic::core::equal(queue_result, cljonic::core::queue(1, 2)));

    constexpr auto string_result = cljonic::core::distinct(cljonic::core::string<5>("abaca"));
    STATIC_REQUIRE(cljonic::core::equal(string_result, cljonic::core::vector('a', 'b', 'c')));

    constexpr auto repeated = cljonic::core::distinct(cljonic::core::repeat(7));
    STATIC_REQUIRE(repeated.is_finite());
    STATIC_REQUIRE(repeated.count() == 1);

    constexpr auto interleaved = cljonic::core::interleave(cljonic::core::vector(1, 2, 1), cljonic::core::vector(2, 3));
    constexpr auto interleaved_distinct = cljonic::core::distinct(interleaved);
    STATIC_REQUIRE(cljonic::core::equal(interleaved_distinct, cljonic::core::vector(1, 2, 3)));

    volatile int first_raw = 1;
    const auto first = first_raw;
    const auto source = cljonic::core::vector(first, 2, first, 3, 2);
    const auto owned = cljonic::core::distinct(source);
    REQUIRE(owned.count() == 3);
    REQUIRE(cljonic::core::equal(owned, cljonic::core::vector(first, 2, 3)));
    REQUIRE(cljonic::core::equal(cljonic::core::rest(owned), cljonic::core::vector(2, 3)));

    auto owned_iterator = owned.begin();
    while (owned_iterator != owned.end()) {
        ++owned_iterator;
    }
    ++owned_iterator;
    REQUIRE(owned_iterator == owned.end());

    const auto runtime_empty = cljonic::core::distinct(cljonic::core::vector<int, 0>());
    auto empty_iterator = runtime_empty.begin();
    REQUIRE(empty_iterator == runtime_empty.end());
    ++empty_iterator;
    REQUIRE(empty_iterator == runtime_empty.end());

    const auto saturated_tail = cljonic::core::drop(cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE, owned);
    REQUIRE(cljonic::core::is_empty(saturated_tail));

    STATIC_REQUIRE(noexcept(cljonic::core::distinct(cljonic::core::vector(1, 1))));
    STATIC_REQUIRE(cljonic::core::is_empty(cljonic::core::distinct(cljonic::core::vector<int, 0>())));
}
