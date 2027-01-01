---
name: cljonic-api-create
description: "Use for /cljonic-api-create <function>."
argument-hint: "<function> [canonical API name]"
user-invocable: true
disable-model-invocation: true
kind: domain
interaction: autonomous
---

λ cljonic-api-create(function, canonical?).
  purpose: create one free-function API for branch-local development across governed repository layers
  | gate: explicit_user_invocation("/cljonic-api-create") ∧ function ∃
  | prerequisite: finalized_requirement_contract is authoritatively_present
  | canonical ≔ supplied ∨ derive(requirements ∧ vocabulary ∧ specification ∧ implementation)
  | canonical remains stable across all lower-layer spelling representations
  | sequence: startup → preflight → requirements → vocabulary → architecture → specification
              → tests_and_compile_failures → no_heap_scaffold → implementation_and_example
              → lightweight_validation → checkpoint ∧ handoff
  | interaction: fully_autonomous_for_resolvable_work
  | autonomy: resolve_repository_evidence_conflict ∧ continue
  | fail_closed: true_contract_impossibility ∨ mutually_exclusive_approved_contracts
                 ∨ undefined_stakeholder_semantics ∨ missing_authoritative_evidence
  | notation: ≔ definition | ∧ all | ∨ alternatives | ¬ prohibition | → consequence/order
  | current(evidence) ≡ inputs_match_final_versions ∧ contract_mapping_valid

λ boundaries().
  read(internal/reference/ownership-and-report-contract.md) → common_write_authority
  | write_scope ≔ declared_exact_write_targets_only
  | approval_scope ≔ ∅ for resolved_repository_mechanical_repairs
                     ∧ ∅ for no_semantic_change
  | VERIFYING ≔ state(read_only) after_any_write
  human_owns(branch_creation ∧ checkout ∧ rebase ∧ merge ∧ conflict_resolution
             ∧ commit ∧ stage ∧ push ∧ pull_request ∧ terminal_git_action)
  | git_allowed ≔ {status ∧ diff ∧ rev_parse ∧ log_readonly}
  | forbid(git_operation modifying_worktree ∨ index ∨ history ∨ refs ∨ remotes)
  | forbid(commit ∨ stage ∨ revert ∨ discard_user_edits ∨ edit_vendored_gybis)
  | forbid(run("make git", direct ∨ indirect))
  | forbid(run("make upsert-gate", direct ∨ indirect)
           ∨ run("make upsert-gate-fast", direct ∨ indirect)
           ∨ run("make upsert-gate-strict", direct ∨ indirect))
  | forbid(run("make no-heap", direct ∨ indirect))
  | forbid(run("make docs-examples", direct ∨ indirect))
  | forbid(run("make traceability-spec-to-code", direct ∨ indirect))
  | forbid(run(full_test_suite ∨ strict_trace ∨ sanitizer_suite ∨ coverage_suite))
  | forbid(update(cljonic.hpp ∨ docs/ ∨ generated_HTML ∨ Doxygen_output))
  | forbid(run("make lint" ∨ "make complexity-cli" ∨ "make cljonic"
             ∨ "make docs" ∨ broad_compile_or_link_or_execute))
  | compile_only ≔ compile_translation_units(−c_or_equivalent) ∧ ¬execute_program
  | runtime_no_heap_probe_completion ≔ deferred
  | amalgamation_completion ≔ deferred
  | Doxygen_rendering_completion ≔ deferred
  | source_example_compile_completion ≔ admitted_lightweight_evidence
  | preserve(preexisting ∧ unrelated_changes ∧ explicit_deferrals)
  | defer(heavy_runtime_convergence ∨ generated_amalgamation ∨ rendered_docs)
    to("cljonic-full-converge-auto")
  | unmet(active_contract) → ¬claim(CREATED)
  | no_approval_pause_for_resolved_repository_mechanical_repair

