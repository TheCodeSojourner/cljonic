#include <catch2/catch_test_macros.hpp>

#include <concepts>
#include <tuple>
#include <type_traits>
#include <utility>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

namespace {
template <typename T>
concept HasAdmittedHasSecond =
    requires(const T& value) { requires !std::same_as<decltype(cljonic::core::has_second(value)), void>; };
} // namespace

TEST_CASE("has_second reports whether second has a fixed-arity or sequence result", "[has_second]") {
    using cljonic::MapEntry;
    using cljonic::Vector;
    using cljonic::core::has_second;
    using cljonic::core::range;
    using cljonic::core::repeat;

    TRACE_ID("entity-fields.HasSecond");
    TRACE_ID("invariant.HasSecond.HasSecondFreeFunctionSupported");
    TRACE_ID("invariant.HasSecond.SupportsSequenceableCollectionDomain");
    TRACE_ID("invariant.HasSecond.SupportsSecondProducerDomain");
    TRACE_ID("invariant.HasSecond.SupportsMapEntryDomain");
    TRACE_ID("invariant.HasSecond.ReturnsBooleanPresence");
    STATIC_REQUIRE(std::same_as<decltype(has_second(Vector<int, 4>{})), bool>);
    STATIC_REQUIRE(std::same_as<decltype(has_second(range(0, 3))), bool>);
    STATIC_REQUIRE(std::same_as<decltype(has_second(MapEntry<int, int>{})), bool>);

    TRACE_ID("invariant.HasSecond.CollectionPresenceRequiresTwoElements");
    constexpr Vector<int, 4> two{10, 20};
    constexpr Vector<int, 4> one{10};
    constexpr Vector<int, 4> empty{};
    STATIC_REQUIRE(has_second(two));
    STATIC_REQUIRE_FALSE(has_second(one));
    STATIC_REQUIRE_FALSE(has_second(empty));

    TRACE_ID("invariant.HasSecond.SupportsPairFixedArityDomain");
    TRACE_ID("invariant.HasSecond.SupportsTupleFixedArityDomain");
    TRACE_ID("invariant.HasSecond.PairTuplePresenceIsCompileTime");
    TRACE_ID("invariant.HasSecond.PairTuplePresenceRequiresMemberAdmission");
    TRACE_ID("invariant.HasSecond.TupleRequiresAtLeastTwoElements");
    constexpr std::pair<int, long> pair_value{11, 22};
    constexpr std::tuple<int, long, double> tuple_value{11, 22, 33.0};
    STATIC_REQUIRE(has_second(pair_value));
    STATIC_REQUIRE(has_second(tuple_value));
    STATIC_REQUIRE_FALSE(HasAdmittedHasSecond<std::tuple<>>);
    STATIC_REQUIRE_FALSE(HasAdmittedHasSecond<std::tuple<int>>);

    TRACE_ID("invariant.HasSecond.SupportsSecondProducerDomain");
    STATIC_REQUIRE(has_second(range(0, 3)));
    STATIC_REQUIRE_FALSE(has_second(range(0, 1)));
    STATIC_REQUIRE(has_second(repeat(3, 7)) == (cljonic::CLJONIC_COLLECTION_MAXIMUM_ELEMENT_COUNT_VALUE > 1U));

    TRACE_ID("invariant.HasSecond.PreservesInputValueOwnedState");
    TRACE_ID("invariant.HasSecond.NoHeapAllocation");
    TRACE_ID("invariant.HasSecond.NoRtti");
    TRACE_ID("invariant.HasSecond.NoExceptions");
    TRACE_ID("invariant.HasSecond.ConstexprCapable");
    STATIC_REQUIRE(noexcept(has_second(two)));
    STATIC_REQUIRE(noexcept(has_second(pair_value)));
    STATIC_REQUIRE(noexcept(has_second(tuple_value)));
    STATIC_REQUIRE(two(0) == 10);
    STATIC_REQUIRE(two(1) == 20);

    TRACE_ID("invariant.HasSecond.SupportsMapEntryDomain");
    STATIC_REQUIRE(has_second(MapEntry<int, int>{1, 100}));
    STATIC_REQUIRE(has_second(MapEntry<int, int>{}));

    TRACE_ID("invariant.HasSecond.RejectsUnsupportedDomainWithTargetedDiagnostic");
    STATIC_REQUIRE_FALSE(HasAdmittedHasSecond<int>);
    STATIC_REQUIRE_FALSE(HasAdmittedHasSecond<int[2]>);
    STATIC_REQUIRE(HasAdmittedHasSecond<Vector<int, 4>>);
    STATIC_REQUIRE(HasAdmittedHasSecond<MapEntry<int, int>>);
    STATIC_REQUIRE(HasAdmittedHasSecond<std::pair<int, long>>);
    STATIC_REQUIRE(HasAdmittedHasSecond<std::tuple<int, long>>);
}
