#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("GroupBy groups callback keys with source elements in observation order", "[group-by]") {
    constexpr auto callable_keys = cljonic::core::vector(1, 1, 2);
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::group_by(callable_keys, cljonic::core::vector(0, 1, 2))) == 2);
    using cljonic::Map;
    using cljonic::Vector;
    using cljonic::core::group_by;

    TRACE_ID("entity-fields.GroupBy");
    TRACE_ID("invariant.GroupBy.MinimumArityIsTwo");
    TRACE_ID("invariant.GroupBy.MaximumArityIsTwo");
    TRACE_ID("invariant.GroupBy.CallbackIsFirstArgument");
    TRACE_ID("invariant.GroupBy.SourceIsSecondArgument");
    TRACE_ID("invariant.GroupBy.SourceDomainIsCapabilityCompatibleCljonicSource");
    TRACE_ID("invariant.GroupBy.ProducerRegistrationRequiresNoSourceConsumerEdit");
    TRACE_ID("invariant.GroupBy.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.GroupBy.CallbackIsPure");
    TRACE_ID("invariant.GroupBy.CallbackIsNonAllocating");
    TRACE_ID("invariant.GroupBy.CallbackIsNonThrowing");
    TRACE_ID("invariant.GroupBy.CallbackParameterAcceptsSourceElement");
    TRACE_ID("invariant.GroupBy.StableKeyEqualityIsRequired");
    TRACE_ID("invariant.GroupBy.NothrowKeyStorageIsRequired");
    TRACE_ID("invariant.GroupBy.NothrowElementStorageIsRequired");
    TRACE_ID("invariant.GroupBy.ResultIsBoundedMapOfOwningVectors");
    TRACE_ID("invariant.GroupBy.OuterCapacityUsesSourceBound");
    TRACE_ID("invariant.GroupBy.InnerCapacityUsesSourceBound");
    TRACE_ID("invariant.GroupBy.CorrespondingElementOrderIsPreserved");
    TRACE_ID("invariant.GroupBy.MapSetTraversalIsUnordered");
    TRACE_ID("invariant.GroupBy.StringYieldsCharacterElements");
    TRACE_ID("invariant.GroupBy.EmptySourceReturnsEmptyTypedMap");
    TRACE_ID("invariant.GroupBy.InputIsPreserved");
    TRACE_ID("invariant.GroupBy.NoHeapAllocation");
    TRACE_ID("invariant.GroupBy.NoExceptions");
    TRACE_ID("invariant.GroupBy.NoRtti");
    TRACE_ID("invariant.GroupBy.ConstexprWhenSupported");
    TRACE_ID("invariant.GroupBy.RejectionPolicyIsTyped");

    constexpr auto parity = [](int value) noexcept { return value % 2; };
    constexpr auto values = cljonic::core::vector(1, 2, 3, 4, 5);
    constexpr auto groups = group_by(parity, values);
    STATIC_REQUIRE(groups(0).count() == 2);
    STATIC_REQUIRE(groups(0)(0) == 2);
    STATIC_REQUIRE(groups(0)(1) == 4);
    STATIC_REQUIRE(groups(1).count() == 3);
    STATIC_REQUIRE(groups(1)(0) == 1);
    STATIC_REQUIRE(groups(1)(1) == 3);
    STATIC_REQUIRE(groups(1)(2) == 5);
    STATIC_REQUIRE(groups.count() == 2);
    STATIC_REQUIRE(std::same_as<decltype(groups), const Map<int, Vector<int, 5>, 5>>);
    STATIC_REQUIRE(noexcept(group_by(parity, cljonic::core::vector(1, 2))));

    constexpr auto letters =
        group_by([](char value) noexcept { return value == 'a' ? 0 : 1; }, cljonic::core::string<7>("abaca"));
    STATIC_REQUIRE(letters(0).count() == 3);
    STATIC_REQUIRE(letters(0)(0) == 'a');
    STATIC_REQUIRE(letters(0)(1) == 'a');
    STATIC_REQUIRE(letters(0)(2) == 'a');
    STATIC_REQUIRE(letters(1)(0) == 'b');

    constexpr auto producer_groups =
        group_by([](int value) noexcept { return value > 7 ? 1 : 0; }, cljonic::core::repeat(3, 7));
    STATIC_REQUIRE(producer_groups.count() == 1);
    STATIC_REQUIRE(producer_groups(0).count() == 3);

    constexpr auto interleave_groups =
        group_by([](int value) noexcept { return value % 2; },
                 cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4)));
    STATIC_REQUIRE(interleave_groups.count() == 2);
    STATIC_REQUIRE(interleave_groups(0).count() == 2);
    STATIC_REQUIRE(interleave_groups(1).count() == 2);

    constexpr auto queue_groups = group_by([](int value) noexcept { return value % 2; }, cljonic::core::queue(1, 2, 3));
    STATIC_REQUIRE(queue_groups(0).count() == 1);
    STATIC_REQUIRE(queue_groups(1).count() == 2);

    constexpr auto set_groups =
        group_by([](int value) noexcept { return value % 2; }, cljonic::core::hash_set(1, 2, 3));
    STATIC_REQUIRE(set_groups.count() == 2);

    constexpr auto map_groups = group_by([](const cljonic::MapEntry<int, int>& entry) noexcept { return entry.key; },
                                         cljonic::core::hash_map(1, 10, 2, 20));
    STATIC_REQUIRE(map_groups.count() == 2);

    constexpr auto empty_groups = group_by(parity, cljonic::Vector<int, 0>{});
    STATIC_REQUIRE(empty_groups.count() == 0);
    STATIC_REQUIRE(std::same_as<decltype(empty_groups), const Map<int, Vector<int, 0>, 0>>);

    volatile int first_raw = 1;
    const int first = first_raw;
    const auto runtime_source = cljonic::core::vector(first, 2, 3, 2);
    const auto runtime_groups = group_by(parity, runtime_source);
    CHECK(runtime_groups(0).count() == 2);
    CHECK(runtime_groups(0)(0) == 2);
    CHECK(runtime_groups(0)(1) == 2);
    CHECK(runtime_groups(1).count() == 2);
    CHECK(runtime_groups(1)(0) == 1);
    CHECK(runtime_groups(1)(1) == 3);
    CHECK(runtime_groups.count() == 2);
    CHECK(runtime_source.count() == 4);
    CHECK(runtime_source(0) == first);
}
