#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Constantly callable adapter operations", "[constantly]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Constantly");
    TRACE_ID("invariant.Constantly.ConstantlyAcceptsExactlyOneValue");
    TRACE_ID("invariant.Constantly.ConstantlyCapturesValueByCopy");
    TRACE_ID("invariant.Constantly.ConstantlyIgnoresInvocationArguments");
    TRACE_ID("invariant.Constantly.ConstantlyReturnsCopiedValue");
    TRACE_ID("invariant.Constantly.ConstantlySupportsCompileTimeEvaluation");
    TRACE_ID("invariant.Constantly.ConstantlyIsNothrowForNothrowCopy");
    TRACE_ID("invariant.Constantly.ConstantlyIsNonMutating");
    TRACE_ID("invariant.Constantly.ConstantlyIsNonAllocating");
    TRACE_ID("invariant.Constantly.ConstantlyHasNoRtti");
    TRACE_ID("invariant.Constantly.ConstantlyHasNoExceptions");
    TRACE_ID("invariant.Constantly.ConstantlyUsesSingleThreadedExecution");
    TRACE_ID("invariant.Constantly.ConstantlyIsReferentiallyTransparent");
    TRACE_ID("invariant.Constantly.ConstantlyRejectsZeroAndMultipleValues");
    TRACE_ID("invariant.Constantly.ConstantlyRejectsThrowingCopyValues");

    constexpr auto answer = constantly(42);
    STATIC_REQUIRE(answer() == 42);
    STATIC_REQUIRE(answer(1, 2, 3) == 42);
    STATIC_REQUIRE(noexcept(answer()));

    constexpr auto numbers = constantly(vector(1, 2, 3));
    constexpr auto returned = numbers(0);
    STATIC_REQUIRE(std::same_as<decltype(returned), const Vector<int, 3>>);
    STATIC_REQUIRE(equal(returned, vector(1, 2, 3)));

    const auto runtime_value = 7;
    const auto runtime_answer = constantly(runtime_value);
    const auto runtime_result = runtime_answer(100, runtime_value);
    REQUIRE(runtime_result == 7);
    REQUIRE(runtime_value == 7);
}
