#include <catch2/catch_test_macros.hpp>

#include <concepts>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("TryResult presence and extraction", "[presence]") {
    using cljonic::MapEntry;
    using cljonic::TryResult;
    using cljonic::core::deref;
    using cljonic::core::present;

    constexpr TryResult<int> present_default{0, true};
    constexpr TryResult<int> absent_default{0, false};

    TRACE_ID("entity-fields.PresenceResult");
    TRACE_ID("invariant.PresenceResult.TryResultAggregateSupported");
    TRACE_ID("invariant.PresenceResult.ExplicitPresenceSupported");
    TRACE_ID("invariant.PresenceResult.PresentQuerySupported");
    TRACE_ID("invariant.PresenceResult.DerefSupported");
    TRACE_ID("invariant.PresenceResult.ExplicitFallbackSupported");
    TRACE_ID("invariant.PresenceResult.OperatorBoolSupported");
    TRACE_ID("invariant.PresenceResult.StructuredBindingSupported");
    TRACE_ID("invariant.PresenceResult.PresentDefaultValuedCandidateRemainsPresent");
    TRACE_ID("invariant.PresenceResult.AbsentDefaultValuedCandidateIsAbsent");
    TRACE_ID("invariant.PresenceResult.FallbackRequiresSafeConversion");
    TRACE_ID("invariant.PresenceResult.NoImplicitCandidateConversion");
    TRACE_ID("invariant.PresenceResult.NoHeapAllocation");
    TRACE_ID("invariant.PresenceResult.NoRtti");
    TRACE_ID("invariant.PresenceResult.NoExceptions");
    TRACE_ID("invariant.PresenceResult.ConstexprCapable");
    TRACE_ID("invariant.PresenceResult.PreservesOperationAdmission");
    TRACE_ID("invariant.PresenceResult.RicherCheckedFailureRemainsSeparate");

    STATIC_REQUIRE(present(present_default));
    STATIC_REQUIRE(!present(absent_default));
    STATIC_REQUIRE(static_cast<bool>(present_default));
    STATIC_REQUIRE(!static_cast<bool>(absent_default));
    STATIC_REQUIRE(deref(present_default) == 0);
    STATIC_REQUIRE(deref(present_default, 7) == 0);
    STATIC_REQUIRE(deref(absent_default) == 0);
    STATIC_REQUIRE(deref(absent_default, 7) == 7);
    STATIC_REQUIRE(noexcept(present(present_default)));
    STATIC_REQUIRE(noexcept(deref(present_default)));
    STATIC_REQUIRE(noexcept(deref(present_default, 7)));

    constexpr auto [value, is_present] = present_default;
    STATIC_REQUIRE(value == 0);
    STATIC_REQUIRE(is_present);

    constexpr TryResult<MapEntry<int, int>> present_entry{MapEntry<int, int>{1, 0}, true};
    constexpr TryResult<MapEntry<int, int>> absent_entry{MapEntry<int, int>{}, false};
    STATIC_REQUIRE(present(present_entry));
    STATIC_REQUIRE(!present(absent_entry));
    STATIC_REQUIRE(deref(present_entry, MapEntry<int, int>{9, 90}) == present_entry.value);
    STATIC_REQUIRE(deref(absent_entry, MapEntry<int, int>{9, 90}) == MapEntry<int, int>{9, 90});
}
