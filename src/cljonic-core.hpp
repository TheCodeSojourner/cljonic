#pragma once

#include <cljonic-config.hpp>

/** \mainpage
 * \anchor Core_Cheatsheet
 * # Cheatsheet
 *
 * ## Aliases
 *
 * Namespace                      | C++ Namespace Alias
 * ------------------------------ | ---------------------------------------------
 * \ref Namespace_Core "Core"               | namespace **core** = cljonic::core;
 * \ref Namespace_Set "Set Library"          | namespace **st** = cljonic::lib_set;
 * \ref Namespace_String "String Library"    | namespace **s** = cljonic::lib_string;
 *
 * ## Collection Types
 *
 * - \ref Map "Map", \ref MapEntry "MapEntry"
 * - \ref Queue "Queue"
 * - \ref Set "Set"
 * - \ref String "String"
 * - \ref Vector "Vector"
 *
 * ## Producer Types
 *
 * - \ref Cycle "Cycle"
 * - \ref Iterate "Iterate"
 * - \ref Range "Range"
 * - \ref Repeat "Repeat"
 * - \ref Repeatedly "Repeatedly"
 *
 * ## State Type
 *
 * - \ref Atom "Atom"
 *
 * ## Result Type
 *
 * - \ref TryResult "TryResult"
 *
 * ## Variant Type
 *
 * - \ref Variant "Variant"
 *
 * ## Core Functions
 *
 * Every Core function is declared in \c cljonic::core. Entries linked to documentation have implemented documentation.
 * Unlinked names include both planned functions and implemented functions without a dedicated cheatsheet link.
 *
 * - \ref Add "add", \ref AlternativeVariant "alternative(variant)", apply, \ref Assoc "assoc", \ref AssocIn "assoc_in",
 *   \ref AtomFactory "atom"
 * - \ref BitAnd "bit_and", \ref BitAndNot "bit_and_not", \ref BitClear "bit_clear", \ref BitFlip "bit_flip",
 *   \ref BitNot "bit_not", \ref BitOr "bit_or", \ref BitSet "bit_set", \ref BitShiftLeft "bit_shift_left",
 *   \ref BitShiftRight "bit_shift_right", \ref BitTest "bit_test", \ref BitXor "bit_xor", \ref ButLast "butlast"
 * - \ref CanAdd "can_add", \ref CanAssoc "can_assoc", \ref CanAssocIn "can_assoc_in", \ref CanBitShiftLeft "can_bit_shift_left",
 *   \ref CanBitShiftRight "can_bit_shift_right", \ref CanConj "can_conj", \ref CanDec "can_dec",
 *   \ref CanDiv "can_div", \ref CanGetVariant "can_get(variant)", \ref CanInc "can_inc", \ref CanMod "can_mod",
 *   \ref CanMult "can_mult", \ref CanNegate "can_negate", \ref CanQuot "can_quot",
 *   \ref CanRem "can_rem", \ref CanSub "can_sub",
 *   \ref ExplicitConversions "can_to", \ref ExplicitConversions "can_to_byte", \ref ExplicitConversions "can_to_char",
 *   \ref ExplicitConversions "can_to_count", \ref ExplicitConversions "can_to_double", \ref ExplicitConversions "can_to_float",
 *   \ref ExplicitConversions "can_to_index", \ref ExplicitConversions "can_to_int", \ref ExplicitConversions "can_to_long",
 *   \ref ExplicitConversions "can_to_long_double", \ref ExplicitConversions "can_to_long_long",
 *   \ref ExplicitConversions "can_to_short", \ref ExplicitConversions "can_to_size", \ref ExplicitConversions "can_to_uint",
 *   \ref ExplicitConversions "can_to_ulong", \ref ExplicitConversions "can_to_ulong_long",
 *   \ref ExplicitConversions "can_to_ushort", \ref CheckedArithmetic "can_unsigned_bit_shift_right"
 * - \ref CharacterIsValid "character_is_valid", \ref Comp "comp", \ref Compare "compare", \ref Complement "complement",
 *   \ref ConcatFunction "concat", \ref Conj "conj", \ref Constantly "constantly",
 *   \ref Contains "contains", \ref Count "count", \ref CountVariant "count(variant)",
 *   \ref Cycle "cycle"
 * - \ref Dec "dec", \ref Dedupe "dedupe", \ref Deref "deref(atom)", \ref TryResult "deref(TryResult)",
 *   \ref Disj "disj", \ref Dissoc "dissoc", \ref Distinct "distinct",
 *   \ref Div "div", \ref Drop "drop", \ref DropLast "drop_last", \ref DropWhile "drop_while"
 * - \ref Empty "empty", \ref Equal "equal", \ref EveryPred "every_pred"
 * - \ref Ffirst "ffirst", \ref FilterFunction "filter", \ref FiltervFunction "filterv", \ref Find "find",
 *   \ref First "first", \ref FitsInto "fits_into", fits_print, \ref Flatten "flatten", \ref Fnext "fnext",
 *   \ref Fnil "fnil",
 *   \ref Frequencies "frequencies"
 * - \ref Get "get", \ref GetVariant "get(variant)", \ref GetIn "get_in", \ref Greater "greater",
 *   \ref GreaterEqual "greater_equal", \ref GroupBy "group_by"
 * - \ref HasFfirst "has_ffirst", \ref HasFind "has_find", \ref HasFirst "has_first", \ref HasFnext "has_fnext",
 *   \ref HasGet "has_get", \ref HasGetIn "has_get_in", \ref HasLast "has_last", \ref HasNext "has_next",
 *   \ref HasNfirst "has_nfirst", \ref HasNth "has_nth", \ref HasPeek "has_peek",
 *   has_re_find, has_re_matches,
 *   \ref HasRest "has_rest", \ref HasSecond "has_second", \ref HasSome "has_some",
 *   \ref HashMapFactory "hash_map", \ref HashSetFactory "hash_set", \ref HoldsVariant "holds(variant)"
 * - \ref Identity "identity", \ref Inc "inc", \ref IndexVariant "index(variant)", \ref Interleave "interleave",
 *   \ref Interpose "interpose", \ref Into "into",
 *   \ref IsDistinct "is_distinct", \ref IsEmpty "is_empty", \ref IsEven "is_even", \ref IsEvery "is_every",
 *   \ref IsNegative "is_negative", \ref IsOdd "is_odd", \ref IsPositive "is_positive",
 *   \ref IsZero "is_zero", \ref Iterate "iterate"
 * - \ref Juxt "juxt"
 * - \ref KeepFunction "keep", \ref KeepIndexedFunction "keep_indexed", \ref KeysFunction "keys"
 * - \ref Last "last", \ref Less "less", \ref LessEqual "less_equal"
 * - make_keyword_enum_name_map, \ref MapFunction "map", \ref MapEntryFactory "map_entry",
 *   \ref MapIndexedFunction "map_indexed", \ref MapcatFunction "mapcat", \ref MapvFunction "mapv",
 *   \ref Max "max", \ref MaxKey "max_key", \ref MergeFunction "merge",
 *   \ref MergeWithFunction "merge_with", \ref Min "min", \ref MinKey "min_key",
 *   \ref Mod "mod", \ref Mult "mult"
 * - \ref Negate "negate", \ref Next "next", \ref Nfirst "nfirst", nnext, not_any, \ref NotEmpty "not_empty", \ref NotEqual "not_equal",
 *   not_every, \ref Nth "nth", \ref NthNext "nthnext", \ref NthRest "nthrest"
 * - partial, \ref Partition "partition", \ref PartitionAll "partition_all", \ref PartitionBy "partition_by",
 *   \ref Peek "peek", \ref Pop "pop",
 *   pr_str, print_to, prn_str
 * - \ref QueueFactory "queue", \ref Quot "quot"
 * - \ref RangeFactory "range", re_find, re_groups, re_matcher, re_matches, re_pattern, re_seq,
 *   \ref ReduceFunction "reduce", reduce_kv, reductions, \ref Rem "rem", remove, \ref RepeatFactory "repeat",
 *   \ref Repeatedly "repeatedly",
 *   replace, replicate, \ref Reset "reset", reset_vals, \ref Rest "rest", rseq
 * - \ref Second "second", select_keys, \ref Seq "seq", \ref Some "some", some_fn, sort, sort_by, \ref SplitAt "split_at",
 *   \ref SplitWith "split_with", str,
 *   \ref StringFactory "string",
 *   \ref Sub "sub", subvec, \ref Swap "swap", swap_vals
 * - \ref Take "take", \ref TakeLast "take_last", \ref TakeNth "take_nth", \ref TakeWhile "take_while", \ref ExplicitConversions "to",
 *   \ref ExplicitConversions "to_byte", \ref ExplicitConversions "to_char", \ref ExplicitConversions "to_count",
 *   \ref ExplicitConversions "to_double", \ref ExplicitConversions "to_float", \ref ExplicitConversions "to_index",
 *   \ref ExplicitConversions "to_int", \ref ExplicitConversions "to_long", \ref ExplicitConversions "to_long_double",
 *   \ref ExplicitConversions "to_long_long", \ref ExplicitConversions "to_short", \ref ExplicitConversions "to_size",
 *   \ref ExplicitConversions "to_uint", \ref ExplicitConversions "to_ulong", \ref ExplicitConversions "to_ulong_long",
 *   \ref ExplicitConversions "to_ushort", tree_seq, \ref TryFfirst "try_ffirst", \ref TryFind "try_find",
 *   \ref TryFirst "try_first", \ref TryFnext "try_fnext", \ref TryGet "try_get", \ref TryGetIn "try_get_in",
 *   \ref TryLast "try_last", \ref TryNfirst "try_nfirst", \ref TryNth "try_nth", \ref TryPeek "try_peek",
 *   \ref TrySome "try_some"
 * - \ref CheckedArithmetic "unsigned_bit_shift_right", update, update_in, update_keys, update_vals
 * - \ref ValsFunction "vals", \ref VariantFactory "variant", vec, \ref cljonic::vector "vector"
 * - zipmap
 *
 * See \ref ExplicitConversions "Explicit conversions" for numeric, character, and byte conversion policies, and \ref
 * CheckedArithmetic "Checked arithmetic" for fixed-width arithmetic and bitwise operations.
 *
 * ## Set Library Functions
 *
 * Plain names are planned entries that are not yet implemented.
 *
 * - fits_join, fits_set_algebra
 * - index, is_subset, is_superset
 * - join
 * - map_invert
 * - project
 * - rename, rename_keys
 * - select
 * - set_difference, set_intersection, set_union
 *
 * ## String Library Functions
 *
 * Plain names are planned entries that are not yet implemented.
 *
 * - can_parse_bool, can_parse_float, can_parse_int, capitalize
 * - ends_with, escape
 * - includes, index_of, is_blank
 * - join
 * - last_index_of, lower_case
 * - parse_bool, parse_float, parse_int
 * - re_quote_replacement, replace, replace_first, reverse
 * - split, split_lines, starts_with
 * - trim, trim_newline, triml, trimr
 * - upper_case
 */

