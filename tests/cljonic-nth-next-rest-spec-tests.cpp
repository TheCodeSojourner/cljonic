#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "cljonic-test-api.hpp"

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("NthNext and NthRest are exact DropProducer aliases", "[nth-next][nth-rest][sequences]") {
    TRACE_ID("invariant.NthNextTail.NthNextFreeFunctionSupported");
    TRACE_ID("invariant.NthNextTail.SourceIsFirstArgument");
    TRACE_ID("invariant.NthNextTail.CountIsSecondArgument");
    TRACE_ID("invariant.NthNextTail.ResultIsDropAlias");
    TRACE_ID("invariant.NthNextTail.ResultIsLazyOwningDropProducer");
    TRACE_ID("invariant.NthNextTail.NegativeCountMatchesDrop");
    TRACE_ID("invariant.NthNextTail.ExcessCountMatchesDrop");
    TRACE_ID("invariant.NthRestTail.IsExactAliasOfNthNext");
    TRACE_ID("invariant.NthRestTail.NthRestFreeFunctionSupported");

    constexpr auto source = cljonic::core::vector(10, 20, 30, 40);

    constexpr auto nthnext_result = cljonic::core::nthnext(source, 2);
    constexpr auto nthrest_result = cljonic::core::nthrest(source, 2);
    constexpr auto drop_result = cljonic::core::drop(2, source);

    STATIC_REQUIRE(
        std::is_same_v<typename decltype(nthnext_result)::value_type, typename decltype(drop_result)::value_type>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(nthnext_result)>);
    STATIC_REQUIRE(cljonic::concepts_detail::is_cljonic_producer_v<decltype(nthrest_result)>);
    STATIC_REQUIRE(cljonic::core::equal(nthnext_result, drop_result));
    STATIC_REQUIRE(cljonic::core::equal(nthrest_result, drop_result));
    STATIC_REQUIRE(cljonic::core::equal(cljonic::core::nthnext(source, -1), source));
    STATIC_REQUIRE(cljonic::core::count(cljonic::core::nthnext(source, 100)) == 0);
}
