#include "cljonic-no-heap-api.hpp"
#include "poison.hpp"
#include "probes.hpp"

#include <array>

namespace cljonic::no_heap::probes {

namespace {
[[nodiscard]] auto predicate_tail_probe() noexcept -> bool {
    volatile int raw = 1;
    const int value = raw;
    int calls = 0;
    const auto source = vector(value, value + 1, value + 3, value);
    const auto predicate = [&calls, limit = value + 2](int n) noexcept {
        ++calls;
        return n < limit;
    };
    const auto prefix = take_while(predicate, source);
    const auto suffix = drop_while(predicate, source);
    const auto prefix_tail = next(prefix);
    const auto suffix_tail = rest(suffix);
    if (calls != 0 || first(prefix_tail) != value + 1 || first(suffix_tail) != value) {
        return false;
    }
    calls = 0;
    const auto rotated = next(cycle(cycle(prefix)));
    if (first(rotated) != value + 1) {
        return false;
    }
    return equal(into(Vector<int, 4>{}, rotated), vector(value + 1, value, value + 1, value)) &&
           count(next(prefix_tail)) == 0 && first(next(cycle(suffix))) == value;
}
} // namespace

[[nodiscard]] auto next_probe() noexcept -> bool {
    volatile int first_raw = 11;
    volatile int second_raw = 22;
    volatile int third_raw = 33;
    const int first = first_raw;
    const int second = second_raw;
    const int third = third_raw;

    const auto vector = Vector<int, 3>{first, second, third};
    const auto vector_before = vector;
    const auto vector_tail = next(vector);
    const auto queue = Queue<int, 3>{first, second, third};
    const auto queue_before = queue;
    const auto queue_tail = next(queue);
    const auto map = Map<int, int, 2>{MapEntry{first, second}, MapEntry{second, third}};
    const auto map_before = map;
    const auto map_tail = next(map);
    const auto set = Set<int, 3>{first, second, third};
    const auto set_before = set;
    const auto set_tail = next(set);
    volatile char first_char_raw = 'a';
    volatile char second_char_raw = 'b';
    volatile char third_char_raw = 'c';
    const char first_char = first_char_raw;
    const char second_char = second_char_raw;
    const char third_char = third_char_raw;
    const std::array text_input{first_char, second_char, third_char};
    const auto text = String<3>{text_input};
    const auto text_before = text;
    const auto text_tail = next(text);
    const auto finite_repeat = Repeat<int>{3U, first};
    const auto finite_repeat_before = finite_repeat;
    const auto finite_repeat_tail = next(finite_repeat);
    const auto finite_repeat_tail_values = into(Vector<int, 2>{}, finite_repeat_tail);
    const auto unbounded_repeat = Repeat<int>{second};
    const auto unbounded_repeat_tail = next(unbounded_repeat);
    const auto repeated_unbounded_repeat_tail = next(unbounded_repeat_tail);
    const auto unbounded_repeat_tail_values = into(Vector<int, 2>{}, unbounded_repeat_tail);
    const auto repeated_unbounded_repeat_tail_values = into(Vector<int, 2>{}, repeated_unbounded_repeat_tail);
    const auto finite_range = Range<int>{1, 8, 2};
    const auto finite_range_before = finite_range;
    const auto finite_range_tail = next(finite_range);
    const auto finite_range_tail_values = into(Vector<int, 3>{}, finite_range_tail);
    const auto empty_range = Range<int>{5, 0, 1};
    const auto empty_range_tail = next(empty_range);
    const auto unbounded_range = Range<int>{second, third, 0};
    const auto unbounded_range_tail = next(unbounded_range);
    const auto repeated_unbounded_range_tail = next(unbounded_range_tail);
    const auto unbounded_range_tail_values = into(Vector<int, 2>{}, unbounded_range_tail);
    const auto finite_cycle = cycle(Vector<int, 3>{first, second, third});
    const auto finite_cycle_tail = next(finite_cycle);
    const auto finite_cycle_tail_values = into(Vector<int, 5>{}, finite_cycle_tail);
    const auto unbounded_cycle = cycle(cycle(Vector<int, 3>{first, second, third}));
    const auto unbounded_cycle_tail = next(unbounded_cycle);
    const auto unbounded_cycle_tail_values = into(Vector<int, 5>{}, unbounded_cycle_tail);
    const auto iterate_tail = next(iterate([](const int value) noexcept { return value + 1; }, first));
    const auto repeatedly_tail = next(repeatedly(3U, [first]() noexcept { return first; }));
    const auto repeatedly_tail_values = into(Vector<int, 2>{}, repeatedly_tail);

    return vector_tail.count() == 2U && vector_tail(0U) == second && vector_tail(1U) == third &&
           queue_tail.count() == 2U && queue_tail(0U) == second && queue_tail(1U) == third && map_tail.count() == 1U &&
           set_tail.count() == 2U && text_tail.count() == 2U && text_tail(0U) == second_char &&
           text_tail(1U) == third_char && count(finite_repeat_tail) == 2U &&
           fits_into(Vector<int, 2>{}, finite_repeat_tail) && finite_repeat_tail_values(0U) == first &&
           finite_repeat_tail_values(1U) == first && count(unbounded_repeat_tail) + 1U >= count(unbounded_repeat) &&
           finite_range_tail_values(0U) == 3 && finite_range_tail_values(1U) == 5 &&
           finite_range_tail_values(2U) == 7 && is_empty(empty_range_tail) &&
           count(unbounded_range_tail) + 1U >= count(unbounded_range) &&
           count(finite_cycle_tail) == count(finite_cycle) - 1U &&
           count(unbounded_cycle_tail) + 1U >= count(unbounded_cycle) &&
           into(Vector<int, 1>{}, iterate_tail)(0U) == first + 1 && count(repeatedly_tail) == 2U &&
           next(Vector<int, 0>{}).count() == 0U && next(Vector<int, 4>{}).count() == 0U && predicate_tail_probe();
}

} // namespace cljonic::no_heap::probes
