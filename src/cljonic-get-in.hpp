#pragma once

#include <cstddef>
#include <optional>
#include <type_traits>

#include <cljonic-collection-map.hpp>
#include <cljonic-collection-set.hpp>
#include <cljonic-collection-string.hpp>
#include <cljonic-collection-vector.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-try-result.hpp>

namespace cljonic::concepts_detail {

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_admission_impl {
    static constexpr bool value = I >= N;
};

template <typename K, typename V, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_admission_impl<cljonic::Map<K, V, M>, P, N, I> {
    static constexpr bool value =
        I >= N || (concepts::SafeImplicitConversion<K, P> && get_in_admission_impl<V, P, N, I + 1>::value);
};

template <typename T, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_admission_impl<cljonic::Set<T, M>, P, N, I> {
    static constexpr bool value =
        I >= N || (concepts::SafeImplicitConversion<T, P> && get_in_admission_impl<T, P, N, I + 1>::value);
};

template <typename T, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_admission_impl<cljonic::Vector<T, M>, P, N, I> {
    static constexpr bool value = I >= N || (IntegerIndexType<P> && get_in_admission_impl<T, P, N, I + 1>::value);
};

template <std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_admission_impl<cljonic::String<M>, P, N, I> {
    static constexpr bool value = I >= N || (IntegerIndexType<P> && I + 1 == N);
};

template <typename C, typename P, std::size_t N, std::size_t I = 0>
inline constexpr bool get_in_admission_v = get_in_admission_impl<std::remove_cvref_t<C>, P, N, I>::value;

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_result_impl {
    using type = std::remove_cvref_t<C>;
};

template <typename K, typename V, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_result_impl<cljonic::Map<K, V, M>, P, N, I> {
    using type =
        std::conditional_t<I >= N, cljonic::Map<K, V, M>,
                           std::conditional_t<I + 1 >= N, V, typename get_in_result_impl<V, P, N, I + 1>::type>>;
};

template <typename T, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_result_impl<cljonic::Set<T, M>, P, N, I> {
    using type =
        std::conditional_t<I >= N, cljonic::Set<T, M>,
                           std::conditional_t<I + 1 >= N, T, typename get_in_result_impl<T, P, N, I + 1>::type>>;
};

template <typename T, std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_result_impl<cljonic::Vector<T, M>, P, N, I> {
    using type =
        std::conditional_t<I >= N, cljonic::Vector<T, M>,
                           std::conditional_t<I + 1 >= N, T, typename get_in_result_impl<T, P, N, I + 1>::type>>;
};

template <std::size_t M, typename P, std::size_t N, std::size_t I>
struct get_in_result_impl<cljonic::String<M>, P, N, I> {
    using type = std::conditional_t<I >= N, cljonic::String<M>, char>;
};

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_result_at {
    using type = get_in_result_impl<std::remove_cvref_t<C>, P, N, I>::type;
};

template <typename C, typename P, std::size_t N>
using get_in_result_t = get_in_result_impl<std::remove_cvref_t<C>, P, N, 0>::type;

template <typename P, std::size_t N, std::size_t I>
constexpr auto get_in_presence_bounds(const cljonic::Vector<P, N>& path, std::size_t index) noexcept -> bool {
    if (I >= N) {
        return false;
    }
    if (index >= N) {
        return false;
    }
    if (index >= path.count()) {
        return false;
    }
    return true;
}

template <typename C, typename P, std::size_t N>
constexpr auto get_in_present_index(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index) noexcept
    -> bool {
    const auto normalized = try_normalize_index(path(index));
    if (!normalized) {
        return false;
    }
    if (*normalized >= collection.count()) {
        return false;
    }
    return true;
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_present_impl([[maybe_unused]] const C& collection,
                                   [[maybe_unused]] const cljonic::Vector<P, N>& path,
                                   [[maybe_unused]] std::size_t index) noexcept -> bool {
    return I >= N;
}

template <typename C, typename P, std::size_t N, std::size_t I>
    requires concepts::CljonicMap<C>
constexpr auto get_in_present_impl(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index) noexcept
    -> bool {
    if (I >= N) {
        return true;
    }
    if (!get_in_presence_bounds<P, N, I>(path, index)) {
        return false;
    }
    const typename C::key_type key = path(index);
    if (!collection.contains(key)) {
        return false;
    }
    return get_in_present_impl<typename C::mapped_type, P, N, I + 1>(collection(key), path, index + 1);
}

template <typename C, typename P, std::size_t N, std::size_t I>
    requires concepts::CljonicSet<C>
constexpr auto get_in_present_impl(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index) noexcept
    -> bool {
    if (I >= N) {
        return true;
    }
    if (!get_in_presence_bounds<P, N, I>(path, index)) {
        return false;
    }
    const typename C::value_type value = path(index);
    if (!collection.contains(value)) {
        return false;
    }
    return get_in_present_impl<typename C::value_type, P, N, I + 1>(collection(value), path, index + 1);
}

template <typename C, typename P, std::size_t N, std::size_t I>
    requires concepts::CljonicVector<C>
constexpr auto get_in_present_impl(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index) noexcept
    -> bool {
    if (I >= N) {
        return true;
    }
    if (!get_in_presence_bounds<P, N, I>(path, index)) {
        return false;
    }
    if (!get_in_present_index(collection, path, index)) {
        return false;
    }
    const auto normalized = try_normalize_index(path(index));
    return get_in_present_impl<typename C::value_type, P, N, I + 1>(collection(*normalized), path, index + 1);
}

template <typename C, typename P, std::size_t N, std::size_t I>
    requires concepts::CljonicString<C>
constexpr auto get_in_present_impl(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index) noexcept
    -> bool {
    if (I >= N) {
        return true;
    }
    if (!get_in_presence_bounds<P, N, I>(path, index)) {
        return false;
    }
    return get_in_present_index(collection, path, index);
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_at(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N>;

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_default() -> get_in_result_t<C, P, N>;

template <typename C, typename V, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_map_continue([[maybe_unused]] const C& collection, const V& nested,
                                   const cljonic::Vector<P, N>& path, std::size_t index) -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at<V, P, N, I + 1>(nested, path, index + 1);
}

template <typename C, typename T, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_set_continue([[maybe_unused]] const C& collection, const T& nested,
                                   const cljonic::Vector<P, N>& path, std::size_t index) -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at<T, P, N, I + 1>(nested, path, index + 1);
}

template <typename C, typename T, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_vector_continue([[maybe_unused]] const C& collection, const T& nested,
                                      const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at<T, P, N, I + 1>(nested, path, index + 1);
}

template <typename C, typename P, std::size_t N>
constexpr auto get_in_valid_index(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> std::optional<std::size_t> {
    if (index >= N || index >= path.count()) {
        return std::nullopt;
    }
    const auto normalized = try_normalize_index(path(index));
    if (!normalized) {
        return std::nullopt;
    }
    return normalized;
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_map_at(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using K = C::key_type;
    using V = C::mapped_type;
    if (index >= N) {
        return Result{};
    }
    if (index >= path.count()) {
        return Result{};
    }
    K key = path(index);
    if (!collection.contains(key)) {
        return Result{};
    }
    return get_in_map_continue<C, V, P, N, I>(collection, collection(key), path, index);
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_set_at(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using T = C::value_type;
    if (index >= N) {
        return Result{};
    }
    if (index >= path.count()) {
        return Result{};
    }
    T value = path(index);
    if (!collection.contains(value)) {
        return Result{};
    }
    return get_in_set_continue<C, T, P, N, I>(collection, collection(value), path, index);
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_vector_at(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using T = C::value_type;
    const auto normalized = get_in_valid_index(collection, path, index);
    if (!normalized) {
        return Result{};
    }
    if (*normalized >= collection.count()) {
        return Result{};
    }
    return get_in_vector_continue<C, T, P, N, I>(collection, collection(*normalized), path, index);
}

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_string_at(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index)
    -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    const auto normalized = get_in_valid_index(collection, path, index);
    if (!normalized) {
        return Result{};
    }
    if (*normalized >= collection.count()) {
        return Result{};
    }
    return collection(*normalized);
}

template <typename C, typename P, std::size_t N, std::size_t I, collection_kind Kind>
struct get_in_dispatch;

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_dispatch<C, P, N, I, collection_kind::map> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i) -> get_in_result_t<C, P, N> {
        return get_in_map_at<C, P, N, I>(c, p, i);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_dispatch<C, P, N, I, collection_kind::set> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i) -> get_in_result_t<C, P, N> {
        return get_in_set_at<C, P, N, I>(c, p, i);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_dispatch<C, P, N, I, collection_kind::vector> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i) -> get_in_result_t<C, P, N> {
        return get_in_vector_at<C, P, N, I>(c, p, i);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_dispatch<C, P, N, I, collection_kind::string> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i) -> get_in_result_t<C, P, N> {
        return get_in_string_at<C, P, N, I>(c, p, i);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I>
struct get_in_dispatch<C, P, N, I, collection_kind::none> {
    static constexpr auto call([[maybe_unused]] const C& collection, [[maybe_unused]] const cljonic::Vector<P, N>& path,
                               [[maybe_unused]] std::size_t index) -> get_in_result_t<C, P, N> {
        return get_in_result_t<C, P, N>{};
    }
};

template <typename C, typename P, std::size_t N, std::size_t I>
constexpr auto get_in_at(const C& c, const cljonic::Vector<P, N>& p, std::size_t i) -> get_in_result_t<C, P, N> {
    return get_in_dispatch<C, P, N, I, collection_kind_of_v<C>>::call(c, p, i);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                     const F& not_found) -> get_in_result_t<C, P, N>;

template <typename C, typename V, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_map_continue_or_fallback([[maybe_unused]] const C& collection, const V& nested,
                                               const cljonic::Vector<P, N>& path, std::size_t index, const F& not_found)
    -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at_or_fallback<V, P, N, I + 1, F>(nested, path, index + 1, not_found);
}

template <typename C, typename T, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_set_continue_or_fallback([[maybe_unused]] const C& collection, const T& nested,
                                               const cljonic::Vector<P, N>& path, std::size_t index, const F& not_found)
    -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at_or_fallback<T, P, N, I + 1, F>(nested, path, index + 1, not_found);
}

template <typename C, typename T, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_vector_continue_or_fallback([[maybe_unused]] const C& collection, const T& nested,
                                                  const cljonic::Vector<P, N>& path, std::size_t index,
                                                  const F& not_found) -> get_in_result_t<C, P, N> {
    if constexpr (I + 1 == N) {
        return nested;
    }
    return get_in_at_or_fallback<T, P, N, I + 1, F>(nested, path, index + 1, not_found);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_map_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                         const F& not_found) -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using K = C::key_type;
    K key = path(index);
    if (!collection.contains(key)) {
        return static_cast<Result>(not_found);
    }
    using V = C::mapped_type;
    return get_in_map_continue_or_fallback<C, V, P, N, I, F>(collection, collection(key), path, index, not_found);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_set_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                         const F& not_found) -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using T = C::value_type;
    if (index >= N) {
        return static_cast<Result>(not_found);
    }
    if (index >= path.count()) {
        return static_cast<Result>(not_found);
    }
    T value = path(index);
    if (!collection.contains(value)) {
        return static_cast<Result>(not_found);
    }
    return get_in_set_continue_or_fallback<C, T, P, N, I, F>(collection, collection(value), path, index, not_found);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_vector_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                            const F& not_found) -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    using T = C::value_type;
    const auto normalized = get_in_valid_index(collection, path, index);
    if (!normalized) {
        return static_cast<Result>(not_found);
    }
    if (*normalized >= collection.count()) {
        return static_cast<Result>(not_found);
    }
    return get_in_vector_continue_or_fallback<C, T, P, N, I, F>(collection, collection(*normalized), path, index,
                                                                not_found);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_string_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                            const F& not_found) -> get_in_result_t<C, P, N> {
    using Result = get_in_result_t<C, P, N>;
    const auto normalized = get_in_valid_index(collection, path, index);
    if (!normalized) {
        return static_cast<Result>(not_found);
    }
    if (*normalized >= collection.count()) {
        return static_cast<Result>(not_found);
    }
    return collection(*normalized);
}

