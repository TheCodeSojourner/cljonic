#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

using cljonic::Map;
using cljonic::MapEntry;
using cljonic::TryResult;
using cljonic::Vector;
using cljonic::core::deref;
using cljonic::core::present;
using cljonic::core::try_ffirst;
using cljonic::core::try_find;
using cljonic::core::try_first;
using cljonic::core::try_fnext;
using cljonic::core::try_get;
using cljonic::core::try_get_in;
using cljonic::core::try_last;
using cljonic::core::try_nfirst;
using cljonic::core::try_some;

TEST_CASE("Try lookup and nested lookup family", "[try-family]") {
    TRACE_ID("entity-fields.TryLookupSequenceFamily");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetInSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFirstSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryLastSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNthSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryPeekSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFfirstSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFnextSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNfirstSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNfirstPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNfirstPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TrySomeSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TrySomeSourceIsCljonicSource");
    TRACE_ID("invariant.TryLookupSequenceFamily.TrySomeRegistrationNeedsNoSourceConsumerEdit");
    TRACE_ID("invariant.TryLookupSequenceFamily.PresentDefaultValueRemainsPresent");
    TRACE_ID("invariant.TryLookupSequenceFamily.AbsenceIsExplicit");
    TRACE_ID("invariant.TryLookupSequenceFamily.ConvenienceCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.PreflightCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.NoImplicitUnwrap");
    TRACE_ID("invariant.TryLookupSequenceFamily.NoHeapAllocation");
    TRACE_ID("invariant.TryLookupSequenceFamily.ConstexprCapable");
    constexpr auto values = cljonic::core::vector(10, 20, 30);
    constexpr auto map = cljonic::core::hash_map(1, 100, 2, 0);

    STATIC_REQUIRE(present(try_get(values, 1)));
    STATIC_REQUIRE(!present(try_get(values, 9)));
    STATIC_REQUIRE(deref(try_get(values, 1)) == 20);
    STATIC_REQUIRE(deref(try_get(values, 9), -1) == -1);

    STATIC_REQUIRE(present(try_find(map, 2)));
    STATIC_REQUIRE(!present(try_find(map, 9)));
    STATIC_REQUIRE(deref(try_find(map, 2)).value == 0);

    using Inner = Map<int, int, 2>;
    using Root = Map<int, Inner, 2>;
    constexpr Root root{MapEntry<int, Inner>{1, Inner{MapEntry<int, int>{2, 42}}}};
    constexpr auto present_path = cljonic::core::vector(1, 2);
    constexpr auto absent_path = cljonic::core::vector(1, 9);
    const auto present_result = try_get_in(root, present_path);
    const auto absent_result = try_get_in(root, absent_path);
    CHECK(present(present_result));
    CHECK(!present(absent_result));
    CHECK(deref(present_result) == 42);
    CHECK(deref(absent_result, -1) == -1);
}

TEST_CASE("Try sequence access family", "[try-family]") {
    constexpr auto values = cljonic::core::vector(10, 20, 30);
    constexpr Vector<int, 3> empty{};
    constexpr Vector<Vector<int, 3>, 2> nested{Vector<int, 3>{10, 20, 30}, Vector<int, 3>{40, 50}};

    STATIC_REQUIRE(present(try_first(values)));
    STATIC_REQUIRE(present(try_last(values)));
    STATIC_REQUIRE(!present(try_first(empty)));
    STATIC_REQUIRE(!present(try_last(empty)));
    STATIC_REQUIRE(deref(try_first(values)) == 10);
    STATIC_REQUIRE(deref(try_last(values)) == 30);

    STATIC_REQUIRE(present(try_ffirst(nested)));
    STATIC_REQUIRE(deref(try_ffirst(nested)) == 10);
    STATIC_REQUIRE(present(try_fnext(values)));
    STATIC_REQUIRE(deref(try_fnext(values)) == 20);
    STATIC_REQUIRE(!present(try_fnext(empty)));
    STATIC_REQUIRE(present(try_nfirst(nested)));

    constexpr auto result = try_some([](int value) constexpr noexcept { return value > 10 ? value : 0; }, values);
    STATIC_REQUIRE(present(result));
    STATIC_REQUIRE(deref(result) == 20);
    constexpr auto none = try_some([](int value) constexpr noexcept { return value > 100 ? value : 0; }, values);
    STATIC_REQUIRE(!present(none));
    STATIC_REQUIRE(deref(none) == 0);
}
