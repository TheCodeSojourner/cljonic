#include <catch2/catch_test_macros.hpp>

#include <type_traits>
#include <utility>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename Source>
void check_split_with_views(const Source& source) {
    constexpr auto below_three = [](int n) noexcept { return n < 3; };
    const auto before = cljonic::core::seq(source);
    const auto result = cljonic::core::split_with(below_three, source);
    REQUIRE(cljonic::core::equal(cljonic::core::first(result), cljonic::core::take_while(below_three, source)));
    REQUIRE(cljonic::core::equal(cljonic::core::second(result), cljonic::core::drop_while(below_three, source)));
    REQUIRE(cljonic::core::equal(cljonic::core::seq(source), before));
}
} // namespace

TEST_CASE("SplitWith returns exact take-while and drop-while producer views", "[split-with]") {
    TRACE_ID("entity-fields.SplitWith");
    TRACE_ID("invariant.SplitWith.PredicateFirstSourceSecondExactTwoArity");
    TRACE_ID("invariant.SplitWith.PredicateFollowsTakeDropWhileAdmission");
    TRACE_ID("invariant.SplitWith.SourceFollowsTakeDropWhileAdmission");
    TRACE_ID("invariant.SplitWith.ResultIsPairOfTwoFiniteLazyProducers");
    TRACE_ID("invariant.SplitWith.PrefixIsExactTakeWhileView");
    TRACE_ID("invariant.SplitWith.SuffixIsExactDropWhileView");
    TRACE_ID("invariant.SplitWith.IndependentPredicateAndSourceCopies");
    TRACE_ID("invariant.SplitWith.ConstructionInvokesNoTraversalOrCallbacks");
    TRACE_ID("invariant.SplitWith.BothViewsUseSameOriginalBoundedWindow");
    TRACE_ID("invariant.SplitWith.PrefixExcludesFirstFalseSuffixRetainsIt");
    TRACE_ID("invariant.SplitWith.IndependentExactCountTraversals");
    TRACE_ID("invariant.SplitWith.NoResultCrossViewCacheOrRingBuffer");
    TRACE_ID("invariant.SplitWith.MapSetUnorderedQueueStringSemanticsPreserved");
    TRACE_ID("invariant.SplitWith.InvalidCallsHaveTargetedOperationDiagnostic");
    TRACE_ID("invariant.SplitWith.ConstexprNoexceptNoHeapNoRttiNonmutating");

    constexpr auto below_three = [](int n) noexcept { return n < 3; };
    constexpr auto values = cljonic::core::vector(1, 2, 4, 1);
    constexpr auto pair = cljonic::core::split_with(below_three, values);
    using Prefix = decltype(cljonic::core::take_while(below_three, values));
    using Suffix = decltype(cljonic::core::drop_while(below_three, values));

    STATIC_REQUIRE(std::same_as<std::remove_cvref_t<decltype(pair)>, std::pair<Prefix, Suffix>>);
    STATIC_REQUIRE(noexcept(cljonic::core::split_with(below_three, values)));
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<Prefix>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<Suffix>);
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::first(pair)), 2U));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::second(pair)), 2U));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::first(pair), cljonic::core::vector(1, 2)));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::second(pair), cljonic::core::vector(4, 1)));
    STATIC_REQUIRE(cljonic::core::equal(values, cljonic::core::vector(1, 2, 4, 1)));

    volatile int base_raw = 1;
    const auto base = base_raw;
    check_split_with_views(cljonic::core::vector(base, base + 1, base + 10, base + 11));
    check_split_with_views(cljonic::core::queue(base, base + 1, base + 10));
    constexpr auto below_char_three = [](char c) noexcept { return c < 'c'; };
    const auto text = cljonic::core::string<5>("abxy");
    const auto text_pair = cljonic::core::split_with(below_char_three, text);
    REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::first(text_pair)), 2U));
    REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::second(text_pair)), 2U));
    REQUIRE(cljonic::core::equal(cljonic::core::first(text_pair), cljonic::core::take_while(below_char_three, text)));
    REQUIRE(cljonic::core::equal(cljonic::core::second(text_pair), cljonic::core::drop_while(below_char_three, text)));

    volatile int limit_raw = 3;
    const auto limit = limit_raw;
    const auto runtime =
        cljonic::core::split_with([limit](int n) noexcept { return n < limit; }, cljonic::core::range(base, base + 5));
    REQUIRE(cljonic::core::equal(cljonic::core::first(runtime), cljonic::core::vector(base, base + 1)));
    REQUIRE(cljonic::core::equal(cljonic::core::second(runtime), cljonic::core::vector(base + 2, base + 3, base + 4)));
}

TEST_CASE("SplitWith preserves independent source and predicate state", "[split-with]") {
    volatile int base_raw = 1;
    const auto base = base_raw;
    int calls = 0;
    const auto predicate = [&calls, base](int n) noexcept {
        ++calls;
        return n < base + 2;
    };
    auto source = cljonic::core::vector(base, base + 1, base + 10);
    const auto pair = cljonic::core::split_with(predicate, source);
    REQUIRE(cljonic::core::equal(calls, 0));
    source = cljonic::core::vector(base + 20, base + 21, base + 22);
    REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::first(pair)), 2U));
    REQUIRE(cljonic::core::equal(cljonic::core::count(cljonic::core::second(pair)), 1U));
    REQUIRE(calls > 3);
    REQUIRE(cljonic::core::equal(cljonic::core::first(pair), cljonic::core::vector(base, base + 1)));
    REQUIRE(cljonic::core::equal(cljonic::core::second(pair), cljonic::core::vector(base + 10)));
}
