#include <catch2/catch_test_macros.hpp>

#include <limits>
#include <type_traits>
#include <utility>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename Source>
void check_split_at_views(const Source& source, int requested) {
    const auto before = cljonic::core::seq(source);
    const auto result = cljonic::core::split_at(requested, source);
    REQUIRE(result.first.count() == std::min<std::size_t>(requested, source.count()));
    REQUIRE(result.second.count() == source.count() - result.first.count());
    REQUIRE(cljonic::core::equal(result.first, cljonic::core::take(requested, source)));
    REQUIRE(cljonic::core::equal(result.second, cljonic::core::drop(requested, source)));
    REQUIRE(cljonic::core::equal(cljonic::core::seq(source), before));
}
} // namespace

TEST_CASE("SplitAt returns a pair of exact take and drop views", "[split-at]") {
    TRACE_ID("entity-fields.SplitAt");
    TRACE_ID("invariant.SplitAt.MinimumArityIsTwo");
    TRACE_ID("invariant.SplitAt.MaximumArityIsTwo");
    TRACE_ID("invariant.SplitAt.CountIsFirstAndSourceIsSecond");
    TRACE_ID("invariant.SplitAt.AllCljonicSourcesAdmitted");
    TRACE_ID("invariant.SplitAt.CountUsesTakeDropAdmission");
    TRACE_ID("invariant.SplitAt.ResultIsPairOfTwoFiniteProducers");
    TRACE_ID("invariant.SplitAt.PrefixIsExactTakeView");
    TRACE_ID("invariant.SplitAt.SuffixIsExactDropView");
    TRACE_ID("invariant.SplitAt.IndependentSourceCopies");
    TRACE_ID("invariant.SplitAt.ConstructionInvokesNoTraversalOrCallbacks");
    TRACE_ID("invariant.SplitAt.BothViewsUseSameOriginalWindow");
    TRACE_ID("invariant.SplitAt.PrefixExactCount");
    TRACE_ID("invariant.SplitAt.SuffixExactCount");
    TRACE_ID("invariant.SplitAt.NoResultCrossViewCacheOrRingBuffer");
    TRACE_ID("invariant.SplitAt.MapSetUnorderedQueueStringMapEntryPreserved");
    TRACE_ID("invariant.SplitAt.NothrowStorageWithoutAdditionalComparisonGate");
    TRACE_ID("invariant.SplitAt.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    using Prefix = decltype(cljonic::core::take(2, values));
    using Suffix = decltype(cljonic::core::drop(2, values));
    STATIC_REQUIRE(std::same_as<decltype(cljonic::core::split_at(2, values)), std::pair<Prefix, Suffix>>);
    STATIC_REQUIRE(noexcept(cljonic::core::split_at(2, values)));
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<Prefix>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<Suffix>);
    STATIC_REQUIRE(std::same_as<std::ranges::range_value_t<const Prefix>, int>);
    STATIC_REQUIRE(std::same_as<std::ranges::range_value_t<const Suffix>, int>);

    constexpr auto pair = cljonic::core::split_at(2, values);
    constexpr auto prefix = cljonic::core::first(pair);
    constexpr auto suffix = cljonic::core::second(pair);
    STATIC_REQUIRE(prefix.count() == 2);
    STATIC_REQUIRE(suffix.count() == 2);
    STATIC_REQUIRE(cljonic::core::equal(prefix, cljonic::core::vector(1, 2)));
    STATIC_REQUIRE(cljonic::core::equal(suffix, cljonic::core::vector(3, 4)));
    STATIC_REQUIRE(
        std::same_as<std::remove_cvref_t<decltype(prefix)>, cljonic::core::TakeProducer<int, cljonic::Vector<int, 4>>>);
    STATIC_REQUIRE(
        std::same_as<std::remove_cvref_t<decltype(suffix)>, cljonic::core::DropProducer<int, cljonic::Vector<int, 4>>>);
    STATIC_REQUIRE(cljonic::core::equal(values, cljonic::core::vector(1, 2, 3, 4)));

    volatile int base_raw = 1;
    const auto base = base_raw;
    check_split_at_views(cljonic::core::vector(base, base + 1, base + 2), 2);
    check_split_at_views(cljonic::core::queue(base, base + 1, base + 2), 1);
    check_split_at_views(cljonic::core::string<4>("abc"), 2);

    auto source = cljonic::core::vector(base, base + 1, base + 2);
    const auto independent = cljonic::core::split_at(2, source);
    source = cljonic::core::vector(base + 10, base + 11, base + 12);
    REQUIRE(cljonic::core::equal(independent.first, cljonic::core::vector(base, base + 1)));
    REQUIRE(cljonic::core::equal(independent.second, cljonic::core::vector(base + 2)));
}

