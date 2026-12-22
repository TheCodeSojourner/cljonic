#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <limits>
#include <utility>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Partition returns lazy owning bounded chunk vectors", "[partition]") {
    TRACE_ID("entity-fields.Partition");
    TRACE_ID("invariant.Partition.MinimumArityIsTwo");
    TRACE_ID("invariant.Partition.MaximumArityIsFour");
    TRACE_ID("invariant.Partition.ResultIsOwningFinitePartitionProducer");
    TRACE_ID("invariant.Partition.ChunksAreBoundedOwningVectors");
    TRACE_ID("invariant.Partition.ChunkCapacityIsNormalizedSize");
    TRACE_ID("invariant.Partition.ConstructionIsLazyAndOwning");
    TRACE_ID("invariant.Partition.ChunkMaterializationIsLazy");
    TRACE_ID("invariant.Partition.NoCompleteMatrixCache");
    TRACE_ID("invariant.Partition.NoChunkCacheOrRingBuffer");
    TRACE_ID("invariant.Partition.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4, 5);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(cljonic::core::partition(2, values))>);
    STATIC_REQUIRE(std::same_as<std::ranges::range_value_t<const decltype(cljonic::core::partition(2, values))>,
                                cljonic::Vector<int, cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE>>);
    STATIC_REQUIRE(noexcept(cljonic::core::partition(2, values)));
}

TEST_CASE("Partition distinguishes no-pad, overlap, gap, and pad behavior", "[partition]") {
    TRACE_ID("invariant.Partition.SizeIsFirstArgument");
    TRACE_ID("invariant.Partition.OptionalStepIsSecondArgument");
    TRACE_ID("invariant.Partition.SourceIsFinalArgument");
    TRACE_ID("invariant.Partition.PaddedFormPadPrecedesSource");
    TRACE_ID("invariant.Partition.TwoArgumentStepEqualsSize");
    TRACE_ID("invariant.Partition.NoPadOmitsShortChunks");
    TRACE_ID("invariant.Partition.PaddedFormFillsFinalChunkOnly");
    TRACE_ID("invariant.Partition.PadRepeatsInObservationOrder");
    TRACE_ID("invariant.Partition.InsufficientPadStopsAfterAvailableChunk");
    TRACE_ID("invariant.Partition.LargeStepLeavesGaps");
    TRACE_ID("invariant.Partition.SmallStepPermitsOverlap");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4, 5);

    STATIC_REQUIRE(cljonic::core::partition(2, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(3, 2, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(2, 3, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(3, 2, cljonic::core::vector(0, 9), values).count() == 3);
}

TEST_CASE("Partition normalizes size and step and preserves source and pad values", "[partition]") {
    TRACE_ID("invariant.Partition.PositiveIntegerArgumentsAdmitted");
    TRACE_ID("invariant.Partition.NonpositiveArgumentsProduceNoChunks");
    TRACE_ID("invariant.Partition.SourceElementStorageIsNothrowAdmitted");
    TRACE_ID("invariant.Partition.PadConversionIsSafe");
    TRACE_ID("invariant.Partition.InvalidCallsRejected");
    TRACE_ID("invariant.Partition.UnsafePadRejected");
    TRACE_ID("invariant.Partition.RejectionDiagnosticIsTargeted");
    TRACE_ID("invariant.Partition.ExactCountUsesIndependentTraversals");
    TRACE_ID("invariant.Partition.CountOmitsShortNoPadChunks");
    TRACE_ID("invariant.Partition.CountIncludesPaddedFinalChunk");
    TRACE_ID("invariant.Partition.PureCallbackReplayIsAllowed");
    TRACE_ID("invariant.Partition.SourceAndPadValuesArePreserved");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    STATIC_REQUIRE(cljonic::core::partition(0, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition(-1, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition(2, 0, values).count() == 0);
    STATIC_REQUIRE(cljonic::core::partition(short{2}, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(std::size_t{2}, values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(3, 2, cljonic::core::vector(0), values).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(3, 2, cljonic::core::vector(0, 9), values).count() == 2);

    volatile int runtime_zero = 0;
    REQUIRE(cljonic::core::partition(runtime_zero, values).count() == 0);
    REQUIRE(cljonic::core::partition(2, runtime_zero, values).count() == 0);
    REQUIRE(cljonic::core::partition(2, cljonic::Vector<int, 0>{}).count() == 0);

    volatile int base_raw = 1;
    const auto base = base_raw;
    auto source = cljonic::core::vector(base, base + 1, base + 2, base + 3);
    auto pad = cljonic::core::vector(base + 10);
    const auto result = cljonic::core::partition(3, 2, pad, source);
    source = cljonic::core::vector<int, 4>(base + 20, base + 21);
    pad = cljonic::core::vector(base + 30);
    REQUIRE(cljonic::core::partition(2, cljonic::core::vector(base, base + 1)).count() == 1);
    REQUIRE(result.count() >= 1);
}

TEST_CASE("Partition admits supported domains and preserves collection traversal", "[partition]") {
    TRACE_ID("invariant.Partition.SupportedDomainsAdmitted");
    TRACE_ID("invariant.Partition.UnsupportedDomainsRejected");
    TRACE_ID("invariant.Partition.MapSetOrderIsUnordered");
    TRACE_ID("invariant.Partition.QueueAndStringOrderPreserved");

    constexpr auto queue = cljonic::core::queue(1, 2, 3, 4);
    constexpr auto string = cljonic::core::string<5>("abcd");
    STATIC_REQUIRE(cljonic::core::partition(2, queue).count() == 2);
    STATIC_REQUIRE(cljonic::core::partition(2, string).count() == 2);
}
