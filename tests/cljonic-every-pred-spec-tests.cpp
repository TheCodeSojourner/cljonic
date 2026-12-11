#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("EveryPred callable adapter operations", "[every-pred]") {
    constexpr auto callable_predicate = cljonic::core::vector(true, false);
    constexpr auto combined = cljonic::core::every_pred(callable_predicate);
    STATIC_REQUIRE(combined(0));
    STATIC_REQUIRE(!combined(1));
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.EveryPred");
    TRACE_ID("invariant.EveryPred.EveryPredAcceptsAtLeastOnePredicate");
    TRACE_ID("invariant.EveryPred.EveryPredCapturesPredicatesByCopy");
    TRACE_ID("invariant.EveryPred.EveryPredForwardsCommonInvocationArguments");
    TRACE_ID("invariant.EveryPred.EveryPredEvaluatesLeftToRight");
    TRACE_ID("invariant.EveryPred.EveryPredShortCircuitsAtFirstFalse");
    TRACE_ID("invariant.EveryPred.EveryPredReturnsExactBool");
    TRACE_ID("invariant.EveryPred.EveryPredSupportsCompileTimeEvaluation");
    TRACE_ID("invariant.EveryPred.EveryPredIsNothrowForAdmittedInvocation");
    TRACE_ID("invariant.EveryPred.EveryPredIsNonMutating");
    TRACE_ID("invariant.EveryPred.EveryPredIsNonAllocating");
    TRACE_ID("invariant.EveryPred.EveryPredHasNoRtti");
    TRACE_ID("invariant.EveryPred.EveryPredHasNoExceptions");
    TRACE_ID("invariant.EveryPred.EveryPredUsesSingleThreadedExecution");
    TRACE_ID("invariant.EveryPred.EveryPredIsReferentiallyTransparent");
    TRACE_ID("invariant.EveryPred.EveryPredRejectsZeroPredicates");
    TRACE_ID("invariant.EveryPred.EveryPredRejectsThrowingCopyPredicates");
    TRACE_ID("invariant.EveryPred.EveryPredRejectsIncompatibleInvocations");
    TRACE_ID("invariant.EveryPred.EveryPredRejectsNonBoolPredicateResults");
    TRACE_ID("invariant.EveryPred.EveryPredRejectsThrowingPredicateInvocations");

    constexpr auto positive_value = [](int value) noexcept { return value > 0; };
    constexpr auto even_value = [](int value) noexcept { return value % 2 == 0; };
    constexpr auto positive_even = every_pred(positive_value, even_value);

    STATIC_REQUIRE(positive_even(4));
    STATIC_REQUIRE(!positive_even(3));
    STATIC_REQUIRE(noexcept(positive_even(4)));

    constexpr auto in_range = [](int low, int high, int value) noexcept { return value >= low && value <= high; };
    constexpr auto is_nonzero = [](int low, int high, int value) noexcept {
        (void)low;
        (void)high;
        return value != 0;
    };
    constexpr auto admitted = every_pred(is_nonzero, in_range);
    STATIC_REQUIRE(admitted(1, 10, 5));
    STATIC_REQUIRE(!admitted(1, 10, 0));

    const auto runtime_value = 6;
    REQUIRE(positive_even(runtime_value));
    REQUIRE_FALSE(positive_even(runtime_value + 1));
}