TEST_CASE("SplitAt normalizes counts and preserves source-window boundaries", "[split-at]") {
    TRACE_ID("invariant.SplitAt.CountUsesTakeDropAdmission");
    TRACE_ID("invariant.SplitAt.PrefixExactCount");
    TRACE_ID("invariant.SplitAt.SuffixExactCount");
    TRACE_ID("invariant.SplitAt.NegativeCountNormalizesToZero");
    TRACE_ID("invariant.SplitAt.CountBeyondWindowHasCompletePrefixAndEmptySuffix");
    TRACE_ID("invariant.SplitAt.ShortSourceHasCompletePrefixAndEmptySuffix");
    TRACE_ID("invariant.SplitAt.InvalidCountsSourcesAndAritiesHaveTargetedDiagnostics");

    constexpr auto values = cljonic::core::vector(1, 2, 3);
    constexpr auto negative = cljonic::core::split_at(-1, values);
    STATIC_REQUIRE(negative.first.count() == 0);
    STATIC_REQUIRE(negative.second.count() == 3);
    STATIC_REQUIRE(cljonic::core::equal(negative.second, values));
    constexpr auto beyond = cljonic::core::split_at(10, values);
    STATIC_REQUIRE(cljonic::core::equal(beyond.first, values));
    STATIC_REQUIRE(beyond.second.count() == 0);
    constexpr auto short_source = cljonic::core::split_at(5, cljonic::core::vector(1, 2));
    STATIC_REQUIRE(cljonic::core::equal(short_source.first, cljonic::core::vector(1, 2)));
    STATIC_REQUIRE(short_source.second.count() == 0);
    STATIC_REQUIRE(cljonic::core::split_at(short{1}, values).first.count() == 1);
    STATIC_REQUIRE(cljonic::core::split_at(std::size_t{2}, values).second.count() == 1);
    STATIC_REQUIRE(cljonic::core::split_at(1, cljonic::Vector<int, 0>{}).first.count() == 0);
    STATIC_REQUIRE(cljonic::core::split_at(1, cljonic::Vector<int, 0>{}).second.count() == 0);

    constexpr auto unbounded = cljonic::core::split_at(2, cljonic::core::repeat(7));
    STATIC_REQUIRE(unbounded.first.count() == 2);
    STATIC_REQUIRE(unbounded.second.count() == cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE - 2);
    STATIC_REQUIRE(cljonic::core::equal(unbounded.first, cljonic::core::vector(7, 7)));
}

TEST_CASE("SplitAt admits nested sources and preserves callback state", "[split-at]") {
    TRACE_ID("invariant.SplitAt.AllCljonicSourcesAdmitted");
    TRACE_ID("invariant.SplitAt.IndependentFreshTraversal");
    TRACE_ID("invariant.SplitAt.CallbackStatePreserved");
    TRACE_ID("invariant.SplitAt.ConstructionInvokesNoTraversalOrCallbacks");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    constexpr auto nested = cljonic::core::split_at(2, cljonic::core::take(3, values));
    STATIC_REQUIRE(cljonic::core::equal(nested.first, cljonic::core::vector(1, 2)));
    STATIC_REQUIRE(cljonic::core::equal(nested.second, cljonic::core::vector(3)));

    volatile int base_raw = 1;
    const auto base = base_raw;
    int calls = 0;
    const auto produced = cljonic::core::repeatedly(4, [&calls, base]() noexcept {
        ++calls;
        return base + calls;
    });
    const auto callback_pair = cljonic::core::split_at(2, produced);
    REQUIRE(calls == 0);
    REQUIRE(callback_pair.first.count() == 2);
    REQUIRE(calls >= 2);
    REQUIRE(callback_pair.second.count() == 2);

    const auto stateful = cljonic::core::repeatedly(4, [value = base]() mutable noexcept { return value++; });
    const auto stateful_pair = cljonic::core::split_at(2, stateful);
    REQUIRE(cljonic::core::equal(stateful_pair.first, cljonic::core::vector(base, base + 1)));
    REQUIRE(cljonic::core::equal(stateful_pair.second, cljonic::core::vector(base + 2, base + 3)));
    REQUIRE(cljonic::core::equal(stateful_pair.first, cljonic::core::split_at(2, stateful).first));

    constexpr auto map = cljonic::core::hash_map(1, 10, 2, 20);
    constexpr auto set = cljonic::core::hash_set(1, 2);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(cljonic::core::split_at(1, map).first)>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(cljonic::core::split_at(1, set).second)>);
}
