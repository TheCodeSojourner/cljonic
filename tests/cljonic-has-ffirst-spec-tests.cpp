#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedHasFfirst =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::has_ffirst(value)), void>; };
} // namespace

TEST_CASE("has_ffirst reports observable nested first presence", "[has_ffirst]") {
    using namespace cljonic;
    using namespace cljonic::core;

    TRACE_ID("entity-fields.HasFfirst");
    TRACE_ID("invariant.HasFfirst.PublicApiNameIsHasFfirst");
    TRACE_ID("invariant.HasFfirst.MinimumArityIsOne");
    TRACE_ID("invariant.HasFfirst.MaximumArityIsOne");
    TRACE_ID("invariant.HasFfirst.ArgumentUsesFirstAdmission");
    TRACE_ID("invariant.HasFfirst.IntermediateUsesFirstAdmission");
    TRACE_ID("invariant.HasFfirst.ReturnsBoolean");
    TRACE_ID("invariant.HasFfirst.TrueOnlyWhenBothAccessesObserveValues");

    constexpr auto nested = vector(vector(10, 20));
    constexpr auto empty_outer = Vector<Vector<int, 4>, 2>{};
    constexpr auto empty_inner = vector(Vector<int, 0>{});
    constexpr auto entry_with_nested_key = map_entry(vector(10, 20), 30);
    constexpr auto entry_with_empty_key = map_entry(Vector<int, 0>{}, 30);
    constexpr auto entry_with_producer_key = map_entry(repeat(1, 5), 30);
    constexpr auto intermediate_map_entry = vector(map_entry(1, 2));
    constexpr auto outer_producer = repeatedly(1, []() noexcept { return vector(10, 20); });
    constexpr auto empty_outer_producer = repeatedly(0, []() noexcept { return vector(10, 20); });
    constexpr auto inner_producer = vector(repeat(2, 10));
    constexpr auto empty_inner_producer = vector(repeat(0, 10));

    TRACE_ID("invariant.HasFfirst.MissingOuterValueReturnsFalse");
    TRACE_ID("invariant.HasFfirst.MissingInnerValueReturnsFalse");
    TRACE_ID("invariant.HasFfirst.TypedDefaultIsNotAnObservation");
    STATIC_REQUIRE(std::same_as<decltype(has_ffirst(nested)), bool>);
    STATIC_REQUIRE(has_ffirst(nested));
    STATIC_REQUIRE(has_ffirst(intermediate_map_entry));
    STATIC_REQUIRE_FALSE(has_ffirst(empty_outer));
    STATIC_REQUIRE_FALSE(has_ffirst(empty_inner));
    STATIC_REQUIRE(has_ffirst(entry_with_nested_key));
    STATIC_REQUIRE_FALSE(has_ffirst(entry_with_empty_key));
    STATIC_REQUIRE(has_ffirst(entry_with_producer_key) == (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE > 0U));
    STATIC_REQUIRE(has_ffirst(outer_producer) == (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE > 0U));
    STATIC_REQUIRE_FALSE(has_ffirst(empty_outer_producer));
    STATIC_REQUIRE(has_ffirst(inner_producer) == (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE > 0U));
    STATIC_REQUIRE_FALSE(has_ffirst(empty_inner_producer));

    TRACE_ID("invariant.HasFfirst.CollectionCombinesOuterPresenceAndValueAccess");
    TRACE_ID("invariant.HasFfirst.ProducerCombinesOuterPresenceAndValueObservation");
    TRACE_ID("invariant.HasFfirst.MapEntryKeyIsPresent");
    TRACE_ID("invariant.HasFfirst.MapEntryKeyPresenceIsChecked");
    TRACE_ID("invariant.HasFfirst.InnerPresenceUsesHasFirst");
    TRACE_ID("invariant.HasFfirst.ProducerEffectsFollowFirst");
    TRACE_ID("invariant.HasFfirst.NoCountOrMaterialization");
    TRACE_ID("invariant.HasFfirst.MapAndSetRemainUnordered");
    TRACE_ID("invariant.HasFfirst.PreservesOwnedState");

    auto callback_calls = 0;
    const auto callback_outer = repeatedly(1, [&callback_calls]() noexcept {
        ++callback_calls;
        return vector(1, 2);
    });
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        REQUIRE_FALSE(has_ffirst(callback_outer));
        REQUIRE(callback_calls == 0);
    } else {
        REQUIRE(has_ffirst(callback_outer));
        REQUIRE(callback_calls == 1);
    }

    auto outer_predicate_calls = 0;
    const auto callback_prefix = take_while(
        [&outer_predicate_calls](const Vector<int, 2>&) noexcept {
            ++outer_predicate_calls;
            return true;
        },
        vector(vector(1, 2)));
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        REQUIRE_FALSE(has_ffirst(callback_prefix));
        REQUIRE(outer_predicate_calls == 0);
    } else {
        REQUIRE(has_ffirst(callback_prefix));
        REQUIRE(outer_predicate_calls == 1);
    }

    TRACE_ID("invariant.HasFfirst.ConstexprWhenSupported");
    TRACE_ID("invariant.HasFfirst.NoHeapAllocation");
    TRACE_ID("invariant.HasFfirst.NoExceptions");
    TRACE_ID("invariant.HasFfirst.NoRtti");
    TRACE_ID("invariant.HasFfirst.NonMutating");
    TRACE_ID("invariant.HasFfirst.UnsupportedDomainsHaveTargetedDiagnostic");
    TRACE_ID("invariant.HasFfirst.WrongArityHasTargetedDiagnostic");
    STATIC_REQUIRE(noexcept(has_ffirst(nested)));
    STATIC_REQUIRE_FALSE(HasAdmittedHasFfirst<int>);
    STATIC_REQUIRE_FALSE(HasAdmittedHasFfirst<Vector<int, 2>>);
    STATIC_REQUIRE_FALSE(HasAdmittedHasFfirst<MapEntry<int, int>>);
    STATIC_REQUIRE(HasAdmittedHasFfirst<decltype(nested)>);
    STATIC_REQUIRE(HasAdmittedHasFfirst<decltype(entry_with_nested_key)>);
    STATIC_REQUIRE(HasAdmittedHasFfirst<decltype(outer_producer)>);

    auto empty_runtime_calls = 0;
    const auto empty_runtime_producer = repeatedly(0, [&empty_runtime_calls]() noexcept {
        ++empty_runtime_calls;
        return vector(40, 50);
    });
    REQUIRE_FALSE(has_ffirst(empty_runtime_producer));
    REQUIRE(empty_runtime_calls == 0);

    auto runtime_calls = 0;
    const auto runtime_producer = repeatedly(1, [&runtime_calls]() noexcept {
        ++runtime_calls;
        return vector(40, 50);
    });
    if constexpr (CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE == 0U) {
        REQUIRE_FALSE(has_ffirst(runtime_producer));
        REQUIRE(runtime_calls == 0);
    } else {
        REQUIRE(has_ffirst(runtime_producer));
        REQUIRE(runtime_calls == 1);
    }
}