template <typename C, typename P, std::size_t N, std::size_t I, typename F, collection_kind Kind>
struct get_in_fallback_dispatch;

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
struct get_in_fallback_dispatch<C, P, N, I, F, collection_kind::map> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i, const F& f)
        -> get_in_result_t<C, P, N> {
        return get_in_map_at_or_fallback<C, P, N, I, F>(c, p, i, f);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
struct get_in_fallback_dispatch<C, P, N, I, F, collection_kind::set> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i, const F& f)
        -> get_in_result_t<C, P, N> {
        return get_in_set_at_or_fallback<C, P, N, I, F>(c, p, i, f);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
struct get_in_fallback_dispatch<C, P, N, I, F, collection_kind::vector> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i, const F& f)
        -> get_in_result_t<C, P, N> {
        return get_in_vector_at_or_fallback<C, P, N, I, F>(c, p, i, f);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
struct get_in_fallback_dispatch<C, P, N, I, F, collection_kind::string> {
    static constexpr auto call(const C& c, const cljonic::Vector<P, N>& p, std::size_t i, const F& f)
        -> get_in_result_t<C, P, N> {
        return get_in_string_at_or_fallback<C, P, N, I, F>(c, p, i, f);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
struct get_in_fallback_dispatch<C, P, N, I, F, collection_kind::none> {
    static constexpr auto call([[maybe_unused]] const C& collection, [[maybe_unused]] const cljonic::Vector<P, N>& path,
                               [[maybe_unused]] std::size_t index, const F& not_found) -> get_in_result_t<C, P, N> {
        return static_cast<get_in_result_t<C, P, N>>(not_found);
    }
};

template <typename C, typename P, std::size_t N, std::size_t I, typename F>
constexpr auto get_in_at_or_fallback(const C& collection, const cljonic::Vector<P, N>& path, std::size_t index,
                                     const F& not_found) -> get_in_result_t<C, P, N> {
    return get_in_fallback_dispatch<C, P, N, I, F, collection_kind_of_v<C>>::call(collection, path, index, not_found);
}

} // namespace cljonic::concepts_detail

namespace cljonic::core {

/** \anchor GetIn
 * The \b get_in free function follows a bounded \ref Vector "Vector" path through nested \ref Map "Map", \ref Set
 * "Set", \ref Vector "Vector", and \ref String "String" values.
 *
 * An empty path returns the root unchanged. Map path elements are keys, Set path elements are values, and Vector and
 * String path elements are integer indexes. A missing key or value, invalid index, or invalid intermediate level
 * returns the supplied not-found value or the default lookup value for the selected result type.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

using Inner = Map<int, int, 2>;
using Root = Map<int, Inner, 2>;

int main() {
  constexpr Root root{map_entry(1, Inner{map_entry(2, 42)})};
  constexpr auto path = vector(1, 2);
  static_assert(get_in(root, path) == 42);
  static_assert(get_in(root, vector<int, 2>(1, 9), -1) == -1);
  constexpr auto empty = vector<int>();
  static_assert(get_in(root, empty) == root);

  const auto runtime_key = 2;
  const auto runtime_inner = Inner{map_entry(runtime_key, 42)};
  const Root runtime_root{map_entry(1, runtime_inner)};
  const auto result = get_in(runtime_root, vector(1, runtime_key));
  return result == 42 ? 0 : 1;
}
~~~~~
 */
template <typename C, typename P, std::size_t N>
    requires(cljonic::concepts_detail::get_in_admission_v<C, P, N>)
[[nodiscard]] constexpr auto get_in(const C& root, const cljonic::Vector<P, N>& path) noexcept
    -> cljonic::concepts_detail::get_in_result_t<C, P, N> {
    if constexpr (N == 0U) {
        return root;
    } else if (path.count() != N) {
        return cljonic::concepts_detail::get_in_result_t<C, P, N>{};
    } else {
        return cljonic::concepts_detail::get_in_at<C, P, N, 0>(root, path, 0);
    }
}

template <typename C, typename P, std::size_t N, typename F>
    requires(cljonic::concepts_detail::get_in_admission_v<C, P, N> &&
             (N == 0U || concepts::SafeImplicitConversion<cljonic::concepts_detail::get_in_result_t<C, P, N>, F>))
[[nodiscard]] constexpr auto get_in(const C& root, const cljonic::Vector<P, N>& path, const F& not_found) noexcept
    -> cljonic::concepts_detail::get_in_result_t<C, P, N> {
    if constexpr (N == 0U) {
        (void)not_found;
        return root;
    } else {
        if (path.count() != N) {
            return static_cast<cljonic::concepts_detail::get_in_result_t<C, P, N>>(not_found);
        }
        return cljonic::concepts_detail::get_in_at_or_fallback<C, P, N, 0, F>(root, path, 0, not_found);
    }
}

template <typename C, typename P, std::size_t N>
    requires(!cljonic::concepts_detail::get_in_admission_v<C, P, N>)
constexpr auto get_in([[maybe_unused]] const C& root, [[maybe_unused]] const cljonic::Vector<P, N>& path) noexcept
    -> void {
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::get_in: the root and every intermediate shape must be Map, Set, Vector, or String, "
                  "with exact path elements and valid index or lookup domains.");
}

template <typename C, typename P, std::size_t N, typename F>
    requires(!cljonic::concepts_detail::get_in_admission_v<C, P, N> ||
             (N != 0U && !concepts::SafeImplicitConversion<cljonic::concepts_detail::get_in_result_t<C, P, N>, F>))
constexpr auto get_in([[maybe_unused]] const C& root, [[maybe_unused]] const cljonic::Vector<P, N>& path,
                      [[maybe_unused]] const F& not_found) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<C, P, F>,
                  "cljonic::get_in: the fallback must safely convert to the nested lookup result type.");
}