/** \anchor Namespace_Core
 * The \b Core namespace provides the vast majority of \b cljonic functions. The current Core surface provides the
 * bounded collections and the active producers, and its free-function collection operations are introduced module by
 * module as their requirements are approved.
 */

#include <cljonic-arithmetic.hpp>
#include <cljonic-assoc-in.hpp>
#include <cljonic-assoc.hpp>
#include <cljonic-atom.hpp>
#include <cljonic-butlast.hpp>
#include <cljonic-can-assoc-in.hpp>
#include <cljonic-can-assoc.hpp>
#include <cljonic-can-conj.hpp>
#include <cljonic-character-is-valid.hpp>
#include <cljonic-collection-map.hpp>
#include <cljonic-collection-queue.hpp>
#include <cljonic-collection-set.hpp>
#include <cljonic-collection-string.hpp>
#include <cljonic-collection-variant.hpp>
#include <cljonic-collection-vector.hpp>
#include <cljonic-comp.hpp>
#include <cljonic-compare.hpp>
#include <cljonic-complement.hpp>
#include <cljonic-concat.hpp>
#include <cljonic-concepts.hpp>
#include <cljonic-conj.hpp>
#include <cljonic-constantly.hpp>
#include <cljonic-contains.hpp>
#include <cljonic-core-collection-maximum-element-count.hpp>
#include <cljonic-core-conversions.hpp>
#include <cljonic-count.hpp>
#include <cljonic-dedupe.hpp>
#include <cljonic-deref.hpp>
#include <cljonic-disj.hpp>
#include <cljonic-dissoc.hpp>
#include <cljonic-distinct.hpp>
#include <cljonic-drop-last.hpp>
#include <cljonic-drop.hpp>
#include <cljonic-empty.hpp>
#include <cljonic-equal.hpp>
#include <cljonic-every-pred.hpp>
#include <cljonic-ffirst.hpp>
#include <cljonic-filter.hpp>
#include <cljonic-find.hpp>
#include <cljonic-first.hpp>
#include <cljonic-fits-into.hpp>
#include <cljonic-flatten.hpp>
#include <cljonic-fnext.hpp>
#include <cljonic-fnil.hpp>
#include <cljonic-frequencies.hpp>
#include <cljonic-get-in.hpp>
#include <cljonic-get.hpp>
#include <cljonic-greater-equal.hpp>
#include <cljonic-greater.hpp>
#include <cljonic-group-by.hpp>
#include <cljonic-has-ffirst.hpp>
#include <cljonic-has-find.hpp>
#include <cljonic-has-first.hpp>
#include <cljonic-has-fnext.hpp>
#include <cljonic-has-get-in.hpp>
#include <cljonic-has-get.hpp>
#include <cljonic-has-last.hpp>
#include <cljonic-has-next.hpp>
#include <cljonic-has-nfirst.hpp>
#include <cljonic-has-rest.hpp>
#include <cljonic-has-second.hpp>
#include <cljonic-identity.hpp>
#include <cljonic-interleave.hpp>
#include <cljonic-interpose.hpp>
#include <cljonic-into.hpp>
#include <cljonic-is-distinct.hpp>
#include <cljonic-is-empty.hpp>
#include <cljonic-is-even.hpp>
#include <cljonic-is-every.hpp>
#include <cljonic-is-negative.hpp>
#include <cljonic-is-odd.hpp>
#include <cljonic-is-positive.hpp>
#include <cljonic-is-zero.hpp>
#include <cljonic-juxt.hpp>
#include <cljonic-keep.hpp>
#include <cljonic-keys.hpp>
#include <cljonic-last.hpp>
#include <cljonic-less-equal.hpp>
#include <cljonic-less.hpp>
#include <cljonic-map-indexed.hpp>
#include <cljonic-map.hpp>
#include <cljonic-mapcat.hpp>
#include <cljonic-mapv.hpp>
#include <cljonic-max-key.hpp>
#include <cljonic-max.hpp>
#include <cljonic-merge-with.hpp>
#include <cljonic-merge.hpp>
#include <cljonic-min-key.hpp>
#include <cljonic-min.hpp>
#include <cljonic-next.hpp>
#include <cljonic-nfirst.hpp>
#include <cljonic-not-empty.hpp>
#include <cljonic-not-equal.hpp>
#include <cljonic-nth-next.hpp>
#include <cljonic-nth-rest.hpp>
#include <cljonic-nth.hpp>
#include <cljonic-partition-all.hpp>
#include <cljonic-partition-by.hpp>
#include <cljonic-partition.hpp>
#include <cljonic-peek.hpp>
#include <cljonic-pop.hpp>
#include <cljonic-presence.hpp>
#include <cljonic-producer-cycle.hpp>
#include <cljonic-producer-drop-while.hpp>
#include <cljonic-producer-iterate.hpp>
#include <cljonic-producer-range.hpp>
#include <cljonic-producer-repeat.hpp>
#include <cljonic-producer-repeatedly.hpp>
#include <cljonic-producer-take-while.hpp>
#include <cljonic-reduce.hpp>
#include <cljonic-rest.hpp>
#include <cljonic-second.hpp>
#include <cljonic-seq.hpp>
#include <cljonic-some.hpp>
#include <cljonic-split-at.hpp>
#include <cljonic-split-with.hpp>
#include <cljonic-take-last.hpp>
#include <cljonic-take-nth.hpp>
#include <cljonic-take.hpp>
#include <cljonic-try-nfirst.hpp>
#include <cljonic-try-result.hpp>
#include <cljonic-vals.hpp>

namespace cljonic::core {}