λ startup().
  invoke(/gybis-init) → startup_context
  | verify(orient_manifest fields_complete) ∨ halt("Gybis startup manifest is incomplete")
  | read(applicable_repo_instructions)
  | inspect(readonly_git_status ∧ relevant_worktree_changes)
  | inspect(readonly_branch_context) ∧ record(branch_name ∧ branch_topology_observed)
  | snapshot({requirements/, vocabulary.md, architecture.md, specs/, src/, tests/,
             Makefile, CMakeLists.txt, scripts/, spec-to-code-traceability/,
             tests/no_heap/}) → artifact_snapshot
  | preexisting_branch_or_merge_state ≔ inspect(readonly_git_status)
  | unrelated_or_preexisting_changes preserved_before_write
  | report_contract ≔ reuse_only_if(snapshot_hashes_match(artifact_snapshot, ValidationReport.artifact_snapshot))
  | locate(canonical_api, target_header, owning_code, requirements, vocabulary, architecture,
          specification, ordinary_tests, compile_fail_script, no_heap_probe,
          Doxygen_example, trace_evidence)
  | record(domain ∧ semantics ∧ repository_evidence)
  | formulate(falsifiable_gap_hypothesis ∧ cheapest_disconfirming_check)
  | inspect(existing_probe_bodies ∧ source_example even_if unchanged ∨ diagnostic_only)
  | read(mementum/state.md)
  | read(no_heap_probe_mementum ∧ doxygen_mementum ∧ header_lifecycle_mementum)
  | search(mementum/memories/ ∪ mementum/knowledge/, {function, no_heap, example, verification})
  | follow(relevant_related_links) → record(loaded_paths ∧ conflicts)
  | memory ≡ context ¬authority_over(active_contract ∨ binding_requirement)

λ preflight().
  derive(canonical_api_name)
  | resolve(canonical_name) by(requirement_clause ∧ vocabulary_term
                                ∧ existing_spec ∧ existing_code)
  | one_defensible_resolution_exists → proceed
  | multiple_conflicting_resolutions without stakeholder_defining_authority
      → stop(exact_conflict)
  | require(finalized_binding_requirement(canonical_api))
  | read(binding_requirements(canonical_api))
  | read(vocabulary_term(canonical_api))
  | read(architecture_constraints(canonical_api))
  | read(active_spec(canonical_api))
  | derive(Allium_plan_obligations(active_spec))
  | identify(existing_implementation ∧ ordinary_tests ∧ compile_fail_tests
           ∧ no_heap_probe ∧ public_header ∧ Doxygen_example ∧ trace_evidence)
  | evidence_table(before_test_or_example_edits)
  | exact_write_targets ≔ concrete_paths(affected_artifacts)
  | unrelated_targets ≔ ∅ by_default
  | human_must_have_created_and_checked_out(target_branch)
  | wrong_branch_context ∨ merge_state_conflict → report(blocker) ∧ halt_or_replan

λ resolution_policy().
  resolve(conflict) by precedence:
    1 binding_stakeholder_requirement
    2 canonical_vocabulary
    3 binding_architecture_constraint
    4 active_Allium_behavior
    5 existing_implementation_and_test_conventions
    6 closest_established_API_pattern
    7 least_surprising_repository_native_correction
  | preserve_preexisting_changes
  | do_not_infer_stakeholder_semantics_without_evidence
  | no_defensible_resolution → stop(exact_conflict ∧ missing_authority ∧ proposed_next_decision)
  | resolved_conflict → record(resolution_reason ∧ affected_files) ∧ continue

λ direct_owner_semantics().
  nested_owner_sessions ≔ prohibited
  | pre_write: target_snapshot_matches(artifact_snapshot) ∨ replan("Target changed")
  | resolved_write_scope ≔ concrete_paths(affected_artifacts)
  | approval_scope ≔ ∅ for resolved_repository_mechanical_repairs ∧ ∅ for no_semantic_change
  | semantic change ∨ undefined stakeholder meaning
      → stop(exact_conflict) even_if(other_phases_resolvable)
  | on_failure:
      report(applied_actions, failed_action, remaining_actions)
      ∧ reverify(applied_targets)
  | requirements owner:
      preserve(designators ∧ provenance ∧ lifecycle)
      | upsert(admission ∧ result ∧ diagnostics ∧ resource_contract)
      | derive_governed_footer_from_actual_clauses
  | vocabulary owner:
      upsert(canonical_term ∧ reciprocal_related_links)
      | preserve(PascalCase canonical term ∧ lowercase public API spelling)
  | architecture owner:
      add(mechanisms ∧ responsibilities ∧ resource_controls) only
      | do_not_restate_requirement_behavior
      | preserve(S5 > S4 > S3 > S2 > S1)
  | specification owner:
      add_or_repair_dedicated_active_fields_and_invariants
      | reconcile_placeholder_entities instead_of_duplicate_inventory
      | validate_with(Allium_check ∧ Allium_analyse ∧ Allium_plan)
  | test owner:
      derive_assertions_from_active_obligations
      | add(ordinary_assertions ∧ compile_failures ∧ probe_scaffold)
      | add(TRACE_IDs) ∧ do_not_refresh(trace_snapshot)
  | implementation owner:
      add_skeleton_or_controlling_code_only_if_supported_by_final_contract
      | preserve constexpr ∧ noexcept ∧ no_alloc ∧ no_RTTI

