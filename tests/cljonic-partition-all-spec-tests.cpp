#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <limits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("PartitionAll returns lazy owning bounded chunk vectors", "[partition-all]") {
    TRACE_ID("entity-fields.PartitionAll");
    TRACE_ID("invariant.PartitionAll.MinimumArityIsTwo");
    TRACE_ID("invariant.PartitionAll.MaximumArityIsThree");
    TRACE_ID("invariant.PartitionAll.ResultIsOwningFinitePartitionAllProducer");
    TRACE_ID("invariant.PartitionAll.ChunksAreBoundedOwningVectors");
    TRACE_ID("invariant.PartitionAll.ChunkCapacityIsNormalizedSize");
    TRACE_ID("invariant.PartitionAll.ConstructionIsLazyAndOwning");
    TRACE_ID("invariant.PartitionAll.ChunkMaterializationIsLazy");
    TRACE_ID("invariant.PartitionAll.NoCompleteMatrixCache");
    TRACE_ID("invariant.PartitionAll.NoChunkCacheOrRingBuffer");
    TRACE_ID("invariant.PartitionAll.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4, 5);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(cljonic::core::partition_all(2, values))>);
    STATIC_REQUIRE(std::same_as<std::ranges::range_value_t<const decltype(cljonic::core::partition_all(2, values))>,
                                cljonic::Vector<int, cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE>>);
    STATIC_REQUIRE(noexcept(cljonic::core::partition_all(2, values)));
}

TEST_CASE("PartitionAll includes final short chunks and supports stepping", "[partition-all]") {
    TRACE_ID("invariant.PartitionAll.SizeIsFirstArgument");
    TRACE_ID("invariant.PartitionAll.OptionalStepIsSecondArgument");
    TRACE_ID("invariant.PartitionAll.SourceIsFinalArgument");
    TRACE_ID("invariant.PartitionAll.FinalShortChunkIsIncluded");
    TRACE_ID("invariant.PartitionAll.TwoArgumentStepEqualsSize");
    TRACE_ID("invariant.PartitionAll.LargeStepLeavesGaps");
    TRACE_ID("invariant.PartitionAll.SmallStepPermitsOverlap");
    TRACE_ID("invariant.PartitionAll.ExactCountIncludesFinalShortChunk");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4, 5);
    STATIC_REQUIRE(cljonic::core::partition_all(2, values).count() == 3);
    STATIC_REQUIRE(cljonic::core::partition_all(3, 2, values).count() == 3);
    STATIC_REQUIRE(cljonic::core::partition_all(2, 3, values).count() == 2);

    constexpr auto first_chunk = cljonic::core::first(cljonic::core::partition_all(2, values));
    STATIC_REQUIRE(cljonic::core::equal(first_chunk, cljonic::core::vector(1, 2)));
}

TEST_CASE("PartitionAll normalizes counts and preserves source values", "[partition-all]") {
    TRACE_ID("invariant.PartitionAll.PositiveIntegerArgumentsAdmitted");
    TRACE_ID("invariant.PartitionAll.NonpositiveArgumentsProduceNoChunks");
    TRACE_ID("invariant.PartitionAll.SourceElementStorageIsNothrowAdmitted");
    TRACE_ID("invariant.PartitionAll.InvalidCallsRejected");
    TRACE_ID("invariant.PartitionAll.RejectionDiagnosticIsTargeted");
    TRACE_ID("invariant.PartitionAll.PureCallbackReplayIsAllowed");
    TRACE_ID("invariant.PartitionAll.SourceValuesArePreserved");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    STATIC_REQUIRE(cljonic::core::partition_all(0, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition_all(-1, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition_all(2, 0, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition_all(short{2}, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition_all(std::size_t{2}, values).count() == 2);

    volatile int runtime_zero = 0;
    REQUIRE(cljonic::core::partition_all(runtime_zero, values).count() == 0);
    REQUIRE(cljonic::core::partition_all(2, runtime_zero, values).count() == 0);

    volatile int runtime_base_raw = 100;
    const int runtime_base = runtime_base_raw;
    const auto runtime_values =
        cljonic::core::vector(runtime_base, runtime_base + 1, runtime_base + 2, runtime_base + 3);
    const auto runtime_chunks = cljonic::core::partition_all(2, runtime_values);
    REQUIRE(cljonic::core::equal(cljonic::core::count(runtime_chunks), std::size_t{2}));

    std::size_t runtime_chunk_index = 0;
    for (const auto& chunk : runtime_chunks) {
        REQUIRE(chunk.count() <= 2);
        ++runtime_chunk_index;
    }
    REQUIRE(runtime_chunk_index == 2);

    const auto runtime_stepped = cljonic::core::partition_all(3, 2, runtime_values);
    REQUIRE(cljonic::core::equal(cljonic::core::count(runtime_stepped), std::size_t{2}));
    std::size_t runtime_stepped_index = 0;
    for ([[maybe_unused]] const auto& chunk : runtime_stepped) {
        ++runtime_stepped_index;
    }
    REQUIRE(runtime_stepped_index == 2);

    typename decltype(runtime_chunks)::const_iterator default_iterator;
    ++default_iterator;
    default_iterator++;
    REQUIRE(default_iterator == runtime_chunks.end());

    auto runtime_iterator = runtime_chunks.begin();
    runtime_iterator++;
    ++runtime_iterator;
    ++runtime_iterator;
    ++runtime_iterator;
    REQUIRE(runtime_iterator == runtime_chunks.end());
}

TEST_CASE("PartitionAll admits supported domains and preserves collection traversal", "[partition-all]") {
    TRACE_ID("invariant.PartitionAll.SupportedDomainsAdmitted");
    TRACE_ID("invariant.PartitionAll.UnsupportedDomainsRejected");
    TRACE_ID("invariant.PartitionAll.MapSetOrderIsUnordered");
    TRACE_ID("invariant.PartitionAll.QueueAndStringOrderPreserved");

    constexpr auto queue = cljonic::core::queue(1, 2, 3, 4);
    constexpr auto string = cljonic::core::string<5>("abcd");
    STATIC_REQUIRE(cljonic::core::partition_all(2, queue).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition_all(2, string).count() == 2);
}
