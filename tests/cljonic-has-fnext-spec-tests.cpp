#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedHasFnext =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::has_fnext(value)), void>; };
} // namespace

TEST_CASE("has_fnext reports observable fnext result presence", "[has_fnext]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.HasFnext");
    TRACE_ID("invariant.HasFnext.PublicApiNameIsHasFnext");
    TRACE_ID("invariant.HasFnext.MinimumArityIsOne");
    TRACE_ID("invariant.HasFnext.MaximumArityIsOne");
    TRACE_ID("invariant.HasFnext.ArgumentAdmissionIsCompileTimeNextDomain");
    TRACE_ID("invariant.HasFnext.ReturnsBoolean");

    constexpr auto values = vector(10, 20, 30);
    constexpr auto empty = Vector<int, 4>{};
    constexpr auto singleton = vector(10);
    constexpr auto queue_values = queue(10, 20);
    constexpr auto text = string("AB");
    constexpr auto repeated = repeat(3, 7);
    constexpr auto ranged = range(10, 16, 2);
    constexpr auto cycled = cycle(vector(10, 20));

    STATIC_REQUIRE(HasAdmittedHasFnext<decltype(values)>);
    STATIC_REQUIRE(HasAdmittedHasFnext<decltype(repeated)>);
    STATIC_REQUIRE(std::same_as<decltype(has_fnext(values)), bool>);
    STATIC_REQUIRE(has_fnext(values));
    STATIC_REQUIRE_FALSE(has_fnext(empty));
    STATIC_REQUIRE_FALSE(has_fnext(singleton));
    STATIC_REQUIRE(has_fnext(queue_values));
    STATIC_REQUIRE(has_fnext(text));
    STATIC_REQUIRE(has_fnext(repeated));
    STATIC_REQUIRE(has_fnext(ranged));
    STATIC_REQUIRE(has_fnext(cycled));

    TRACE_ID("invariant.HasFnext.CollectionEmptyOrSingletonReturnsFalse");
    TRACE_ID("invariant.HasFnext.ProducerUsesNextTailPresence");
    TRACE_ID("invariant.HasFnext.NoExactCountPrepass");
    TRACE_ID("invariant.HasFnext.NoCompleteMaterialization");
    TRACE_ID("invariant.HasFnext.TypedAbsenceIsNotObservation");

    constexpr auto map_values = hash_map(1, 100, 2, 200);
    constexpr auto set_values = hash_set(10, 20);
    STATIC_REQUIRE(HasAdmittedHasFnext<decltype(map_values)>);
    STATIC_REQUIRE(HasAdmittedHasFnext<decltype(set_values)>);
    STATIC_REQUIRE(has_fnext(map_values) == has_next(map_values));
    STATIC_REQUIRE(has_fnext(set_values) == has_next(set_values));

    TRACE_ID("invariant.HasFnext.MapAndSetRemainUnordered");
    TRACE_ID("invariant.HasFnext.RepeatedTraversalPreservesSourceState");
    TRACE_ID("invariant.HasFnext.CallbackEffectsFollowNext");
    STATIC_REQUIRE(has_fnext(values) == has_fnext(values));
    STATIC_REQUIRE(count(values) == 3);
    STATIC_REQUIRE(values(0) == 10);

    auto callback_calls = 0;
    const auto producer = repeatedly(2, [&callback_calls]() noexcept {
        ++callback_calls;
        return 7;
    });
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        REQUIRE_FALSE(has_fnext(producer));
        REQUIRE(callback_calls == 0);
    } else {
        REQUIRE(has_fnext(producer));
        REQUIRE(callback_calls >= 1);
    }

    TRACE_ID("invariant.HasFnext.ConstexprWhenSupported");
    TRACE_ID("invariant.HasFnext.NoHeapAllocation");
    TRACE_ID("invariant.HasFnext.NoExceptions");
    TRACE_ID("invariant.HasFnext.NoRtti");
    TRACE_ID("invariant.HasFnext.NonMutating");
    TRACE_ID("invariant.HasFnext.UnsupportedDomainsHaveTargetedDiagnostic");
    TRACE_ID("invariant.HasFnext.WrongArityHasTargetedDiagnostic");
    STATIC_REQUIRE(noexcept(has_fnext(values)));
    STATIC_REQUIRE(noexcept(has_fnext(repeated)));
    STATIC_REQUIRE_FALSE(HasAdmittedHasFnext<int>);

    volatile int raw = 70;
    int runtime_value = raw;
    const auto runtime_values = vector(runtime_value, 80, 90);
    REQUIRE(has_fnext(runtime_values));
    REQUIRE(count(runtime_values) == 3);
    REQUIRE(runtime_values(0) == runtime_value);
}