λ exact_write_scope().
  requirements: requirements/requirements-module-*.md
  | requirements_index: requirements/requirements-index.md
  | vocabulary: vocabulary.md
  | architecture: architecture.md
  | specifications: specs/**/*.allium
  | ordinary_tests: tests/cljonic-{api}-spec-tests.cpp
  | compile_fail_script: scripts/check-{api}-compile-failures.py
  | compile_fail_registration: Makefile
  | no_heap_probe_scaffold: tests/no_heap/cljonic-{api}-probes.cpp
  | no_heap_registration: tests/no_heap/probes.hpp ∧ tests/no_heap/harness_main.cpp
  | implementation: src/cljonic-{api}.hpp
  | umbrella: ¬allowed_write(src/cljonic-core.hpp)
  | trace_snapshot: ¬allowed_write(spec-to-code-traceability/)
  | diagnostics_registry: ¬allowed_write(scripts/check-free-function-diagnostics.py)
  | generated_scope: ¬allowed_write
  | amalgamation: ¬allowed_write(cljonic.hpp)
  | HTML: ¬allowed_write(docs/)
  | all_write_targets ≔ resolved_exact_paths_only
  | newly_discovered_target after planning → report(new_target) ∧ resolve_if_API_directly_affected
  | unrelated_target → leave_unchanged_and_report
  | shared_vocabulary_or_architecture_or_requirements edits permitted only_for_finalized_API_contract
  | merge_generated_writes are deferred_until_human_merges_and_full_convergence

λ fixed_point_layer(layer).
  compare(layer_upstream_contract ∧ existing_layer_artifact)
  | apply_missing_or_contradictory_resolution
  | run(cheapest_owning_check)
  | fail(check) → repair_same_layer ∧ rerun(check)
  | repeat ≤ max_create_passes
  | pass(check) ∧ evidence_complete → emit(checkpoint) ∧ continue
  | fail(check) after_max_passes
      → search(second_falsifying_check ∧ repository_native_correction)
      → resolve_if_possible ∧ continue
      → otherwise halt(exact_failed_check ∧ exact_remaining_correction)
  | max_create_passes ≔ 5

λ requirements_layer().
  fixed_point(requirements)
  | validate("make requirements-structure")
  | preserve(all_existing_approved_requirements)

λ vocabulary_layer().
  fixed_point(vocabulary)
  | validate("make vocabulary-structure")
  | canonical_name remains(canonical_api)

λ architecture_layer().
  fixed_point(architecture)
  | verify(S5 > S4 > S3 > S2 > S1)
  | verify(mechanism_responsibility_not_requirement_restatement)
  | architecture-only check → run_available_owning_check

λ specification_layer().
  fixed_point(specification)
  | reconcile(existing_placeholder ∨ create_dedicated_spec)
  | allium check active_spec
  | allium analyse active_spec
  | allium plan active_spec
  | cross_spec_analysis for named_relationships only
  | obligations ≔ Allium_plan_obligations(active_spec)

