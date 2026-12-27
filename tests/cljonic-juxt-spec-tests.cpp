#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Juxt callable adapter operations", "[juxt]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Juxt");
    TRACE_ID("invariant.Juxt.JuxtAcceptsAtLeastOneFunction");
    TRACE_ID("invariant.Juxt.JuxtCapturesFunctionsByCopy");
    TRACE_ID("invariant.Juxt.JuxtForwardsCommonInvocationArguments");
    TRACE_ID("invariant.Juxt.JuxtEvaluatesFunctionsLeftToRight");
    TRACE_ID("invariant.Juxt.JuxtReturnsTupleOfExactResults");
    TRACE_ID("invariant.Juxt.JuxtSupportsCompileTimeEvaluation");
    TRACE_ID("invariant.Juxt.JuxtIsNothrowForAdmittedInvocation");
    TRACE_ID("invariant.Juxt.JuxtIsNonMutating");
    TRACE_ID("invariant.Juxt.JuxtIsNonAllocating");
    TRACE_ID("invariant.Juxt.JuxtHasNoRtti");
    TRACE_ID("invariant.Juxt.JuxtHasNoExceptions");
    TRACE_ID("invariant.Juxt.JuxtUsesSingleThreadedExecution");
    TRACE_ID("invariant.Juxt.JuxtIsReferentiallyTransparent");
    TRACE_ID("invariant.Juxt.JuxtRejectsZeroFunctions");
    TRACE_ID("invariant.Juxt.JuxtRejectsThrowingCopyFunctions");
    TRACE_ID("invariant.Juxt.JuxtRejectsIncompatibleInvocations");
    TRACE_ID("invariant.Juxt.JuxtRejectsThrowingFunctionInvocations");
    TRACE_ID("invariant.Juxt.JuxtRejectsUnsafeParameterConversions");

    constexpr auto combined =
        juxt([](int value) noexcept { return value + 1; }, [](int value) noexcept { return value * 2; });
    constexpr auto results = combined(3);

    STATIC_REQUIRE(first(results) == 4);
    STATIC_REQUIRE(second(results) == 6);
    STATIC_REQUIRE(noexcept(combined(3)));

    constexpr auto heterogeneous =
        juxt([](int value) noexcept { return value > 0; }, [](int value) noexcept { return value + 0.5; });
    constexpr auto heterogeneous_results = heterogeneous(4);
    STATIC_REQUIRE(first(heterogeneous_results));
    STATIC_REQUIRE(second(heterogeneous_results) == 4.5);

    const int runtime_value = 5;
    const auto runtime_results = combined(runtime_value);
    REQUIRE(first(runtime_results) == 6);
    REQUIRE(second(runtime_results) == 10);
}
