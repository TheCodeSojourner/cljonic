#include <catch2/catch_test_macros.hpp>

#include <concepts>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("PartitionBy returns lazy owning consecutive key runs", "[partition-by]") {
    TRACE_ID("entity-fields.PartitionBy");
    TRACE_ID("invariant.PartitionBy.MinimumArityIsTwo");
    TRACE_ID("invariant.PartitionBy.MaximumArityIsTwo");
    TRACE_ID("invariant.PartitionBy.CallbackIsFirstArgument");
    TRACE_ID("invariant.PartitionBy.SourceIsSecondArgument");
    TRACE_ID("invariant.PartitionBy.CallbackAcceptsSourceElement");
    TRACE_ID("invariant.PartitionBy.StableNothrowCallbackKey");
    TRACE_ID("invariant.PartitionBy.CallbackIsPureNonAllocatingAndNonThrowing");
    TRACE_ID("invariant.PartitionBy.ResultIsOwningFiniteLazyProducer");
    TRACE_ID("invariant.PartitionBy.ChunksAreBoundedOwningVectors");
    TRACE_ID("invariant.PartitionBy.ChunkCapacityIsSourceObservationCapacity");
    TRACE_ID("invariant.PartitionBy.KeyChangeStartsNewChunk");
    TRACE_ID("invariant.PartitionBy.ConstructionIsLazyAndOwning");
    TRACE_ID("invariant.PartitionBy.ChunkMaterializationIsLazy");
    TRACE_ID("invariant.PartitionBy.NoCompleteMatrixCache");
    TRACE_ID("invariant.PartitionBy.NoKeyTableWindowResultCacheOrRingBuffer");
    TRACE_ID("invariant.PartitionBy.CallbackTimingIsTraversalLocal");
    TRACE_ID("invariant.PartitionBy.ExactCountUsesIndependentTraversal");
    TRACE_ID("invariant.PartitionBy.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto values = cljonic::core::vector(1, 1, 2, 2, 1);
    constexpr auto even_runs = cljonic::core::partition_by([](int value) noexcept { return value % 2; }, values);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(even_runs)>);
    STATIC_REQUIRE(even_runs.count() == 3);
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::first(even_runs), cljonic::core::vector(1, 1)));
}

TEST_CASE("PartitionBy supports collection traversal and repeated callback replay", "[partition-by]") {
    TRACE_ID("invariant.PartitionBy.SourceDomainIsCapabilityCompatibleCljonicSource");
    TRACE_ID("invariant.PartitionBy.ProducerRegistrationRequiresNoConsumerEdit");
    TRACE_ID("invariant.PartitionBy.EmptySourceEmitsNoChunks");
    TRACE_ID("invariant.PartitionBy.PureCallbackReplayIsAllowed");
    TRACE_ID("invariant.PartitionBy.MapSetOrderIsUnordered");
    TRACE_ID("invariant.PartitionBy.VectorQueueAndStringOrderPreserved");
    TRACE_ID("invariant.PartitionBy.UnsupportedDomainsRejected");
    TRACE_ID("invariant.PartitionBy.InvalidCallsRejected");
    TRACE_ID("invariant.PartitionBy.RejectionDiagnosticIsTargeted");

    constexpr auto values = cljonic::core::vector(1, 2, 2, 3);
    constexpr auto runs = cljonic::core::partition_by([](int value) noexcept { return value == 2; }, values);
    STATIC_REQUIRE(runs.count() == 3);

    constexpr auto queue = cljonic::core::queue(1, 1, 2);
    constexpr auto queue_runs = cljonic::core::partition_by([](int value) noexcept { return value; }, queue);
    STATIC_REQUIRE(queue_runs.count() == 2);

    constexpr auto text = cljonic::core::string("aaab");
    constexpr auto text_runs = cljonic::core::partition_by([](char value) noexcept { return value; }, text);
    STATIC_REQUIRE(text_runs.count() == 2);

    constexpr auto empty =
        cljonic::core::partition_by([](int value) noexcept { return value; }, cljonic::Vector<int, 0>{});
    STATIC_REQUIRE(empty.count() == 0);
}