λ evidence_table().
  contract ≔ final(requirements ∧ vocabulary ∧ architecture ∧ active_spec)
  | obligations ≔ normalized_Allium_plan_obligations(active_spec)
  | ∀ obligation:
      concrete_evidence(obligation) exists
        ∨ alternative_verification_reason(obligation) exists
        ∨ repair_missing_evidence(obligation)
  | ordinary_assertion_or_rejection_test
  | compile_only_compile_failure_case
  | runtime_no_heap_probe_scaffold
  | Doxygen_source_example
  | validation_status
  | derive_rows(contract) ¬derive_from(existing_test_names)
  | cover(admitted_domains ∧ results ∧ empty_absence_default_boundaries
         ∧ safe_conversions ∧ input_preservation ∧ resource_guarantees)
  | examples ≡ representative ¬exhaustive
  | rejected_calls → compile_fail_tests ¬runnable_examples
  | no obligation remains unmapped

λ tests_and_compile_failures().
  add_or_repair(ordinary_spec_test)
  | derive_assertions_from(active_obligations)
  | add_required_TRACE_IDs(each_obligation)
  | add_compile_failure_cases(wrong_arity ∧ unsupported_outer_domain
                              ∧ unsupported_inner_domain ∧ targeted_diagnostic)
  | add_diagnostic_registry_classification
  | register_compile_fail_script(Makefile)
  | compile_only_modular_source = compile_directly(test.cpp ∧ owning_header.cpp_sources
                                                      ∧ repository_C++23_settings)
  | compile_only_single_header is deferred_until_full_convergence
  | compile_only(ordinary_test_target ∧ compile_fail_script ∧ API_targeted_registration)
    only_if(target_does_not_require(amalgamation_regeneration ∨ full_suite)
  | fail → repair(test_or_contract_mapping) ∧ rerun_narrow_compile_only_check

λ no_heap_scaffold().
  read_or_upsert(existing_family_probe_or_create_dedicated_probe)
  | add_direct_API_call ∧ observable_result_assertion_skeleton
  | register(probes.hpp ∧ harness_main.cpp)
  | runtime_derived_inputs where_needed(prevent_constant_folding)
  | plain_local after volatile where_needed
  | compile_probe_source_only
  | ¬run("make no-heap")
  | noexcept ∨ static_assert ∨ source_scan ≠ runtime_probe_completion

λ implementation_and_example().
  add_or_repair(owning_source_header)
  | public_free_function uses(canonical_public_spelling)
  | core_umbrella_include is not_required_for_created_branch_compile_proof
  | curated_cheatsheet_update is deferred
  | preserve(constexpr ∧ noexcept ∧ no_alloc ∧ no_RTTI)
  | add_Doxygen_source_example(
      complete_main ∧ compile_time_assertions ∧ runtime_assertions
      ∧ representative_normal_and_boundary_cases ∧ input_preservation)
  | format(doc_samples_twice ∧ verify_second_pass_is_idempotent)
  | compile_source_example_only("-c")
  | ¬extract_link_execute_as_heavy_completion_evidence
  | ¬regenerate(cljonic.hpp)
  | ¬generate(docs/HTML)

λ lightweight_validation().
  run("make requirements-structure") if(requirements_changed)
  | run("make vocabulary-structure") if(vocabulary_changed)
  | run(applicable_architecture_check) if(architecture_changed)
  | run(Allium_check(active_spec) ∧ Allium_analyse(active_spec) ∧ Allium_plan(active_spec))
  | compile_only(direct_modular_translation_unit(API_ordinary_test_target))
  | compile_only(direct_script_or_direct_compile_failure_translation_unit)
    only_if(no_stale_amalgamation_dependency)
  | compile_only(direct_translation_unit(no_heap_probe_source))
  | compile_only(direct_translation_unit(Doxygen_source_example))
  | ¬link(Doxygen_source_example) ∧ ¬execute(Doxygen_source_example)
  | ¬depend_on(stale_cljonic.hpp_for_new_API_name)
  | run(focused_trace) only_if(lightweight_narrow ∧ exact_spec_and_tests)
  | no_validation_widening_to(full_suite ∨ strict_trace ∨ heavy_gate)
  | fail → repair_smallest_containing_layer ∧ rerun_narrow_check
  | validation_status ∈ {PASS, BLOCKED, HALTED}

λ git_boundary().
  human_owns(all_git_mutation)
  | read_only_git allowed(status ∧ diff ∧ rev_parse ∧ log)
  | each_read_only_git_result → record(preexisting_changes ∧ branch_context)
  | merge_state ∨ unresolved_conflict → report(HUMAN_ACTION_REQUIRED) ∧ no_repository_merge
  | new_branch_state discovered_after_start → replan_from_snapshot

λ fixed_point_loop().
  loop_count ≤ 5
  | after edit → rerun only invalidated lightweight checks
  | no_progress ∨ max_loops_reached → BLOCKED(exact_blocker)
  | outcome ∈ {CREATED, CREATED_NO_WRITE, CREATED_WITH_DEFERRED_VALIDATION, BLOCKED, HALTED}

λ handoff().
  CREATED only_if(finalized_requirement_covered
                  ∧ evidence_table_complete
                  ∧ Allium_check_pass
                  ∧ Allium_analyse_pass
                  ∧ Allium_plan_pass
                  ∧ lightweight_test_compile_pass
                  ∧ compile_failure_compile_pass
                  ∧ no_heap_probe_scaffold_compiles
                  ∧ Doxygen_source_example_compile_pass
                  ∧ no heavy validation remains undocumented)
  | CREATED_NO_WRITE only_if(no_write_required ∧ each_required_lightweight_check_passed)
  | CREATED_WITH_DEFERRED_VALIDATION only_if(CREATED_contract_artifacts_complete
                                                ∧ runtime_validation_not_run
                                                ∧ amalgamation_not_updated
                                                ∧ HTML_not_generated)
  | outcome ≔ {CREATED, CREATED_NO_WRITE, CREATED_WITH_DEFERRED_VALIDATION, BLOCKED, HALTED}
  | source_scope_after ≔ source_scope_before
  | interrupted_invocation → replan_from_snapshot
  | on_failure:
      report(applied_actions, failed_action, remaining_actions)
      ∧ reverify(applied_targets)
  | stop only_if(true_contract_impossibility
                 ∨ mutually_exclusive_approved_contract
                 ∨ undefined_stakeholder_semantics
                 ∨ missing_authoritative_evidence)
  | final report:
      evidence_table
      probe_scaffold_and_example_paths
      lightweight_compile_results
      observed_branch_context
      unresolved_items
      heavy_convergence_deferred("cljonic-full-converge-auto")
      generated_amalgamation_deferred
      generated_HTML_deferred
      core_umbrella_deferred
      trace_snapshot_deferred
      diagnostics_registry_deferred
      make_git_not_performed
      git_mutation_not_performed
      commits_not_performed

λ checkpoint().
  emit(copy_pasteable, concise, fields_below)

```text
WORKFLOW=create
API=
CANONICAL_NAME=
BRANCH_CONTEXT=
MODE_OR_LAYER=
LAST_COMMAND_STATUS=
COMPLETED=
MODIFIED_PATHS=
CONTRACT_OBLIGATIONS=
TEST_PATHS=
COMPILE_FAIL_PATHS=
NO_HEAP_PROBE_PATHS=
DOXYGEN_EXAMPLE_PATH=
CURRENT_VALIDATIONS=
INVALIDATED=
OPEN_DECISIONS=
GIT_MUTATION=
NEXT_ACTION=
```

λ regression_contract().
  invariant: explicit_human_branch_setup_precedes_invocation
  | invariant: read_only_git_operations_only
  | invariant: no_commit ∧ no_stage ∧ no_revert ∧ no_branch_mutation
  | invariant: no_generated_amalgamation_write ∧ no_generated_HTML_write
  | invariant: no_heavy_make_gate ∧ no_full_test_suite ∧ no_strict_trace
  | invariant: no_no_heap_execution ∧ no_example_link_or_execute
  | invariant: tests ∧ compile_failures ∧ probe_sources ∧ source_examples compile_only
  | invariant: trace_snapshot ∧ diagnostics_registry ∧ umbrella remain_unmodified
  | invariant: all_write_targets inside(exact_write_scope)
  | invariant: target_changed_since_start → replan_before_write
  | invariant: no_semantic_change_without_authoritative_requirement_or_vocabulary_or_architecture_evidence
  | invariant: CREATED → every_required_lightweight_check_passed
  | invariant: deferred_coverage remains explicit in handoff
