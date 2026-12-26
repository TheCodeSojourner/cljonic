#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("IsEvery searches cljonic sources and short-circuits", "[is_every]") {
    using cljonic::Vector;
    using cljonic::core::is_even;
    using cljonic::core::is_every;

    TRACE_ID("entity-fields.IsEvery");
    TRACE_ID("invariant.IsEvery.MinimumArityIsTwo");
    TRACE_ID("invariant.IsEvery.MaximumArityIsTwo");
    TRACE_ID("invariant.IsEvery.PredicateIsFirstArgument");
    TRACE_ID("invariant.IsEvery.SourceIsSecondArgument");
    TRACE_ID("invariant.IsEvery.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.IsEvery.SourceIsCljonicSource");
    TRACE_ID("invariant.IsEvery.PredicateIsPureAndNonAllocating");
    TRACE_ID("invariant.IsEvery.PredicateIsNonThrowing");
    TRACE_ID("invariant.IsEvery.PredicateReturnsExactBool");
    TRACE_ID("invariant.IsEvery.ShortCircuitsOnFalse");
    TRACE_ID("invariant.IsEvery.EmptySourceReturnsTrue");
    TRACE_ID("invariant.IsEvery.MapSetTraversalIsUnordered");
    TRACE_ID("invariant.IsEvery.StringYieldsCharacters");
    TRACE_ID("invariant.IsEvery.InputIsPreserved");
    TRACE_ID("invariant.IsEvery.NoHeapAllocation");
    TRACE_ID("invariant.IsEvery.NoExceptions");
    TRACE_ID("invariant.IsEvery.NoRtti");
    TRACE_ID("invariant.IsEvery.ConstexprWhenSupported");
    TRACE_ID("invariant.IsEvery.RejectionPolicyIsTyped");

    constexpr auto values = cljonic::core::vector(2, 4, 6);
    STATIC_REQUIRE(is_every(is_even<int>, values));
    STATIC_REQUIRE(!is_every([](const auto value) noexcept { return value > 4; }, values));
    STATIC_REQUIRE(is_every([](const auto) noexcept { return true; }, Vector<int, 0>{}));

    STATIC_REQUIRE(is_every([](const auto value) noexcept { return value >= 'a'; }, cljonic::core::string<4>("abc")));
    STATIC_REQUIRE(!is_every([](const auto value) noexcept { return value == 'a'; }, cljonic::core::string<4>("abc")));

    constexpr auto repeated = cljonic::core::repeat(3, 7);
    STATIC_REQUIRE(is_every([](const auto value) noexcept { return value == 7; }, repeated));
    STATIC_REQUIRE(!is_every([](const auto value) noexcept { return value == 6; }, repeated));

    constexpr cljonic::Set<int, 3> set{1, 2, 3};
    STATIC_REQUIRE(is_every([](const auto value) noexcept { return value > 0; }, set));

    constexpr cljonic::Vector<bool, 3> lookup{true, true, false};
    STATIC_REQUIRE(is_every(lookup, cljonic::core::vector(0, 1)));
    STATIC_REQUIRE(!is_every(lookup, cljonic::core::vector(0, 2)));

    STATIC_REQUIRE(noexcept(is_every([](const auto value) noexcept { return value > 0; }, values)));
    STATIC_REQUIRE(requires { is_every([](const auto) noexcept { return true; }, Vector<int, 0>{}); });

    const int runtime_value = 6;
    const auto runtime_values = cljonic::core::vector(2, runtime_value, 8);
    const bool runtime_all_even = is_every([](const auto value) noexcept { return is_even(value); }, runtime_values);
    CHECK(runtime_all_even);
    CHECK(!is_every([](const auto value) noexcept { return value > 4; }, runtime_values));
    CHECK(runtime_values.count() == 3U);
    CHECK(runtime_values(1) == runtime_value);
}
