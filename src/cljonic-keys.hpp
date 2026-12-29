#pragma once

#include <cstddef>
#include <iterator>

#include <cljonic-collection-map.hpp>
#include <cljonic-concepts.hpp>

namespace cljonic::core {

/** \anchor KeysFunction
 * The \b keys free function returns the keys of exactly one Map as an owning, finite, lazy producer. The producer
 * preserves the Map and yields independent copies of its keys in the Map's logical traversal order.
 *
\b Examples
~~~~~{.cpp}
#include "cljonic.hpp"
using namespace cljonic;
using namespace cljonic::core;

int main() {
  constexpr auto source = hash_map(1, 10, 2, 20);
  constexpr auto result = keys(source);
  static_assert(equal(count(result), 2U));
  static_assert(equal(result, vector(1, 2)) || equal(result, vector(2, 1)));
  static_assert(equal(count(source), 2U));

  constexpr auto empty_keys = keys(hash_map<int, int, 4>());
  static_assert(equal(count(empty_keys), 0U));

  const auto runtime_source = hash_map(3, 30, 4, 40);
  const auto runtime_keys = keys(runtime_source);
  auto sum = 0;
  for (const auto key : runtime_keys) {
    sum += key;
  }
  return equal(sum, 7) && equal(count(runtime_source), 2U) ? 0 : 1;
}
~~~~~
 */
template <concepts::CljonicMap Map>
class KeysProducer;

template <typename K, typename V, std::size_t CapacityValue>
class KeysProducer<cljonic::Map<K, V, CapacityValue>> {
  public:
    using value_type = K;

    class const_iterator {
      public:
        using value_type = K;
        using difference_type = std::ptrdiff_t;

        constexpr const_iterator() noexcept = default;
        explicit constexpr const_iterator(const cljonic::Map<K, V, CapacityValue>& map, std::size_t index) noexcept
            : map_(&map), index_(index) {
        }

        [[nodiscard]] constexpr auto operator*() const noexcept -> const K& {
            return map_->begin()[index_].key;
        }

        constexpr auto operator++() noexcept -> const_iterator& {
            if (index_ < map_->count()) {
                ++index_;
            }
            return *this;
        }

        constexpr auto operator++(int) noexcept -> const_iterator {
            const_iterator previous = *this;
            ++(*this);
            return previous;
        }

        [[nodiscard]] friend constexpr auto operator==(const const_iterator& lhs, const const_iterator& rhs) noexcept
            -> bool {
            return lhs.map_ == rhs.map_ && lhs.index_ == rhs.index_;
        }

      private:
        const Map<K, V, CapacityValue>* map_ = nullptr;
        std::size_t index_ = 0U;
    };

    explicit constexpr KeysProducer(const cljonic::Map<K, V, CapacityValue>& map) noexcept : map_(map) {
    }

    [[nodiscard]] constexpr auto begin() const noexcept -> const_iterator {
        return const_iterator{map_, 0U};
    }

    [[nodiscard]] constexpr auto end() const noexcept -> const_iterator {
        return const_iterator{map_, map_.count()};
    }

    [[nodiscard]] constexpr auto count() const noexcept -> std::size_t {
        return map_.count();
    }

    [[nodiscard]] constexpr auto is_empty() const noexcept -> bool {
        return map_.count() == 0U;
    }

  private:
    cljonic::Map<K, V, CapacityValue> map_;
};

template <concepts::CljonicMap Map>
[[nodiscard]] constexpr auto keys(const Map& map) noexcept -> KeysProducer<Map> {
    return KeysProducer<Map>{map};
}

template <typename Arg>
    requires(!concepts::CljonicMap<Arg>)
constexpr auto keys([[maybe_unused]] const Arg& arg) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Arg>, "cljonic::keys: expected exactly one Map.");
}

template <typename... Args>
    requires(sizeof...(Args) != 1)
constexpr auto keys([[maybe_unused]] const Args&... args) noexcept -> void {
    static_assert(concepts_detail::dependent_false<Args...>, "cljonic::keys: expected exactly one Map.");
}

} // namespace cljonic::core

namespace cljonic::concepts_detail {
template <typename K, typename V, std::size_t CapacityValue>
struct producer_traits<cljonic::core::KeysProducer<cljonic::Map<K, V, CapacityValue>>> {
    static constexpr bool is_cljonic_producer = true;
    static constexpr bool supports_next_tail = false;
    static constexpr producer_kind kind = producer_kind::keys;
};
} // namespace cljonic::concepts_detail