template <typename C, typename P, typename... Args>
constexpr auto get_in([[maybe_unused]] const C& root, [[maybe_unused]] const P& path,
                      [[maybe_unused]] Args&&... args) noexcept -> void
    requires(!cljonic::concepts_detail::is_cljonic_collection_v<P>)
{
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::get_in: path must be exactly one cljonic::Vector.");
}

/** \anchor TryGetIn
 * The \b try_get_in free function performs nested lookup with explicit presence.
 *
 * It is present only when every path element resolves. Missing keys, invalid indexes, and incomplete paths are absent.
 *
 * \b Examples
 ~~~~~{.cpp}
 #include "cljonic.hpp"
 using namespace cljonic;
 using namespace cljonic::core;

 int main() {
   using Inner = Map<int, int, 2>;
   using Root = Map<int, Inner, 2>;
   constexpr auto root = Root{map_entry(1, Inner{map_entry(2, 42)})};
   constexpr auto present_path = vector(1, 2);
   constexpr auto absent_path = vector(1, 9);
   static_assert(present(try_get_in(root, present_path)));
   static_assert(!present(try_get_in(root, absent_path)));
   static_assert(deref(try_get_in(root, present_path)) == 42);
   static_assert(deref(try_get_in(root, absent_path), -1) == -1);

   const auto runtime_key = 2;
   const auto runtime_root =
       Root{map_entry(1, Inner{map_entry(runtime_key, 42)})};
   const auto runtime_present = try_get_in(runtime_root, vector(1, runtime_key));
   const auto runtime_absent = try_get_in(runtime_root, vector(1, 9));
   return present(runtime_present) && deref(runtime_present) == 42 &&
                  !present(runtime_absent) && deref(runtime_absent, -1) == -1
              ? 0
              : 1;
 }
 ~~~~~
 */
