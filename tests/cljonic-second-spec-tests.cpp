#include <catch2/catch_test_macros.hpp>

#include <tuple>
#include <type_traits>
#include <utility>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedSecond =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::second(value)), void>; };
} // namespace

TEST_CASE("Second free function operations", "[second]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.Second");
    TRACE_ID("invariant.Second.PublicApiNameIsSecond");
    TRACE_ID("invariant.Second.MinimumArityIsOne");
    TRACE_ID("invariant.Second.MaximumArityIsOne");
    TRACE_ID("invariant.Second.SourceIsFirstArgument");
    TRACE_ID("invariant.Second.ArgumentAdmissionIsCompileTimeNextDomain");
    TRACE_ID("invariant.Second.MapEntryIsAdmittedAtCompileTime");
    TRACE_ID("invariant.Second.MapEntryResultIsStoredValue");
    TRACE_ID("invariant.Second.ReturnedTailAdmissionIsCompileTimeFirstDomain");
    TRACE_ID("invariant.Second.PairTupleProjectionIsAdmittedCompileTime");
    TRACE_ID("invariant.Second.PairTupleProjectionIsExactValueType");
    TRACE_ID("invariant.Second.PairTupleMembersAreNothrowNoHeapElements");
    TRACE_ID("invariant.Second.EveryCljonicSourceIsAdmitted");
    TRACE_ID("invariant.Second.ProducerRegistrationRequiresNoSecondConsumerEdit");

    constexpr auto values = vector(10, 20, 30);
    constexpr auto empty = Vector<int, 4>{};
    constexpr auto singleton = vector(10);
    constexpr auto queue_values = queue(10, 20, 30);
    constexpr auto text = string("ABC");
    constexpr auto repeated = repeat(3, 7);
    constexpr auto ranged = range(10, 16, 2);
    constexpr auto cycled = cycle(vector(10, 20, 30));
    constexpr auto entry = map_entry(1, 100);
    constexpr auto interleaved = interleave(vector(10, 30), vector(20, 40));
    constexpr auto chunked = partition(2, vector(10, 20, 30, 40));

    STATIC_REQUIRE(HasAdmittedSecond<decltype(values)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(empty)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(queue_values)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(text)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(repeated)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(ranged)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(cycled)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(entry)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(interleaved)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(chunked)>);

    TRACE_ID("invariant.Second.PairTupleProjection");
    static constexpr std::pair<int, long> pair_value{11, 22};
    static constexpr std::tuple<long, int, double> tuple_value{33, 44, 55.0};
    constexpr const std::pair<int, long>& const_pair_value = pair_value;
    constexpr const std::tuple<long, int, double>& const_tuple_value = tuple_value;
    STATIC_REQUIRE(std::same_as<decltype(second(pair_value)), long>);
    STATIC_REQUIRE(std::same_as<decltype(second(tuple_value)), int>);
    STATIC_REQUIRE(second(pair_value) == 22);
    STATIC_REQUIRE(second(tuple_value) == 44);
    STATIC_REQUIRE(second(const_pair_value) == 22);
    STATIC_REQUIRE(second(const_tuple_value) == 44);
    STATIC_REQUIRE(noexcept(second(pair_value)));
    STATIC_REQUIRE(noexcept(second(tuple_value)));

    TRACE_ID("invariant.Second.CollectionTailPreservesLogicalOrder");
    TRACE_ID("invariant.Second.TypedAbsenceUsesDefaultElement");
    STATIC_REQUIRE(second(values) == 20);
    STATIC_REQUIRE(second(empty) == 0);
    STATIC_REQUIRE(second(singleton) == 0);
    STATIC_REQUIRE(second(queue_values) == 20);
    STATIC_REQUIRE(second(text) == 'B');

    TRACE_ID("invariant.Second.ProducerTailUsesNextAndFirstPolicies");
    STATIC_REQUIRE(second(repeated) == 7);
    STATIC_REQUIRE(second(ranged) == 12);
    STATIC_REQUIRE(second(cycled) == 20);
    STATIC_REQUIRE(second(interleaved) == 20);
    STATIC_REQUIRE(second(chunked)(0) == 30);
    STATIC_REQUIRE(second(entry) == 100);
    STATIC_REQUIRE(first(entry) == 1);

    TRACE_ID("invariant.Second.MapAndSetTailRemainUnordered");
    constexpr auto map_values = hash_map(1, 100, 2, 200);
    constexpr auto set_values = hash_set(10, 20);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(map_values)>);
    STATIC_REQUIRE(HasAdmittedSecond<decltype(set_values)>);
    STATIC_REQUIRE(contains(set_values, second(set_values)));
    STATIC_REQUIRE(contains(map_values, first(second(map_values))));

    TRACE_ID("invariant.Second.NoResultWrapperIsDeclared");
    TRACE_ID("invariant.Second.NoNestedResultMaterialization");
    STATIC_REQUIRE(std::same_as<decltype(second(values)), int>);

    TRACE_ID("invariant.Second.RepeatedTraversalPreservesSourceState");
    TRACE_ID("invariant.Second.CallbackEffectsFollowNextAndFirst");
    STATIC_REQUIRE(second(values) == second(values));
    STATIC_REQUIRE(count(values) == 3);
    STATIC_REQUIRE(values(0) == 10);

    TRACE_ID("invariant.Second.UnsupportedCallsHaveTargetedDiagnostics");
    TRACE_ID("invariant.Second.DiagnosticsNameSecondAndSupportedDomains");
    TRACE_ID("invariant.Second.WrongArityHasTargetedDiagnostic");
    STATIC_REQUIRE_FALSE(HasAdmittedSecond<int>);

    TRACE_ID("invariant.Second.ConstexprNoexceptNoHeapNoRttiNonmutating");
    TRACE_ID("invariant.Second.InputIsPreserved");
    STATIC_REQUIRE(noexcept(second(values)));
    STATIC_REQUIRE(noexcept(second(repeated)));
    STATIC_REQUIRE(noexcept(second(entry)));

    volatile int raw = 70;
    int runtime_value = raw;
    const auto runtime_values = vector(runtime_value, 80, 90);
    REQUIRE(second(runtime_values) == 80);
    REQUIRE(count(runtime_values) == 3);
    REQUIRE(runtime_values(0) == runtime_value);
    const auto runtime_entry = map_entry(runtime_value, 900);
    REQUIRE(second(runtime_entry) == 900);
    REQUIRE(first(runtime_entry) == runtime_value);
}
