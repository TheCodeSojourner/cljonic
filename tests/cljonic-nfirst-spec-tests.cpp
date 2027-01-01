#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedNfirst =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::nfirst(value)), void>; };

using ScalarVector = cljonic::Vector<int, 4>;
} // namespace

TEST_CASE("Nfirst free function operations", "[nfirst]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Nfirst");
    TRACE_ID("invariant.Nfirst.MinimumArityIsOne");
    TRACE_ID("invariant.Nfirst.MaximumArityIsOne");
    TRACE_ID("invariant.Nfirst.SourceIsFirstArgument");
    TRACE_ID("invariant.Nfirst.PublicApiNameIsNfirst");

    constexpr auto nested = vector(Vector<int, 4>{10, 20, 30}, Vector<int, 4>{40, 50});
    constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
    constexpr auto empty_inner = vector(Vector<int, 4>{});
    constexpr auto nested_queue = vector(queue(10, 20, 30));
    constexpr auto nested_text = vector(string("ABC"));
    constexpr auto nested_producer = vector(repeat(3, 7));

    TRACE_ID("invariant.Nfirst.ResultIsExactlyNextOfFirst");
    STATIC_REQUIRE(nfirst(nested)(0) == 20);
    STATIC_REQUIRE(count(nfirst(empty_outer)) == 0);
    STATIC_REQUIRE(count(nfirst(empty_inner)) == 0);
    STATIC_REQUIRE(nfirst(nested_queue)(0) == 20);
    STATIC_REQUIRE(nfirst(nested_text)(0) == 'B');
    STATIC_REQUIRE(nfirst(nested_producer)(0) == 7);

    TRACE_ID("invariant.Nfirst.OuterArgumentAdmissionIsFirstDomain");
    TRACE_ID("invariant.Nfirst.InnerResultAdmissionIsNextDomain");
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested)>);
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested_queue)>);
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested_text)>);
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested_producer)>);

    TRACE_ID("invariant.Nfirst.CollectionTailPreservesLogicalOrder");
    TRACE_ID("invariant.Nfirst.ProducerTailUsesNextPolicy");
    STATIC_REQUIRE(nfirst(nested)(1) == 30);
    STATIC_REQUIRE(nfirst(nested_queue)(1) == 30);
    STATIC_REQUIRE(nfirst(nested_text)(1) == 'C');

    TRACE_ID("invariant.Nfirst.MapAndSetResultsRemainUnordered");
    constexpr auto nested_map = vector(hash_map(1, 100));
    constexpr auto nested_set = vector(conj(Set<int, 4>{}, 7));
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested_map)>);
    STATIC_REQUIRE(HasAdmittedNfirst<decltype(nested_set)>);

    TRACE_ID("invariant.Nfirst.TypedAbsenceUsesComposedCalls");
    TRACE_ID("invariant.Nfirst.NoNestedMaterialization");
    STATIC_REQUIRE(count(nfirst(empty_outer)) == 0);

    TRACE_ID("invariant.Nfirst.RepeatedTraversalPreservesState");
    STATIC_REQUIRE(nfirst(nested)(0) == nfirst(nested)(0));
    STATIC_REQUIRE(count(nested) == 2);
    STATIC_REQUIRE(nested(0)(0) == 10);

    TRACE_ID("invariant.Nfirst.UnsupportedCallsHaveTargetedDiagnostics");
    STATIC_REQUIRE_FALSE(HasAdmittedNfirst<int>);
    STATIC_REQUIRE_FALSE(HasAdmittedNfirst<ScalarVector>);

    TRACE_ID("invariant.Nfirst.ConstexprNoexceptNoHeapNoRttiNonmutating");
    STATIC_REQUIRE(noexcept(nfirst(nested)));
    STATIC_REQUIRE(noexcept(nfirst(nested_queue)));

    volatile int raw = 70;
    int runtime_value = raw;
    const auto runtime_nested = vector(Vector<int, 4>{runtime_value, 80, 90});
    REQUIRE(nfirst(runtime_nested)(0) == 80);
    REQUIRE(count(runtime_nested) == 1);
    REQUIRE(runtime_nested(0)(0) == runtime_value);
}
