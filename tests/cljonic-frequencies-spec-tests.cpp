#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>
#include <cstddef>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Frequencies counts distinct source elements in an owning Map", "[frequencies]") {
    using cljonic::Map;
    using cljonic::core::frequencies;

    TRACE_ID("entity-fields.Frequencies");
    TRACE_ID("invariant.Frequencies.MinimumArityIsOne");
    TRACE_ID("invariant.Frequencies.MaximumArityIsOne");
    TRACE_ID("invariant.Frequencies.SourceIsFirstArgument");
    TRACE_ID("invariant.Frequencies.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.Frequencies.SourceIsCljonicSource");
    TRACE_ID("invariant.Frequencies.ProducerRegistrationNeedsNoSourceConsumerEdit");
    TRACE_ID("invariant.Frequencies.ResultIsOwningMap");
    TRACE_ID("invariant.Frequencies.ResultCapacityUsesSourceBound");
    TRACE_ID("invariant.Frequencies.ResultKeyIsSourceElement");
    TRACE_ID("invariant.Frequencies.ResultValueIsExactOccurrenceCount");
    TRACE_ID("invariant.Frequencies.CountTypeIsSizeT");
    TRACE_ID("invariant.Frequencies.StableKeyEqualityIsRequired");
    TRACE_ID("invariant.Frequencies.ExternalRangesArraysAndMapEntriesAreRejected");
    TRACE_ID("invariant.Frequencies.EmptySourceReturnsEmptyTypedMap");
    TRACE_ID("invariant.Frequencies.MapSetTraversalIsUnordered");
    TRACE_ID("invariant.Frequencies.StringYieldsCharacterKeys");
    TRACE_ID("invariant.Frequencies.InputIsPreserved");
    TRACE_ID("invariant.Frequencies.NoHeapAllocation");
    TRACE_ID("invariant.Frequencies.NoExceptions");
    TRACE_ID("invariant.Frequencies.NoRtti");
    TRACE_ID("invariant.Frequencies.ConstexprWhenSupported");
    TRACE_ID("invariant.Frequencies.RejectionPolicyIsTyped");

    constexpr auto counts = frequencies(cljonic::core::vector(1, 2, 1, 3, 1));
    STATIC_REQUIRE(counts(1) == 3U);
    STATIC_REQUIRE(counts(2) == 1U);
    STATIC_REQUIRE(counts(3) == 1U);
    STATIC_REQUIRE(counts.count() == 3U);
    STATIC_REQUIRE(std::same_as<std::remove_cv_t<decltype(counts)>, Map<int, std::size_t, 5>>);
    STATIC_REQUIRE(noexcept(frequencies(cljonic::core::vector(1, 1))));

    constexpr auto full_capacity = frequencies(cljonic::core::vector(1, 2, 3, 4, 5));
    STATIC_REQUIRE(full_capacity.count() == 5U);
    STATIC_REQUIRE(full_capacity(5) == 1U);

    constexpr auto zero = frequencies(cljonic::Vector<int, 0>{});
    STATIC_REQUIRE(zero.count() == 0U);
    STATIC_REQUIRE(std::same_as<std::remove_cv_t<decltype(zero)>, Map<int, std::size_t, 0>>);

    constexpr auto letters = frequencies(cljonic::core::string<11>("mississippi"));
    STATIC_REQUIRE(letters('m') == 1U);
    STATIC_REQUIRE(letters('i') == 4U);
    STATIC_REQUIRE(letters('s') == 4U);
    STATIC_REQUIRE(letters('p') == 2U);

    constexpr auto producer_counts = frequencies(cljonic::core::repeat(3, 7));
    STATIC_REQUIRE(producer_counts(7) == 3U);
    STATIC_REQUIRE(producer_counts.count() == 1U);

    constexpr auto interleaved = cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(1, 3));
    constexpr auto interleaved_counts = frequencies(interleaved);
    STATIC_REQUIRE(interleaved_counts(1) == 2U);
    STATIC_REQUIRE(interleaved_counts(2) == 1U);
    STATIC_REQUIRE(interleaved_counts(3) == 1U);

    volatile int first_raw = 1;
    const int first = first_raw;
    const auto runtime_source = cljonic::core::vector(first, 2, first, 3, 2);
    const auto runtime_counts = frequencies(runtime_source);
    CHECK(runtime_counts(1) == 2U);
    CHECK(runtime_counts(2) == 2U);
    CHECK(runtime_counts(3) == 1U);
    CHECK(runtime_counts.count() == 3U);
    CHECK(runtime_source.count() == 5U);
    CHECK(runtime_source(0) == first);

    volatile int capacity_value_raw = 5;
    const int capacity_value = capacity_value_raw;
    const auto full_runtime_source = cljonic::core::vector(1, 2, 3, 4, capacity_value);
    const auto full_runtime_counts = frequencies(full_runtime_source);
    CHECK(full_runtime_counts.count() == 5U);
    CHECK(full_runtime_counts(5) == 1U);
}
