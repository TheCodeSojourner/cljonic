#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedFnext =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::fnext(value)), void>; };
} // namespace

TEST_CASE("Fnext free function operations", "[fnext]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Fnext");
    TRACE_ID("invariant.Fnext.PublicApiNameIsFnext");
    TRACE_ID("invariant.Fnext.MinimumArityIsOne");
    TRACE_ID("invariant.Fnext.MaximumArityIsOne");
    TRACE_ID("invariant.Fnext.SourceIsFirstArgument");
    TRACE_ID("invariant.Fnext.ArgumentAdmissionIsCompileTimeNextDomain");
    TRACE_ID("invariant.Fnext.ReturnedTailAdmissionIsCompileTimeFirstDomain");

    constexpr auto values = vector(10, 20, 30);
    constexpr auto empty = Vector<int, 4>{};
    constexpr auto singleton = vector(10);
    constexpr auto queue_values = queue(10, 20, 30);
    constexpr auto text = string("ABC");
    constexpr auto repeated = repeat(3, 7);
    constexpr auto ranged = range(10, 16, 2);
    constexpr auto cycled = cycle(vector(10, 20, 30));

    STATIC_REQUIRE(HasAdmittedFnext<decltype(values)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(empty)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(queue_values)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(text)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(repeated)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(ranged)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(cycled)>);

    TRACE_ID("invariant.Fnext.CollectionTailPreservesLogicalOrder");
    TRACE_ID("invariant.Fnext.TypedAbsenceUsesDefaultElement");
    STATIC_REQUIRE(equal(fnext(values), 20));
    STATIC_REQUIRE(equal(fnext(empty), 0));
    STATIC_REQUIRE(equal(fnext(singleton), 0));
    STATIC_REQUIRE(equal(fnext(queue_values), 20));
    STATIC_REQUIRE(equal(fnext(text), 'B'));

    TRACE_ID("invariant.Fnext.ProducerTailUsesNextAndFirstPolicies");
    STATIC_REQUIRE(equal(fnext(repeated), 7));
    STATIC_REQUIRE(equal(fnext(ranged), 12));
    STATIC_REQUIRE(equal(fnext(cycled), 20));

    TRACE_ID("invariant.Fnext.MapAndSetTailRemainUnordered");
    constexpr auto map_values = hash_map(1, 100, 2, 200);
    constexpr auto set_values = hash_set(10, 20);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(map_values)>);
    STATIC_REQUIRE(HasAdmittedFnext<decltype(set_values)>);
    STATIC_REQUIRE(contains(map_values, first(fnext(map_values))));
    STATIC_REQUIRE(contains(set_values, fnext(set_values)));

    TRACE_ID("invariant.Fnext.NoResultWrapperIsDeclared");
    TRACE_ID("invariant.Fnext.NoNestedResultMaterialization");
    STATIC_REQUIRE(std::same_as<decltype(fnext(values)), int>);

    TRACE_ID("invariant.Fnext.RepeatedTraversalPreservesSourceState");
    TRACE_ID("invariant.Fnext.CallbackEffectsFollowNextAndFirst");
    STATIC_REQUIRE(equal(fnext(values), fnext(values)));
    STATIC_REQUIRE(equal(count(values), 3U));
    STATIC_REQUIRE(equal(values(0), 10));

    TRACE_ID("invariant.Fnext.UnsupportedCallsHaveTargetedDiagnostics");
    TRACE_ID("invariant.Fnext.DiagnosticsNameFnextAndSupportedDomains");
    TRACE_ID("invariant.Fnext.WrongArityHasTargetedDiagnostic");
    STATIC_REQUIRE_FALSE(HasAdmittedFnext<int>);

    TRACE_ID("invariant.Fnext.ConstexprNoexceptNoHeapNoRttiNonmutating");
    TRACE_ID("invariant.Fnext.InputIsPreserved");
    STATIC_REQUIRE(noexcept(fnext(values)));
    STATIC_REQUIRE(noexcept(fnext(repeated)));

    volatile int raw = 70;
    int runtime_value = raw;
    const auto runtime_values = vector(runtime_value, 80, 90);
    REQUIRE(equal(fnext(runtime_values), 80));
    REQUIRE(equal(count(runtime_values), 3U));
    REQUIRE(equal(runtime_values(0), runtime_value));
}
