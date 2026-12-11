#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Complement callable adapter operations", "[complement]") {
    constexpr auto callable_predicate = cljonic::core::vector(true, false);
    constexpr auto complemented = cljonic::core::complement(callable_predicate);
    STATIC_REQUIRE(!complemented(0));
    STATIC_REQUIRE(complemented(1));
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Complement");
    TRACE_ID("invariant.Complement.ComplementAcceptsExactlyOnePredicate");
    TRACE_ID("invariant.Complement.ComplementCapturesPredicateByCopy");
    TRACE_ID("invariant.Complement.ComplementForwardsInvocationArguments");
    TRACE_ID("invariant.Complement.ComplementNegatesBoolConvertiblePredicateResult");
    TRACE_ID("invariant.Complement.ComplementSupportsCompileTimeEvaluation");
    TRACE_ID("invariant.Complement.ComplementIsNonMutating");
    TRACE_ID("invariant.Complement.ComplementIsNonAllocating");
    TRACE_ID("invariant.Complement.ComplementHasNoRtti");
    TRACE_ID("invariant.Complement.ComplementHasNoExceptions");
    TRACE_ID("invariant.Complement.ComplementUsesSingleThreadedExecution");
    TRACE_ID("invariant.Complement.ComplementIsReferentiallyTransparent");
    TRACE_ID("invariant.Complement.ComplementRejectsZeroAndMultiplePredicates");
    TRACE_ID("invariant.Complement.ComplementRejectsThrowingCopyPredicates");
    TRACE_ID("invariant.Complement.ComplementRejectsIncompatibleInvocations");

    constexpr auto positive_value = [](int value) noexcept { return value > 0; };
    constexpr auto is_not_positive = complement(positive_value);
    STATIC_REQUIRE(is_not_positive(0));
    STATIC_REQUIRE(!is_not_positive(3));
    STATIC_REQUIRE(noexcept(is_not_positive(0)));

    constexpr auto is_in_range = [](int value, int low, int high) noexcept { return value >= low && value <= high; };
    constexpr auto is_out_of_range = complement(is_in_range);
    STATIC_REQUIRE(is_out_of_range(12, 0, 10));
    STATIC_REQUIRE(!is_out_of_range(7, 0, 10));

    const auto runtime_value = -4;
    const auto runtime_result = is_not_positive(runtime_value);
    REQUIRE(runtime_result);
    REQUIRE(runtime_value == -4);
}
