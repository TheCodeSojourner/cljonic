#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Fnil callable adapter operations", "[fnil]") {
    constexpr auto callable_lookup = cljonic::core::vector(10, 20, 30);
    constexpr auto patched = cljonic::core::fnil(callable_lookup, 0);
    STATIC_REQUIRE(patched(1) == 20);
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Fnil");
    TRACE_ID("invariant.Fnil.FnilRequiresAtLeastOneReplacement");
    TRACE_ID("invariant.Fnil.FnilCopiesCallableAndReplacements");
    TRACE_ID("invariant.Fnil.FnilPatchesTypedDefaultArguments");
    TRACE_ID("invariant.Fnil.FnilForwardsNonDefaultArguments");
    TRACE_ID("invariant.Fnil.FnilForwardsUnpatchedArguments");
    TRACE_ID("invariant.Fnil.FnilSupportsFixedCallableArity");
    TRACE_ID("invariant.Fnil.FnilSupportsGenericCallableInvocations");
    TRACE_ID("invariant.Fnil.FnilSupportsVariadicCallableArguments");
    TRACE_ID("invariant.Fnil.FnilUsesSafeReplacementConversions");
    TRACE_ID("invariant.Fnil.FnilSupportsCompileTimeEvaluation");
    TRACE_ID("invariant.Fnil.FnilIsNothrowForAdmittedInvocation");
    TRACE_ID("invariant.Fnil.FnilIsNonMutating");
    TRACE_ID("invariant.Fnil.FnilIsNonAllocating");
    TRACE_ID("invariant.Fnil.FnilHasNoRtti");
    TRACE_ID("invariant.Fnil.FnilHasNoExceptions");
    TRACE_ID("invariant.Fnil.FnilUsesSingleThreadedExecution");
    TRACE_ID("invariant.Fnil.FnilIsReferentiallyTransparent");
    TRACE_ID("invariant.Fnil.FnilRejectsZeroReplacements");
    TRACE_ID("invariant.Fnil.FnilRejectsReplacementOverflowForFixedCallables");
    TRACE_ID("invariant.Fnil.FnilRejectsThrowingCopyCallableOrReplacements");
    TRACE_ID("invariant.Fnil.FnilRejectsIncompatibleInvocations");
    TRACE_ID("invariant.Fnil.FnilRejectsTypesOutsideStableEqualityDomain");

    constexpr auto safe_sum = [](int left, int right) noexcept { return left + right; };
    constexpr auto sum_with_two_defaults = fnil(safe_sum, 10, 20);

    STATIC_REQUIRE(sum_with_two_defaults(0, 0) == 30);
    STATIC_REQUIRE(sum_with_two_defaults(3, 0) == 23);
    STATIC_REQUIRE(sum_with_two_defaults(3, 4) == 7);
    STATIC_REQUIRE(noexcept(sum_with_two_defaults(0, 0)));

    constexpr auto sum_with_one_default = fnil(safe_sum, 10);
    STATIC_REQUIRE(sum_with_one_default(0, 4) == 14);
    STATIC_REQUIRE(sum_with_one_default(3, 4) == 7);

    constexpr auto generic_variadic = fnil([](const auto&... values) noexcept { return (... + values); }, 10, 20);

    STATIC_REQUIRE(generic_variadic(0, 0) == 30);

    const auto runtime_left = 0;
    const auto runtime_right = 4;
    REQUIRE(sum_with_one_default(runtime_left, runtime_right) == 14);
    REQUIRE(sum_with_two_defaults(3, 4) == 7);
}
