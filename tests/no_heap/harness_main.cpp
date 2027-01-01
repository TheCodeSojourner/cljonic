#include "probes.hpp"

namespace {
[[nodiscard]] auto no_heap_probe() noexcept -> bool {
    using namespace cljonic::no_heap::probes;
    return implicit_conversions_probe() && vector_storage() && vector_capacity() && atom_probe() && assoc_probe() &&
           assoc_in_probe() && can_assoc_probe() && can_conj_probe() && character_is_valid_probe() &&
           concepts_probe() && cycle_probe() && config_probe() && conj_probe() && contains_probe() &&
           conversion_probe() && max_count_probe() && arithmetic_probe() && core_probe() && count_probe() &&
           comp_probe() && compare_probe() && min_probe() && max_probe() && max_key_probe() && min_key_probe() &&
           greater_probe() && greater_equal_probe() && less_probe() && less_equal_probe() && disj_probe() &&
           dissoc_probe() && fits_into_probe() && get_probe() && get_in_probe() && into_probe() && identity_probe() &&
           constantly_probe() && complement_probe() && every_pred_probe() && fnil_probe() && juxt_probe() &&
           iterate_probe() && empty_probe() && is_empty_probe() && is_zero_probe() && is_positive_probe() &&
           is_negative_probe() && is_even_probe() && is_odd_probe() && is_every_probe() && first_probe() &&
           find_probe() && try_find_probe() && ffirst_probe() && fnext_probe() && nfirst_probe() && second_probe() &&
           has_first_probe() && has_second_probe() && try_lookup_sequence_family_probe() && has_ffirst_probe() &&
           has_fnext_probe() && has_next_probe() && has_rest_probe() && map_entry_probe() && map_probe() &&
           map_indexed_probe() && equal_probe() && not_equal_probe() && is_distinct_probe() && map_function_probe() &&
           keys_probe() && vals_probe() && merge_probe() && merge_with_probe() && reduce_function_probe() &&
           filter_probe() && keep_probe() && nfirst_probe() && keep_indexed_probe() && filterv_probe() &&
           take_probe() && drop_probe() && mapv_probe() && split_at_probe() && split_with_probe() &&
           take_last_probe() && take_nth_probe() && partition_probe() && partition_all_probe() &&
           partition_by_probe() && drop_last_probe() && butlast_probe() && last_probe() && nth_probe() &&
           take_while_probe() && drop_while_probe() && dedupe_probe() && distinct_probe() &&
           flatten_probe() && concat_probe() && mapcat_probe() && interleave_probe() && interpose_probe() &&
           frequencies_probe() && group_by_probe() && not_empty_probe() && next_probe() && peek_probe() &&
           pop_probe() && queue_probe() && range_probe() && repeat_probe() && repeatedly_probe() &&
           rest_probe() && same_type_argument_probe() && producer_storage_probe() && seq_probe() &&
           some_probe() &&
           set_probe() && string_probe() && variant_probe();
}
} // namespace

auto main() -> int {
    return no_heap_probe() ? 0 : 1;
}