template <typename C, typename P, std::size_t N>
    requires(cljonic::concepts_detail::get_in_admission_v<C, P, N>)
[[nodiscard]] constexpr auto try_get_in(const C& root, const cljonic::Vector<P, N>& path) noexcept
    -> TryResult<cljonic::concepts_detail::get_in_result_t<C, P, N>> {
    using T = cljonic::concepts_detail::get_in_result_t<C, P, N>;
    if (cljonic::concepts_detail::get_in_present_impl<C, P, N, 0>(root, path, 0)) {
        return TryResult<T>{get_in(root, path), true};
    }
    return TryResult<T>{T{}, false};
}

template <typename C, typename P, std::size_t N>
    requires(!cljonic::concepts_detail::get_in_admission_v<C, P, N>)
constexpr auto try_get_in([[maybe_unused]] const C& root, [[maybe_unused]] const cljonic::Vector<P, N>& path) noexcept
    -> void {
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::try_get_in: the root and every intermediate shape must be Map, Set, Vector, or String, "
                  "with exact path elements and valid index or lookup domains.");
}

template <typename C, typename P, typename... Args>
constexpr auto try_get_in([[maybe_unused]] const C& root, [[maybe_unused]] const P& path,
                          [[maybe_unused]] Args&&... args) noexcept -> void
    requires(!cljonic::concepts_detail::is_cljonic_collection_v<P>)
{
    static_assert(cljonic::concepts_detail::dependent_false<C, P>,
                  "cljonic::try_get_in: path must be exactly one cljonic::Vector.");
}

template <typename... Args>
    requires(sizeof...(Args) != 2U)
constexpr auto try_get_in([[maybe_unused]] Args&&... args) noexcept -> void {
    static_assert(cljonic::concepts_detail::dependent_false<Args...>,
                  "cljonic::try_get_in: expected exactly a root and one cljonic::Vector path.");
}

} // namespace cljonic::core
