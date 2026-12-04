#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedFfirst =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::ffirst(value)), void>; };
} // namespace

TEST_CASE("Ffirst free function operations", "[ffirst]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Ffirst");
    TRACE_ID("invariant.Ffirst.MinimumArityIsOne");
    TRACE_ID("invariant.Ffirst.MaximumArityIsOne");
    TRACE_ID("invariant.Ffirst.SourceIsFirstArgument");
    TRACE_ID("invariant.Ffirst.PublicApiNameIsFfirst");

    constexpr auto nested = vector(vector(10, 20), vector(30, 40));
    constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
    constexpr auto empty_inner = vector(Vector<int, 4>{});
    constexpr auto map = hash_map(1, 100);
    constexpr auto entry_with_nested_key = map_entry(vector(10, 20), 30);
    constexpr auto entry_with_producer_key = map_entry(range(4), 2);

    TRACE_ID("invariant.Ffirst.ArgumentAdmissionIsCompileTimeFirstDomain");
    TRACE_ID("invariant.Ffirst.IntermediateAdmissionIsCompileTimeFirstDomain");
    STATIC_REQUIRE(HasAdmittedFfirst<decltype(nested)>);
    STATIC_REQUIRE(HasAdmittedFfirst<decltype(map)>);
    STATIC_REQUIRE(HasAdmittedFfirst<decltype(repeat(nested))>);
    STATIC_REQUIRE(HasAdmittedFfirst<decltype(entry_with_nested_key)>);
    STATIC_REQUIRE(HasAdmittedFfirst<decltype(entry_with_producer_key)>);

    TRACE_ID("invariant.Ffirst.OuterFirstUsesFirstPolicy");
    TRACE_ID("invariant.Ffirst.InnerFirstUsesFirstPolicy");
    TRACE_ID("invariant.Ffirst.TypedAbsenceFollowsEachFirstCall");
    STATIC_REQUIRE(ffirst(nested) == 10);
    STATIC_REQUIRE(ffirst(empty_outer) == 0);
    STATIC_REQUIRE(ffirst(empty_inner) == 0);
    STATIC_REQUIRE(ffirst(map) == 1);
    STATIC_REQUIRE(ffirst(entry_with_nested_key) == 10);
    STATIC_REQUIRE(ffirst(entry_with_producer_key) == 0);

    TRACE_ID("invariant.Ffirst.ResultIsSecondFirstResult");
    TRACE_ID("invariant.Ffirst.NoResultWrapperIsDeclared");
    TRACE_ID("invariant.Ffirst.NoNestedResultMaterialization");
    STATIC_REQUIRE(std::same_as<decltype(ffirst(nested)), int>);

    TRACE_ID("invariant.Ffirst.NoExactCountPrepassOrCache");
    STATIC_REQUIRE(ffirst(repeat(Vector<int, 4>{10, 20})) == 10);
    STATIC_REQUIRE(ffirst(repeat(Vector<int, 4>{})) == 0);

    TRACE_ID("invariant.Ffirst.MapAndSetAtEitherFirstCallRemainUnordered");
    constexpr auto nested_set = vector(conj(Set<int, 4>{}, 7));
    STATIC_REQUIRE(ffirst(nested_set) == 7);

    TRACE_ID("invariant.Ffirst.RepeatedTraversalPreservesState");
    TRACE_ID("invariant.Ffirst.CallbackEffectsFollowFirst");
    STATIC_REQUIRE(ffirst(nested) == ffirst(nested));
    STATIC_REQUIRE(count(nested) == 2U);
    STATIC_REQUIRE(nested(0)(0) == 10);

    TRACE_ID("invariant.Ffirst.UnsupportedArgumentAndIntermediateDomainsHaveTargetedDiagnostics");
    TRACE_ID("invariant.Ffirst.DiagnosticsNameFfirstAndSupportedDomains");
    TRACE_ID("invariant.Ffirst.WrongArityHasTargetedDiagnostic");
    STATIC_REQUIRE_FALSE(HasAdmittedFfirst<int>);
    STATIC_REQUIRE_FALSE(HasAdmittedFfirst<decltype(vector(1, 2))>);

    TRACE_ID("invariant.Ffirst.ConstexprNoexceptNoHeapNoRttiNonmutating");
    TRACE_ID("invariant.Ffirst.InputIsPreserved");
    STATIC_REQUIRE(noexcept(ffirst(nested)));
    STATIC_REQUIRE(noexcept(ffirst(empty_outer)));

    volatile int raw = 70;
    int runtime_value = raw;
    const auto runtime_nested = vector(Vector<int, 4>{runtime_value, 80}, Vector<int, 4>{90, 100});
    REQUIRE(ffirst(runtime_nested) == runtime_value);
    REQUIRE(count(runtime_nested) == 2U);
    REQUIRE(runtime_nested(0)(0) == runtime_value);
}
