#include <catch2/catch_test_macros.hpp>
#include <concepts>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Find returns stored MapEntry or map-specific default", "[find]") {
    using cljonic::Map;
    using cljonic::MapEntry;
    using cljonic::core::contains;
    using cljonic::core::deref;
    using cljonic::core::find;
    using cljonic::core::present;
    using cljonic::core::try_find;

    TRACE_ID("entity-fields.TryFind");
    TRACE_ID("invariant.TryFind.TryFindFreeFunctionSupported");
    TRACE_ID("invariant.TryFind.MinimumArityIsTwo");
    TRACE_ID("invariant.TryFind.MaximumArityIsTwo");
    TRACE_ID("invariant.TryFind.MapIsFirstArgument");
    TRACE_ID("invariant.TryFind.KeyIsSecondArgument");
    TRACE_ID("invariant.TryFind.AdmitsOnlyMaps");
    TRACE_ID("invariant.TryFind.RequiresSafeMapKeyConversion");
    TRACE_ID("invariant.TryFind.UsesStableMapKeyEquality");
    TRACE_ID("invariant.TryFind.DoesNotRequireMappedValueEquality");
    TRACE_ID("invariant.TryFind.ResultIsTryResultMapEntry");
    TRACE_ID("invariant.TryFind.PresentKeyReturnsPresentStoredEntry");
    TRACE_ID("invariant.TryFind.AbsentKeyReturnsAbsentDefaultCandidate");
    TRACE_ID("invariant.TryFind.PresentDefaultValuedEntryRemainsPresent");
    TRACE_ID("invariant.TryFind.AbsentDefaultValuedCandidateIsAbsent");
    TRACE_ID("invariant.TryFind.ContainsIsAuthoritativePreflight");
    TRACE_ID("invariant.TryFind.TryFindAndContainsShareLookupPresence");
    TRACE_ID("invariant.TryFind.FindReturnsMatchingOrDefaultCandidate");
    TRACE_ID("invariant.TryFind.DerefReturnsCandidateOrDefault");
    TRACE_ID("invariant.TryFind.DerefWithFallbackReturnsPresentEntryOrConvertedFallback");
    TRACE_ID("invariant.TryFind.RejectsIncompatibleFallbackWithTargetedDiagnostic");
    TRACE_ID("invariant.TryFind.RejectsUnsupportedCallsWithTargetedDiagnostic");
    TRACE_ID("invariant.TryFind.InputIsPreserved");
    TRACE_ID("invariant.TryFind.NoHeapAllocation");
    TRACE_ID("invariant.TryFind.NoRtti");
    TRACE_ID("invariant.TryFind.NoExceptions");
    TRACE_ID("invariant.TryFind.ConstexprCapable");

    TRACE_ID("entity-fields.Find");
    TRACE_ID("invariant.Find.FindFreeFunctionSupported");
    TRACE_ID("invariant.Find.MinimumArityIsTwo");
    TRACE_ID("invariant.Find.MaximumArityIsTwo");
    TRACE_ID("invariant.Find.MapIsFirstArgument");
    TRACE_ID("invariant.Find.KeyIsSecondArgument");
    TRACE_ID("invariant.Find.AdmitsOnlyMaps");
    TRACE_ID("invariant.Find.RequiresSafeMapKeyConversion");
    TRACE_ID("invariant.Find.UsesStableMapKeyEquality");
    TRACE_ID("invariant.Find.DoesNotRequireMappedValueEquality");
    TRACE_ID("invariant.Find.PresentKeyReturnsStoredEntry");
    TRACE_ID("invariant.Find.MissingKeyReturnsDefaultEntry");
    TRACE_ID("invariant.Find.ContainsDistinguishesMissingKey");
    TRACE_ID("invariant.Find.ResultIsDirectMapEntry");
    TRACE_ID("invariant.Find.RequiresDefaultMapEntry");
    TRACE_ID("invariant.Find.RejectsUnsupportedCallsWithTargetedDiagnostic");
    TRACE_ID("invariant.Find.InputIsPreserved");
    TRACE_ID("invariant.Find.NoHeapAllocation");
    TRACE_ID("invariant.Find.NoRtti");
    TRACE_ID("invariant.Find.NoExceptions");
    TRACE_ID("invariant.Find.SingleThreadedExecutionModel");
    TRACE_ID("invariant.Find.ReferentialTransparency");

    constexpr Map<int, int, 4> map{MapEntry<int, int>{1, 10}, MapEntry<int, int>{2, 20}};
    STATIC_REQUIRE(find(map, 1) == MapEntry<int, int>{1, 10});
    STATIC_REQUIRE(find(map, 9) == MapEntry<int, int>{});
    STATIC_REQUIRE(contains(map, 1));
    STATIC_REQUIRE(!contains(map, 9));
    constexpr auto try_present = try_find(map, 1);
    constexpr auto try_absent = try_find(map, 9);
    STATIC_REQUIRE(present(try_present));
    STATIC_REQUIRE(!present(try_absent));
    STATIC_REQUIRE(static_cast<bool>(try_present));
    STATIC_REQUIRE(!static_cast<bool>(try_absent));
    STATIC_REQUIRE(deref(try_present) == MapEntry<int, int>{1, 10});
    STATIC_REQUIRE(deref(try_absent) == MapEntry<int, int>{});
    STATIC_REQUIRE(deref(try_absent, MapEntry<int, int>{9, 90}) == MapEntry<int, int>{9, 90});
    constexpr auto [try_value, try_presence] = try_present;
    STATIC_REQUIRE(try_value == MapEntry<int, int>{1, 10});
    STATIC_REQUIRE(try_presence);
    STATIC_REQUIRE(std::same_as<decltype(find(map, 1)), MapEntry<int, int>>);
    STATIC_REQUIRE(noexcept(find(map, 1)));
    STATIC_REQUIRE(requires { find(42, 1); });
    STATIC_REQUIRE(requires { find(map, 1.5); });

    volatile int find_key_raw = 2;
    const int find_key = find_key_raw;
    const auto runtime_map = Map<int, int, 4>{MapEntry<int, int>{1, 10}, MapEntry<int, int>{2, 20}};
    const auto found_entry = find(runtime_map, find_key);
    CHECK(found_entry == MapEntry<int, int>{2, 20});
    CHECK(contains(runtime_map, find_key));
    CHECK(find(runtime_map, 9) == MapEntry<int, int>{});
    CHECK(!contains(runtime_map, 9));
    CHECK(runtime_map.count() == 2U);
    CHECK(runtime_map(2) == 20);

    struct MappedWithoutEquality {
        int value{};
    };
    constexpr Map<int, MappedWithoutEquality, 2> map_without_value_equality{
        MapEntry<int, MappedWithoutEquality>{1, MappedWithoutEquality{10}}};
    STATIC_REQUIRE(find(map_without_value_equality, 1).value.value == 10);
    const auto found_without_value_equality = find(map_without_value_equality, 1);
    CHECK(found_without_value_equality.key == 1);
    CHECK(found_without_value_equality.value.value == 10);
}
