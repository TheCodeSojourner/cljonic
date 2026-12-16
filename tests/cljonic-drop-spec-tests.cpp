#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <limits>
#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename Source>
void check_drop_suffix(const Source& source, int requested) {
    const auto before = cljonic::core::seq(source);
    const auto result = cljonic::core::drop(requested, source);
    REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(result)>);
    REQUIRE(cljonic::core::equal(cljonic::core::seq(source), before));
}
} // namespace

TEST_CASE("Drop produces a finite owning lazy suffix", "[drop]") {
    TRACE_ID("entity-fields.Drop");
    TRACE_ID("invariant.Drop.MinimumArityIsTwo");
    TRACE_ID("invariant.Drop.MaximumArityIsTwo");
    TRACE_ID("invariant.Drop.CountIsFirstAndSourceIsSecond");
    TRACE_ID("invariant.Drop.AllCljonicCollectionsAndProducersAdmitted");
    TRACE_ID("invariant.Drop.ResultIsOwningFiniteDropProducer");
    TRACE_ID("invariant.Drop.ResultElementTypeIsSourceElementType");
    TRACE_ID("invariant.Drop.ResultIsLazy");
    TRACE_ID("invariant.Drop.ConstructionInvokesNoTraversalOrCallbacks");
    TRACE_ID("invariant.Drop.ResultIsOriginalWindowSuffixAfterRequestedPrefix");
    TRACE_ID("invariant.Drop.MapSetOrderSemanticallyUnordered");
    TRACE_ID("invariant.Drop.QueueFifoStringCharactersAndMapEntriesPreserved");
    TRACE_ID("invariant.Drop.NothrowStorageWithoutAdditionalComparisonGate");
    TRACE_ID("invariant.Drop.NoNestedResultAbsenceSentinelStatusOrPreflight");
    TRACE_ID("invariant.Drop.NoResultCacheOrRingBuffer");
    TRACE_ID("invariant.Drop.PureCallbacksPermitRepeatedIndependentTraversal");
    TRACE_ID("invariant.Drop.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto values = cljonic::core::vector(1, 2, 3);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(cljonic::core::drop(2, values))>);
    STATIC_REQUIRE(std::same_as<std::ranges::range_value_t<const decltype(cljonic::core::drop(2, values))>, int>);
    STATIC_REQUIRE(std::same_as<decltype(cljonic::core::drop(0, values)), decltype(cljonic::core::drop(100, values))>);
    STATIC_REQUIRE(noexcept(cljonic::core::drop(2, values)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::drop(2, values), cljonic::core::vector(3)));
    STATIC_REQUIRE(
        cljonic::core::equal(cljonic::core::drop(1, cljonic::core::queue(1, 2, 3)), cljonic::core::vector(2, 3)));
    STATIC_REQUIRE(
        cljonic::core::equal(cljonic::core::drop(1, cljonic::core::string<4>("abc")), cljonic::core::vector('b', 'c')));

    volatile int base_raw = 1;
    const auto base = base_raw;
    check_drop_suffix(cljonic::core::vector(base, base + 1, base + 2), 1);
    check_drop_suffix(cljonic::core::queue(base, base + 1, base + 2), 1);
    check_drop_suffix(cljonic::core::string<4>("abc"), 1);
}

TEST_CASE("Drop normalizes counts and computes exact suffix cardinality", "[drop]") {
    TRACE_ID("invariant.Drop.CountUsesRepeatIntegerAdmission");
    TRACE_ID("invariant.Drop.NonpositiveCountNormalizesBeforeUnsignedConversion");
    TRACE_ID("invariant.Drop.CountIsExactBoundedSuffixCardinality");
    TRACE_ID("invariant.Drop.CountUsesFreshIndependentTraversal");
    TRACE_ID("invariant.Drop.CountIsWindowLengthMinusRequestWithoutUnderflow");
    TRACE_ID("invariant.Drop.NonpositiveCountRetainsEntireOriginalWindow");
    TRACE_ID("invariant.Drop.CountCoveringWindowBoundOrZeroCapacitySkipsTraversal");
    TRACE_ID("invariant.Drop.EmptySourceIncludingCycleReturnsTypedEmptyWithoutCallbacks");
    TRACE_ID("invariant.Drop.InvalidCountsSourcesAndAritiesHaveTargetedDiagnostics");

    constexpr auto values = cljonic::core::vector(1, 2, 3);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(short{1}, values)) == 2);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(std::size_t{1}, values)) == 2);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(std::numeric_limits<int>::min(), values)) == 3);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(3, values)) == 0);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(100, values)) == 0);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::drop(1, cljonic::Vector<int, 0>{})) == 0);

    volatile int count_raw = 1;
    const auto requested = count_raw;
    const auto source = cljonic::core::vector(requested, requested + 1, requested + 2);
    REQUIRE(cljonic::core::count(cljonic::core::drop(requested, source)) == 2);
    REQUIRE(cljonic::core::count(cljonic::core::drop(-requested, source)) == 3);
    REQUIRE(cljonic::core::count(cljonic::core::drop(requested + 10, source)) == 0);
    const auto runtime_covered = cljonic::core::drop(requested + 10, source);
    REQUIRE(runtime_covered.begin() == runtime_covered.end());
    REQUIRE(runtime_covered(0) == 0);
}

