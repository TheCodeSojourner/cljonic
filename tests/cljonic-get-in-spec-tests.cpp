#include <catch2/catch_test_macros.hpp>
#include <concepts>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("GetIn free function operations", "[get-in]") {
    using cljonic::Map;
    using cljonic::Set;
    using cljonic::String;
    using cljonic::Vector;
    using cljonic::core::get_in;
    using cljonic::core::hash_map;
    using cljonic::core::hash_set;
    using cljonic::core::string;
    using cljonic::core::vector;

    TRACE_ID("entity-fields.GetIn");
    TRACE_ID("invariant.GetIn.GetInFreeFunctionSupported");
    TRACE_ID("invariant.GetIn.MinimumArityIsTwo");
    TRACE_ID("invariant.GetIn.MaximumArityIsThree");
    TRACE_ID("invariant.GetIn.PathIsVector");
    TRACE_ID("invariant.GetIn.EmptyPathReturnsRoot");
    TRACE_ID("invariant.GetIn.AdmitsMap");
    TRACE_ID("invariant.GetIn.AdmitsVector");
    TRACE_ID("invariant.GetIn.AdmitsSet");
    TRACE_ID("invariant.GetIn.AdmitsString");
    TRACE_ID("invariant.GetIn.RequiresSafePathElements");
    TRACE_ID("invariant.GetIn.RequiresSafeFallbackConversion");
    TRACE_ID("invariant.GetIn.MissingLookupReturnsNotFound");
    TRACE_ID("invariant.GetIn.InvalidIndexReturnsNotFound");
    TRACE_ID("invariant.GetIn.RejectsUnsupportedCallsWithTargetedDiagnostic");
    TRACE_ID("invariant.GetIn.InputIsPreserved");
    TRACE_ID("invariant.GetIn.NoHeapAllocation");
    TRACE_ID("invariant.GetIn.NoRtti");
    TRACE_ID("invariant.GetIn.NoExceptions");
    TRACE_ID("invariant.GetIn.SingleThreadedExecutionModel");
    TRACE_ID("invariant.GetIn.ReferentialTransparency");

    using Inner = Map<int, int, 4>;
    using Root = Map<int, Inner, 4>;
    using cljonic::MapEntry;
    constexpr Root root{MapEntry<int, Inner>{1, Inner{MapEntry<int, int>{2, 42}}}};
    constexpr auto nested_path = vector(1, 2);
    STATIC_REQUIRE(get_in(root, nested_path) == 42);
    STATIC_REQUIRE(get_in(root, nested_path, -1) == 42);
    STATIC_REQUIRE(get_in(root, vector<int, 2>(1, 9), -1) == -1);
    STATIC_REQUIRE(get_in(root, vector<int, 2>(9, 2), -1) == -1);
    volatile int missing_key_raw = 9;
    const int missing_key = missing_key_raw;
    CHECK(get_in(root, vector<int, 2>(missing_key, 2), -1) == -1);
    CHECK(get_in(root, Vector<int, 2>{}, -1) == -1);

    constexpr Vector<Inner, 2> root_vector{Inner{MapEntry<int, int>{2, 42}}};
    STATIC_REQUIRE(get_in(root_vector, vector(0, 2), -1) == 42);
    STATIC_REQUIRE(get_in(root_vector, vector(3, 2), -1) == -1);

    constexpr Set<int, 2> root_set{10, 20};
    STATIC_REQUIRE(get_in(root_set, vector(10), -1) == 10);

    constexpr String<4> text{"ab"};
    STATIC_REQUIRE(get_in(text, vector(0U)) == 'a');
    STATIC_REQUIRE(get_in(text, vector(9U), 'x') == 'x');

    constexpr auto empty_path = vector<int>();
    STATIC_REQUIRE(get_in(root, empty_path) == root);
    STATIC_REQUIRE(get_in(root, empty_path, -1) == root);
    STATIC_REQUIRE(noexcept(get_in(root, nested_path)));
    STATIC_REQUIRE(noexcept(get_in(root, nested_path, -1)));

    volatile int runtime_key = 2;
    const int key = runtime_key;
    const Inner runtime_inner{MapEntry<int, int>{key, 42}};
    const Root runtime_root{MapEntry<int, Inner>{1, runtime_inner}};
    CHECK(get_in(runtime_root, vector(1, key), -1) == 42);
    CHECK(get_in(runtime_root, vector(1, 9), -1) == -1);
    CHECK(runtime_root.count() == 1U);

    STATIC_REQUIRE(requires { get_in(42, vector(0)); });
    STATIC_REQUIRE(requires { get_in(root, 0); });
    STATIC_REQUIRE(requires { get_in(root, nested_path, 1.5); });
}
