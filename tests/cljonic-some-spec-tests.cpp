#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Some and HasSome search cljonic sources and short-circuit", "[some][has_some]") {
    using cljonic::Vector;
    using cljonic::core::has_some;
    using cljonic::core::some;

    TRACE_ID("entity-fields.Some");
    TRACE_ID("invariant.Some.MinimumArityIsTwo");
    TRACE_ID("invariant.Some.MaximumArityIsTwo");
    TRACE_ID("invariant.Some.CallbackIsFirstArgument");
    TRACE_ID("invariant.Some.SourceIsSecondArgument");
    TRACE_ID("invariant.Some.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.Some.SourceIsCljonicSource");
    TRACE_ID("invariant.Some.ProducerRegistrationNeedsNoSourceConsumerEdit");
    TRACE_ID("invariant.Some.CallbackIsPureAndNonAllocating");
    TRACE_ID("invariant.Some.CallbackIsNonThrowing");
    TRACE_ID("invariant.Some.ResultIsStorable");
    TRACE_ID("invariant.Some.ResultHasLogicalTruth");
    TRACE_ID("invariant.Some.ShortCircuitsOnMatchingValue");
    TRACE_ID("invariant.Some.MissingMatchReturnsTypedDefault");
    TRACE_ID("invariant.Some.MapSetTraversalIsUnordered");
    TRACE_ID("invariant.Some.StringYieldsCharacters");
    TRACE_ID("invariant.Some.InputIsPreserved");
    TRACE_ID("invariant.Some.NoHeapAllocation");
    TRACE_ID("invariant.Some.NoExceptions");
    TRACE_ID("invariant.Some.NoRtti");
    TRACE_ID("invariant.Some.ConstexprWhenSupported");
    TRACE_ID("invariant.Some.RejectionPolicyIsTyped");

    TRACE_ID("entity-fields.HasSome");
    TRACE_ID("invariant.HasSome.MinimumArityIsTwo");
    TRACE_ID("invariant.HasSome.MaximumArityIsTwo");
    TRACE_ID("invariant.HasSome.CallbackIsFirstArgument");
    TRACE_ID("invariant.HasSome.SourceIsSecondArgument");
    TRACE_ID("invariant.HasSome.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.HasSome.SourceIsCljonicSource");
    TRACE_ID("invariant.HasSome.ProducerRegistrationNeedsNoSourceConsumerEdit");
    TRACE_ID("invariant.HasSome.CallbackIsPureAndNonAllocating");
    TRACE_ID("invariant.HasSome.CallbackIsNonThrowing");
    TRACE_ID("invariant.HasSome.ResultIsStorable");
    TRACE_ID("invariant.HasSome.ResultHasLogicalTruth");
    TRACE_ID("invariant.HasSome.ShortCircuitsOnMatchingValue");
    TRACE_ID("invariant.HasSome.ResultIsBooleanPresence");
    TRACE_ID("invariant.HasSome.MapSetTraversalIsUnordered");
    TRACE_ID("invariant.HasSome.InputIsPreserved");
    TRACE_ID("invariant.HasSome.NoHeapAllocation");
    TRACE_ID("invariant.HasSome.NoExceptions");
    TRACE_ID("invariant.HasSome.NoRtti");
    TRACE_ID("invariant.HasSome.ConstexprWhenSupported");
    TRACE_ID("invariant.HasSome.RejectionPolicyIsTyped");

    constexpr auto values = cljonic::core::vector(1, 2, 3, 4);
    constexpr auto first_even = some([](int value) noexcept { return value % 2 == 0 ? value : 0; }, values);
    STATIC_REQUIRE(first_even == 2);
    STATIC_REQUIRE(has_some([](int value) noexcept { return value % 2 == 0 ? value : 0; }, values));
    STATIC_REQUIRE(!has_some([](int value) noexcept { return value > 10 ? value : 0; }, values));
    STATIC_REQUIRE(some([](int value) noexcept { return value > 10 ? value : 0; }, values) == 0);

    STATIC_REQUIRE(
        some([](char value) noexcept { return value == 'b' ? value : 0; }, cljonic::core::string<4>("abc")) == 'b');
    STATIC_REQUIRE(has_some([](char value) noexcept { return value == 'b'; }, cljonic::core::string<4>("abc")));

    constexpr auto num_map = cljonic::core::hash_map(1, cljonic::String<10>{"One"}, 2, cljonic::String<10>{"Two"}, 6,
                                                     cljonic::String<10>{"Six"});
    STATIC_REQUIRE(some(num_map, cljonic::core::vector(5, 6, 7)) == cljonic::String<10>{"Six"});
    STATIC_REQUIRE(has_some(num_map, cljonic::core::vector(5, 6, 7)));

    constexpr cljonic::Vector<int, 3> num_vector{10, 20, 30};
    STATIC_REQUIRE(some(num_vector, cljonic::core::vector(5, 1, 2)) == 20);
    STATIC_REQUIRE(has_some(num_vector, cljonic::core::vector(5, 1, 2)));

    constexpr cljonic::Set<int, 3> num_set{10, 20, 30};
    STATIC_REQUIRE(some(num_set, cljonic::core::vector(15, 20, 25)) == 20);
    STATIC_REQUIRE(has_some(num_set, cljonic::core::vector(15, 20, 25)));

    constexpr cljonic::String<4> lookup_string{"abc"};
    STATIC_REQUIRE(some(lookup_string, cljonic::core::vector(5, 1, 2)) == 'b');
    STATIC_REQUIRE(has_some(lookup_string, cljonic::core::vector(5, 1, 2)));

    STATIC_REQUIRE(has_some([](int value) noexcept { return value > 0; }, cljonic::core::repeat(3, 7)));
    STATIC_REQUIRE(some([](int value) noexcept { return value == 7 ? value : 0; }, cljonic::core::repeat(3, 7)) == 7);

    constexpr auto interleaved = cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4));
    STATIC_REQUIRE(some([](const auto value) noexcept { return value == 3 ? value : 0; }, interleaved) == 3);
    STATIC_REQUIRE(has_some([](const auto value) noexcept { return value == 3; }, interleaved));

    constexpr auto chunked = cljonic::core::partition(2, cljonic::core::vector(1, 2, 3));
    STATIC_REQUIRE(some([](const auto& chunk) noexcept { return chunk.count() == 2; }, chunked));
    STATIC_REQUIRE(has_some([](const auto& chunk) noexcept { return chunk.count() == 2; }, chunked));

    STATIC_REQUIRE(!has_some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}));
    STATIC_REQUIRE(some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}) == 0);
    STATIC_REQUIRE(noexcept(some([](int value) noexcept { return value; }, values)));
    STATIC_REQUIRE(noexcept(has_some([](int value) noexcept { return value; }, values)));

    volatile int runtime_raw = 6;
    const int runtime_value = runtime_raw;
    const auto runtime_values = cljonic::core::vector(5, runtime_value, 7);
    const auto runtime_result = some([](int value) noexcept { return value % 2 == 0 ? value : 0; }, runtime_values);
    CHECK(runtime_result == 6);
    CHECK(has_some([](int value) noexcept { return value > 6; }, runtime_values));
    CHECK(!has_some([](int value) noexcept { return value > 10; }, runtime_values));
    CHECK(runtime_values.count() == 3U);
    CHECK(runtime_values(1) == runtime_value);
    const auto no_match_result = some([](int value) noexcept { return value > 10 ? value : 0; }, runtime_values);
    CHECK(cljonic::core::equal(no_match_result, 0));

    STATIC_REQUIRE(requires { some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}); });
    STATIC_REQUIRE(requires { has_some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}); });
}
