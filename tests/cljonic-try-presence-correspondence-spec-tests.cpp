#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"
#include <tuple>
#include <utility>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Try APIs have corresponding presence APIs", "[try][presence][correspondence]") {
    TRACE_ID("REQ-FN-084");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFindSupported");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFindPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetInPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFirstPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryLastPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFfirstPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFnextPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TrySomePresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNthPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryPeekPresenceApiName");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryGetInPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFirstPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryLastPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFfirstPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryFnextPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TrySomePresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryNthPresenceApiCorrespondence");
    TRACE_ID("invariant.TryLookupSequenceFamily.TryPeekPresenceApiCorrespondence");

    using cljonic::Queue;
    using cljonic::Vector;
    using cljonic::core::has_ffirst;
    using cljonic::core::has_find;
    using cljonic::core::has_first;
    using cljonic::core::has_fnext;
    using cljonic::core::has_get;
    using cljonic::core::has_get_in;
    using cljonic::core::has_last;
    using cljonic::core::has_nth;
    using cljonic::core::has_peek;
    using cljonic::core::has_some;

    constexpr auto values = Vector<int, 4>{10, 20};
    constexpr auto empty_values = Vector<int, 4>{};
    constexpr auto queue = Queue<int, 4>{30, 40};
    constexpr auto map = cljonic::core::hash_map(1, 100, 2, 200);

    STATIC_REQUIRE(has_find(map, 2));
    STATIC_REQUIRE(!has_find(map, 9));
    STATIC_REQUIRE(has_get(values, 1));
    STATIC_REQUIRE(!has_get(values, 9));
    STATIC_REQUIRE(has_get_in(map, Vector<int, 1>{2}));
    STATIC_REQUIRE(has_first(values));
    STATIC_REQUIRE(!has_first(empty_values));
    STATIC_REQUIRE(has_last(values));
    STATIC_REQUIRE(!has_last(empty_values));
    STATIC_REQUIRE(has_nth(values, 1));
    STATIC_REQUIRE(!has_nth(values, 9));
    STATIC_REQUIRE(has_peek(values));
    STATIC_REQUIRE(has_peek(queue));
    STATIC_REQUIRE(!has_peek(empty_values));
    STATIC_REQUIRE(has_ffirst(cljonic::core::vector(cljonic::core::vector(10, 20))));
    STATIC_REQUIRE(has_fnext(values));
    STATIC_REQUIRE(has_some([](int value) noexcept { return value == 20; }, values));
    STATIC_REQUIRE(!has_some([](int value) noexcept { return value == 99; }, values));

    constexpr std::tuple tuple_values{10, 20L};
    constexpr std::pair pair_values{10, 20L};
    STATIC_REQUIRE(has_nth(tuple_values, 1));
    STATIC_REQUIRE(!has_nth(tuple_values, 9));
    STATIC_REQUIRE(has_nth(pair_values, 1));
    STATIC_REQUIRE(!has_nth(pair_values, 9));
}
