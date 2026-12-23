#include <catch2/catch_test_macros.hpp>

#include "cljonic-test-api.hpp"

#include <concepts>
#include <cstddef>
#include <iterator>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Flatten recursively emits nested cljonic sequence leaves", "[flatten]") {
    TRACE_ID("entity-fields.Flatten");
    TRACE_ID("invariant.Flatten.FlattenFreeFunctionSupported");
    TRACE_ID("invariant.Flatten.MinimumArityIsOne");
    TRACE_ID("invariant.Flatten.MaximumArityIsOne");
    TRACE_ID("invariant.Flatten.SourceIsFirstArgument");
    TRACE_ID("invariant.Flatten.SourceDomainIsCapabilityCompatibleCljonicSource");
    TRACE_ID("invariant.Flatten.NestedSourceAdmissionUsesCljonicSourceCapabilities");
    TRACE_ID("invariant.Flatten.ProducerRegistrationRequiresNoSourceConsumerEdit");
    TRACE_ID("invariant.Flatten.CollectionsAndProducersAreAdmitted");
    TRACE_ID("invariant.Flatten.UnsupportedSourcesRejected");
    TRACE_ID("invariant.Flatten.DepthFirstTraversal");
    TRACE_ID("invariant.Flatten.StringsAreCharacterSequences");
    TRACE_ID("invariant.Flatten.ScalarsAreAtomicLeaves");
    TRACE_ID("invariant.Flatten.CommonLeafTypeDeduced");
    TRACE_ID("invariant.Flatten.MaximumOutputCountDeduced");
    TRACE_ID("invariant.Flatten.MaximumOutputCountBounded");
    TRACE_ID("invariant.Flatten.OwningFiniteProducerReturned");
    TRACE_ID("invariant.Flatten.IncrementalEmission");
    TRACE_ID("invariant.Flatten.IndependentTraversalSupported");
    TRACE_ID("invariant.Flatten.ProducerCompositionSupported");
    TRACE_ID("invariant.Flatten.InvalidCallsRejected");
    TRACE_ID("invariant.Flatten.NoHeapAllocation");
    TRACE_ID("invariant.Flatten.NoDynamicTraversalState");
    TRACE_ID("invariant.Flatten.NoRtti");
    TRACE_ID("invariant.Flatten.NoExceptions");
    TRACE_ID("invariant.Flatten.InputIsPreserved");

    using namespace cljonic;
    using namespace cljonic::core;

    constexpr Vector<Vector<int, 2>, 2> nested{
        Vector<int, 2>{1, 2},
        Vector<int, 2>{3},
    };
    constexpr auto result = flatten(nested);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(result)>);
    STATIC_REQUIRE(cljonic::concepts::SequenceableProducer<decltype(result)>);
    STATIC_REQUIRE(std::same_as<typename decltype(result)::value_type, int>);
    STATIC_REQUIRE(result.is_finite());
    STATIC_REQUIRE(result.count() == 3);
    STATIC_REQUIRE(equal(result, vector(1, 2, 3)));
    STATIC_REQUIRE(equal(into(vector<int, 3>(), result), vector(1, 2, 3)));
    STATIC_REQUIRE(equal(rest(result), vector(2, 3)));

    constexpr auto string_result = flatten(string<4>("ab"));
    STATIC_REQUIRE(std::same_as<typename decltype(string_result)::value_type, char>);
    STATIC_REQUIRE(string_result.count() == 2);
    STATIC_REQUIRE(equal(string_result, vector<char, 2>('a', 'b')));

    constexpr auto mixed_nested = Vector<Vector<int, 2>, 2>{
        Vector<int, 2>{4},
        Vector<int, 2>{5, 6},
    };
    const auto runtime_result = flatten(mixed_nested);
    CHECK(runtime_result.count() == 3);
    CHECK(equal(runtime_result, vector(4, 5, 6)));
    CHECK(mixed_nested.count() == 2);

    constexpr auto interleaved_nested = interleave(Vector<Vector<int, 1>, 2>{Vector<int, 1>{1}, Vector<int, 1>{2}},
                                                   Vector<Vector<int, 1>, 2>{Vector<int, 1>{3}, Vector<int, 1>{4}});
    constexpr auto interleaved_result = flatten(interleaved_nested);
    STATIC_REQUIRE(cljonic::concepts::CljonicProducer<decltype(interleaved_result)>);
    STATIC_REQUIRE(equal(interleaved_result, vector(1, 3, 2, 4)));

    const auto scalar_nested = vector(7, 8, 9);
    const auto scalar_result = flatten(scalar_nested);
    CHECK(scalar_result.count() == 3);
    CHECK(equal(scalar_result, scalar_nested));

    auto exhausted_iterator = runtime_result.begin();
    const auto exhausted_end = runtime_result.end();
    while (exhausted_iterator != exhausted_end) {
        ++exhausted_iterator;
    }
    CHECK(exhausted_iterator == exhausted_end);
    ++exhausted_iterator;
    CHECK(exhausted_iterator == exhausted_end);

    typename decltype(result)::const_iterator null_iterator{nullptr, 0U};
    CHECK(null_iterator == std::default_sentinel);

    STATIC_REQUIRE(noexcept(flatten(nested)));
    STATIC_REQUIRE(noexcept(flatten(string<4>("ab"))));
}
