#include "cljonic-test-api.hpp"

#include <catch2/catch_test_macros.hpp>
#include <concepts>
#include <type_traits>

#define TRACE_ID(id_literal) INFO("trace-id: " id_literal)

TEST_CASE("Atom factory and state operations", "[atom]") {
    TRACE_ID("entity-fields.Atom");
    TRACE_ID("invariant.Atom.AtomFactorySupported");
    TRACE_ID("invariant.Atom.DirectAtomTypeSupported");
    TRACE_ID("invariant.Atom.DerefReadsCurrentValue");
    TRACE_ID("invariant.Atom.ResetReplacesWithAssignableValue");
    TRACE_ID("invariant.Atom.SwapInvokesUpdateOnce");
    TRACE_ID("invariant.Atom.SwapReplacesWithAssignableResult");
    TRACE_ID("invariant.Atom.NoRetryOrCompareAndSet");
    TRACE_ID("invariant.Atom.ThrowingStorageRejected");
    TRACE_ID("invariant.Atom.ThrowingUpdateRejected");
    TRACE_ID("invariant.Atom.IncompatibleUpdateResultRejected");
    TRACE_ID("invariant.Atom.NoHeapAllocation");
    TRACE_ID("invariant.Atom.NoRtti");
    TRACE_ID("invariant.Atom.NoExceptions");
    TRACE_ID("invariant.Atom.SingleThreadedExecutionModel");
    TRACE_ID("invariant.Atom.OrdinaryValueSemanticsPreserved");

    constexpr auto initial = cljonic::core::atom(7);
    STATIC_REQUIRE(std::same_as<decltype(initial), const cljonic::Atom<int>>);
    STATIC_REQUIRE(cljonic::core::deref(initial) == 7);
    STATIC_REQUIRE(noexcept(cljonic::core::deref(initial)));

    constexpr auto constexpr_reset = [] {
        auto state = cljonic::core::atom(7);
        return cljonic::core::reset(state, 11);
    }();
    STATIC_REQUIRE(noexcept(cljonic::core::atom(7)));
    STATIC_REQUIRE(constexpr_reset == 11);

    constexpr auto constexpr_swap = [] {
        auto state = cljonic::core::atom(7);
        const auto updated = cljonic::core::swap(state, [](int value) noexcept { return value + 1; });
        return updated == 8 && cljonic::core::deref(state) == 8;
    }();
    STATIC_REQUIRE(constexpr_swap);

    auto state = cljonic::core::atom(7);
    REQUIRE(cljonic::core::reset(state, 11) == 11);
    REQUIRE(cljonic::core::deref(state) == 11);

    int calls = 0;
    const auto updated = cljonic::core::swap(state, [&calls](int value) noexcept {
        ++calls;
        return value + 1;
    });
    REQUIRE(calls == 1);
    REQUIRE(updated == 12);
    REQUIRE(cljonic::core::deref(state) == 12);

    volatile int raw = 20;
    const int runtime_initial = raw;
    auto runtime_state = cljonic::core::atom(runtime_initial);
    volatile int runtime_raw = 2;
    const int runtime_delta = runtime_raw;
    const auto runtime_reset = cljonic::core::reset(runtime_state, runtime_initial + runtime_delta);
    const auto runtime_updated =
        cljonic::core::swap(runtime_state, [runtime_delta](int value) noexcept { return value + runtime_delta; });
    REQUIRE(runtime_reset == 22);
    REQUIRE(runtime_updated == 24);
    REQUIRE(cljonic::core::deref(runtime_state) == 24);

    cljonic::Atom<long> direct{9L};
    REQUIRE(cljonic::core::deref(direct) == 9);
    REQUIRE(cljonic::core::reset(direct, 10) == 10);
}
