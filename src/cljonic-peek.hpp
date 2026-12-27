#pragma once

#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>
#include <utility>

namespace cljonic::core {

/** \anchor Peek
 * The \b peek free function returns the last logical element of a \ref Vector "Vector" or the front element of a \ref
 * Queue "Queue" without removing it.
 *
 * An empty collection returns its element type's default value.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   // Compile-time demonstration.
   constexpr auto values = vector(10, 20);
   constexpr auto q = queue(30, 40);
   constexpr auto empty_vector = vector<int, 4>();
   constexpr auto empty_queue = queue<int, 4>();
   static_assert(equal(peek(values), 20));
   static_assert(equal(peek(q), 30));
   static_assert(equal(peek(empty_vector), 0));
   static_assert(equal(peek(empty_queue), 0));

   // Runtime demonstration.
   const auto vector_first = 11;
   const auto vector_last = 22;
   const auto queue_front = 33;
   const auto queue_back = 44;
   const auto runtime_vector = vector(vector_first, vector_last);
   const auto runtime_queue = queue(queue_front, queue_back);
   const auto vector_last_value = peek(runtime_vector);
   const auto queue_front_value = peek(runtime_queue);
   const auto empty_runtime_vector = empty(runtime_vector);
   const auto empty_runtime_queue = empty(runtime_queue);

   return (equal(vector_last_value, 22) && equal(queue_front_value, 33) &&
           equal(peek(empty_runtime_vector), 0) &&
           equal(peek(empty_runtime_queue), 0) &&
           equal(count(runtime_vector), std::size_t{2}) &&
           equal(peek(runtime_vector), 22) &&
           equal(count(runtime_queue), std::size_t{2}) &&
           equal(peek(runtime_queue), 33))
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename C>
    requires concepts::CljonicVector<C> || concepts::CljonicQueue<C>
[[nodiscard]] constexpr auto peek(const C& collection) noexcept -> C::value_type {
    return collection.peek();
}

/** \anchor HasPeek
 * The \b has_peek free function reports whether \ref Peek "peek" has an observable Vector or Queue element.
 *
 * Empty and zero-capacity values are absent. A present default-valued element remains present.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto q = queue(30, 40);
   constexpr auto empty_values = Vector<int, 4>{};
   constexpr auto empty_queue = Queue<int, 4>{};
   static_assert(has_peek(values));
   static_assert(has_peek(q));
   static_assert(!has_peek(empty_values));
   static_assert(!has_peek(empty_queue));
   static_assert(has_peek(Vector<int, 4>{0}));

   const auto runtime_values = vector(50, 60);
   const auto runtime_q = queue(70, 80);
   const auto runtime_present = has_peek(runtime_values) && has_peek(runtime_q);
   const auto runtime_absent = has_peek(empty_values) || has_peek(empty_queue);
   return runtime_present && !runtime_absent ? 0 : 1;
 }
 ~~~~~
 */
template <typename C>
    requires concepts::CljonicVector<C> || concepts::CljonicQueue<C>
[[nodiscard]] constexpr auto has_peek(const C& collection) noexcept -> bool {
    return collection.count() != 0U;
}

template <typename C>
    requires(!concepts::CljonicVector<C> && !concepts::CljonicQueue<C>)
constexpr auto peek([[maybe_unused]] const C& collection) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>, "cljonic::peek: the first argument must be a Vector or Queue.");
}

template <typename C>
    requires(!concepts::CljonicVector<C> && !concepts::CljonicQueue<C>)
constexpr auto has_peek([[maybe_unused]] const C& collection) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::has_peek: the first argument must be a Vector or Queue.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto has_peek([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::has_peek: expected exactly one Vector or Queue.");
}

/** \anchor TryPeek
 * The \b try_peek free function returns \ref Peek "peek" together with explicit presence.
 *
 * Empty and zero-capacity Vector and Queue values are absent. A present default-valued element remains present.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   constexpr auto values = vector(10, 20);
   constexpr auto q = queue(30, 40);
   constexpr auto empty_values = Vector<int, 4>{};
   static_assert(present(try_peek(values)));
   static_assert(present(try_peek(q)));
   static_assert(!present(try_peek(empty_values)));
   static_assert(equal(deref(try_peek(values)), 20));
   static_assert(equal(deref(try_peek(q)), 30));

   const auto runtime_vector_value = 11;
   const auto runtime_vector_last = 22;
   const auto runtime_queue_front = 33;
   const auto runtime_queue_back = 44;
   const auto runtime_values = vector(runtime_vector_value, runtime_vector_last);
   const auto runtime_q = queue(runtime_queue_front, runtime_queue_back);
   const auto vector_result = try_peek(runtime_values);
   const auto queue_result = try_peek(runtime_q);

   return present(vector_result) && present(queue_result) &&
                  equal(deref(vector_result), runtime_vector_last) &&
                  equal(deref(queue_result), runtime_queue_front)
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename C>
    requires concepts::CljonicVector<C> || concepts::CljonicQueue<C>
[[nodiscard]] constexpr auto try_peek(const C& collection) noexcept -> TryResult<typename C::value_type> {
    using T = C::value_type;
    if (collection.count() == 0U) {
        return TryResult<T>{T{}, false};
    }
    return TryResult<T>{collection.peek(), true};
}

template <typename C>
    requires(!concepts::CljonicVector<C> && !concepts::CljonicQueue<C>)
constexpr auto try_peek([[maybe_unused]] const C& collection) noexcept -> void {
    static_assert(concepts_detail::dependent_false<C>,
                  "cljonic::try_peek: the first argument must be a Vector or Queue.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1U)
constexpr auto try_peek([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>,
                  "cljonic::try_peek: expected exactly one Vector or Queue.");
}

} // namespace cljonic::core