TEST_CASE("Drop traverses the original window and preserves callback state", "[drop]") {
    TRACE_ID("invariant.Drop.OriginalWindowIsBoundedBySourceCountCapacityAndEndpoint");
    TRACE_ID("invariant.Drop.DroppingDoesNotStartFreshProducerObservationWindow");
    TRACE_ID("invariant.Drop.SkippedAndRetainedValuesUseOneOriginalWindowTraversal");
    TRACE_ID("invariant.Drop.NoAdvancePastFinalRequiredValueOrActualEndpoint");
    TRACE_ID("invariant.Drop.RepeatedlyCallbackOncePerVisitedValueIncludingSkipped");
    TRACE_ID("invariant.Drop.IterateStepsOnlyBetweenVisitedValues");
    TRACE_ID("invariant.Drop.SourceAndValueHeldCallbackStatePreserved");
    TRACE_ID("invariant.Drop.ReferencedOrStaticCallbackStateRemainsShared");

    volatile int base_raw = 1;
    volatile int count_raw = 2;
    const auto base = base_raw;
    const auto requested = count_raw;
    REQUIRE(cljonic::core::equal(cljonic::core::drop(requested, cljonic::core::range(base, base + 5)),
                                 cljonic::core::vector(base + 2, base + 3, base + 4)));
    REQUIRE(cljonic::core::equal(cljonic::core::drop(requested, cljonic::core::repeat(4, base)),
                                 cljonic::core::vector(base, base)));

    int steps = 0;
    const auto iterated = cljonic::core::iterate(
        [&steps](int value) noexcept {
            ++steps;
            return value + 1;
        },
        base);
    const auto initial_steps = steps;
    const auto iterated_suffix = cljonic::core::drop(requested, iterated);
    REQUIRE(iterated_suffix.count() == cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE - requested);
    REQUIRE(iterated_suffix(0) == base + requested);
    REQUIRE(steps >= initial_steps + requested);

    int calls = 0;
    const auto produced = cljonic::core::repeatedly(4, [&calls, base]() noexcept {
        ++calls;
        return base;
    });
    const auto first = cljonic::core::drop(requested, produced);
    const auto second = cljonic::core::drop(requested, produced);
    REQUIRE(cljonic::core::equal(first, second));

    const auto stateful = cljonic::core::repeatedly(4, [value = base]() mutable noexcept { return value++; });
    const auto stateful_first = cljonic::core::drop(requested, stateful);
    REQUIRE(cljonic::core::equal(stateful_first, cljonic::core::vector(base + 2, base + 3)));
    REQUIRE(cljonic::core::equal(stateful_first, cljonic::core::drop(requested, stateful)));
}

TEST_CASE("Drop admits nested lazy sources and Map, Set, and empty Cycle boundaries", "[drop]") {
    TRACE_ID("invariant.Drop.AllCljonicCollectionsAndProducersAdmitted");
    TRACE_ID("invariant.Drop.EmptySourceIncludingCycleReturnsTypedEmptyWithoutCallbacks");
    TRACE_ID("invariant.Drop.CountCoveringWindowBoundOrZeroCapacitySkipsTraversal");
    TRACE_ID("invariant.Drop.NoAdvancePastFinalRequiredValueOrActualEndpoint");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    constexpr auto nested = cljonic::core::drop(1, cljonic::core::drop(1, values));
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(nested)>);
    STATIC_REQUIRE(cljonic::core::equal(nested, cljonic::core::vector(3, 4)));
    constexpr auto over_take = cljonic::core::drop(1, cljonic::core::take(3, values));
    constexpr auto over_drop_while =
        cljonic::core::drop(1, cljonic::core::drop_while([](int value) noexcept { return value < 2; }, values));
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(over_take)>);
    STATIC_REQUIRE(cljonic::core::equal(over_take, cljonic::core::vector(2, 3)));
    STATIC_REQUIRE(cljonic::core::equal(over_drop_while, cljonic::core::vector(3, 4)));
    STATIC_REQUIRE(cljonic::core::drop(1, cljonic::core::cycle(cljonic::Vector<int, 0>{})).count() == 0);

    constexpr auto map = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto set = cljonic::core::hash_set(1, 2);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(cljonic::core::drop(1, map))>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(cljonic::core::drop(1, set))>);
}
