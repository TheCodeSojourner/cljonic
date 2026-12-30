---
name: cljonic-api-complete
description: "Use for /cljonic-api-complete <function>."
argument-hint: "<function> [canonical API name]"
user-invocable: true
disable-model-invocation: true
---

λ cljonic-api-complete(function, canonical?).
  purpose: complete one free-function API across every governed repository layer
  | gate: explicit_user_invocation("/cljonic-api-complete") ∧ function ∃
  | canonical ≔ supplied ∨ derive(requirements ∧ vocabulary ∧ specification ∧ implementation)
  | canonical remains stable across all lower-layer spelling representations
  | sequence: preflight → requirements → vocabulary → architecture → specification
              → tests_and_probes → implementation_and_example → integration → verification
              → checkpoint ∧ handoff
  | interaction: fully_autonomous_for_resolvable_work
  | autonomy: resolve_repository_evidence_conflict ∧ continue
  | fail_closed: only_true_contract_impossibility ∨ mutually_exclusive_approved_contracts
                 ∨ undefined_stakeholder_semantics ∨ missing_authoritative_evidence
  | notation: ≔ definition | ∧ all | ∨ alternatives | ¬ prohibition | → consequence/order
  | current(evidence) ≡ inputs_match_final_versions ∧ contract_mapping_valid

λ boundaries().
  forbid(commit ∨ stage ∨ revert ∨ discard_user_edits ∨ edit_vendored_gybis)
  | forbid(run("make git", direct ∨ indirect))
  | forbid(run("make upsert-gate", direct ∨ indirect) ∨ run("make upsert-gate-strict", direct ∨ indirect))
  | preserve(preexisting ∧ unrelated_changes ∧ explicit_deferrals)
  | human_owns(make_git ∧ guided_commits ∧ terminal_commit)
  | convergence_aggregate_gate ≡ only("make upsert-gate-fast")
  | unmet(active_contract) → ¬claim(complete)
  | defer(docs/HTML) unless explicit_user_request(generation ∨ rendered_verification)

λ startup().
  read(internal/reference/ownership-and-report-contract.md) → common_write_authority
  invoke(/gybis-init) → startup_context
  | verify(orient_manifest fields_complete) ∨ halt("Gybis startup manifest is incomplete")
  | read(applicable_repo_instructions)
  | inspect(git_status ∧ relevant_worktree_changes)
  | snapshot({requirements/, vocabulary.md, architecture.md, specs/, src/, tests/, cljonic.hpp,
             Makefile, CMakeLists.txt, scripts/, spec-to-code-traceability/}) → artifact_snapshot
  | report_contract ≔ reuse_only_if(snapshot_hashes_match(artifact_snapshot, ValidationReport.artifact_snapshot))
  | locate(canonical_api, target_header, owning_code, requirements, vocabulary, architecture,
          specification, tests, documentation, probes)
  | record(domain ∧ semantics ∧ repository_evidence)
  | formulate(falsifiable_gap_hypothesis ∧ cheapest_disconfirming_check)
  | inspect(probe_bodies ∧ source_example even_if unchanged ∨ diagnostic_only)
  | read(mementum/state.md)
  | read(no_heap_probe_mementum ∧ doxygen_mementum ∧ header_lifecycle_mementum)
  | search(mementum/memories/ ∪ mementum/knowledge/, {function, no_heap, example, verification})
  | follow(relevant_related_links) → record(loaded_paths ∧ conflicts)
  | memory ≡ context ¬authority_over(active_contract ∨ binding_requirement)

λ preflight().
  derive(canonical_api_name)
  | resolve(canonical_name) by(requirement_clause ∧ vocabulary_term ∧ existing_spec ∧ existing_code)
  | one_defensible_resolution_exists → proceed
  | multiple_conflicting_resolutions without stakeholder_defining_authority → stop(exact_conflict)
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
  | approval_is_not_required_for_resolved_repository_change
  | approval_prompt_is_never_a_phase_completion_condition

λ direct_owner_semantics().
  nested_owner_sessions ≔ prohibited
  | invoke(owner_skill_as_nested_mutating_session) ≔ prohibited
  | internal owner skill tools are read-only validation/advisory functions unless explicitly used by direct-owner pipeline
  | pre_write: target_snapshot_matches(artifact_snapshot) ∨ replan("Target changed")
  | resolved_write_scope ≔ concrete_paths(affected_artifacts)
  | approval_scope ≔ ∅ for resolved_repository_mechanical_repairs ∧ ∅ for no_semantic_change
  | semantic change ∨ undefined stakeholder meaning → stop(exact_conflict) even_if(other_phases_resolvable
  | on_failure: report(applied_actions, failed_action, remaining_actions) ∧ reverify(applied_targets)
  | owner semantic rules ≔ applied directly in this pipeline
  | requirements owner:
      preserve(designators ∧ provenance ∧ lifecycle)
      | upsert(admission ∧ result ∧ diagnostics ∧ resource_contract)
      | derive_governed_footer_from_actual_clauses
  | vocabulary owner:
      upsert(canonical_term ∧ reciprocal_related_links)
      | preserve(PascalCase canonical term ∧ lowercase public API spelling)
      | structural_audit ≠ replacement_for_vocabulary_semantics
  | architecture owner:
      add(mechanisms ∧ responsibilities ∧ resource_controls) only
      | do_not_restate_requirement_behavior
      | preserve(S5 > S4 > S3 > S2 > S1)
  | specification owner:
      add_or_repair_dedicated_active_fields_and_invariants
      | reconcile_placeholder_entities instead_of_duplicate_inventory
      | validate_with(Allium_check ∧ Allium_analyse)
  | test owner:
      derive_assertions_from_active_obligations
      | add(ordinary_assertions ∧ compile_failures ∧ runtime_no_heap_assertions)
      | synchronize(TRACE_IDs ∧ trace_snapshot)
  | implementation owner:
      fix(controlling_code) only_if(missing ∨ wrong_behavior)
      | preserve(constexpr ∧ noexcept ∧ no_alloc ∧ no_RTTI)
  | owner_semantics ≠ permission_to_rewrite_unrelated_upstream_or_downstream_artifacts

λ exact_write_scope().
  requirements: requirements/requirements-module-*.md
  | requirements_index: requirements/requirements-index.md
  | vocabulary: vocabulary.md
  | architecture: architecture.md
  | specifications: specs/**/*.allium
  | ordinary_tests: tests/cljonic-{api}-spec-tests.cpp
  | compile_fail_script: scripts/check-{api}-compile-failures.py
  | compile_fail_registration: Makefile
  | no_heap_probe: tests/no_heap/cljonic-{api}-probes.cpp
  | no_heap_registration: tests/no_heap/probes.hpp ∧ tests/no_heap/harness_main.cpp
  | implementation: src/cljonic-{api}.hpp
  | umbrella: src/cljonic-core.hpp
  | amalgamation: cljonic.hpp
  | trace_snapshot: spec-to-code-traceability/spec-to-code-obligation-ids.snapshot.txt
  | diagnostics_registry: scripts/check-free-function-diagnostics.py
  | generated_scope: concrete_build_output ∧ exact_derived_files
  | all_write_targets ≔ resolved_exact_paths_only
  | newly_discovered_target after planning → report(new_target) ∧ resolve_if_API_directly_affected
  | unrelated_target → leave_unchanged_and_report

λ fixed_point_layer(layer).
  compare(layer_upstream_contract ∧ existing_layer_artifact)
  | apply_missing_or_contradictory_resolution
  | run(cheapest_owning_check)
  | fail(check) → repair_same_layer ∧ rerun(check)
  | repeat ≤ max_layer_passes
  | pass(check) ∧ evidence_complete → emit(checkpoint) ∧ continue
  | fail(check) after_max_passes
      → search(second_falsifying_check ∧ repository_native_correction)
      → resolve_if_possible ∧ continue
      → otherwise halt(exact_failed_check ∧ exact_remaining_correction)
  | max_layer_passes ≔ 3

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
  | cross_spec_analysis for named relationships
  | obligations ≔ allium plan active_spec

λ evidence_table().
  contract ≔ final(requirements ∧ vocabulary ∧ architecture ∧ active_spec)
  | obligations ≔ normalized_Allium_plan_obligations(active_spec)
  | ∀ obligation:
      concrete_evidence(obligation) exists
        ∨ alternative_verification_reason(obligation) exists
        ∨ repair_missing_evidence(obligation)
  | ordinary_assertion_or_rejection_test
  | runtime_no_heap_probe_assertion
  | Doxygen_demonstration
  | validation_status
  | derive_rows(contract) ¬derive_from(existing_test_names)
  | cover(admitted_domains ∧ results ∧ empty_absence_default_boundaries
         ∧ safe_conversions ∧ input_preservation ∧ resource_guarantees)
  | examples ≡ representative ¬exhaustive
  | rejected_calls → compile_fail_tests ¬runnable_examples
  | no obligation remains unmapped

λ tests_and_probes().
  add_or_repair(ordinary_spec_test)
  | add_required_TRACE_IDs(each_obligation)
  | add_compile_failure_cases(wrong_arity ∧ unsupported_outer_domain
                              ∧ unsupported_inner_domain ∧ targeted_diagnostic)
  | add_diagnostic_registry_classification
  | add_or_repair_dedicated_no_heap_probe
  | register(probes.hpp ∧ harness_main.cpp)
  | direct_API_call ∧ runtime_derived_input ∧ observable_result_assertions
  | build_and_run(modular_test_target ∧ single_header_test_target)
  | run(focused_trace(active_spec ∧ relevant_test_files))
  | fail → repair(test_or_contract_mapping) ∧ rerun

λ no_heap_evidence().
  read_and_upsert(existing_family_probe or create_dedicated_probe)
  | runtime_derived_inputs where_needed
  | plain_local after volatile where needed to defeat_constant_folding
  | direct_API_call ∧ const_reference_admission ∧ meaningful_boundaries
  | final probe, harness, amalgamation → make no-heap
  | pass ≡ source_scan ∧ symbol_scan ∧ modular_execute ∧ single_header_execute
  | noexcept ∨ static_assert ∨ source_scan ≠ substitute_for_runtime_probe

λ implementation_and_example().
  add_or_repair(owning_source_header)
  | public_free_function uses(canonical_public_spelling)
  | add_or_repair(core_umbrella_include)
  | add_or_repair_curated_cheatsheet_entry
  | add_Doxygen_example(
      complete_main ∧ compile_time_assertions ∧ runtime_assertions
      ∧ representative_normal_and_boundary_cases ∧ input_preservation)
  | format(doc samples twice ∧ verify_second_pass_is_idempotent)
  | make cljonic
  | make docs-examples
  | locate(fresh_extracted_example)
  | link_with_repository_C++23_settings
  | execute_extracted_example → require_exit_zero

λ integration().
  sync(spec_obligations ∧ test_TRACE_IDs)
  | refresh_snapshot_if_needed("make traceability-spec-to-code-update-snapshot")
  | run("make traceability-spec-to-code")
  | run(relevant_compile_fail_gate)
  | run("make no-heap")
  | run("make docs-examples")
  | run("make upsert-gate-fast")
  | strict_trace_or_full_suite only if current_spec_or_implementation change invalidates exact evidence
  | never run(make_upsert_gate_strict ∨ make_git)

λ generated_outputs().
  before_generator inspect(git_status ∧ diff relevant_outputs)
  | make cljonic overwrites only(cljonic.hpp)
  | docs-examples may invoke cljonic generation
  | final_source_formatting → make cljonic
  | default defer(docs/HTML)
  | explicit_user_request_rendered_docs → make docs with existing-worktree warning
  | never clean_restore_discard_user_changes

λ validation_recovery().
  each_edit → cheapest_falsifying_check
  | changed(input) → invalidate(only_dependent_checks ∧ affected_contract_mappings)
  | passing_current_check → reuse
  | first_failure → exact_layer ∧ exact_error
  | repair_smallest_containing_layer
  | rerun_smallest_target
  | never escalate_to_full_suite_as_first_recovery
  | no_approval_pause_for_resolved_repository_mechanical_repair

λ handoff().
  complete only_if(all_active_obligations_met ∧ evidence_table_complete
                  ∧ no_heap_pass ∧ example_compile_link_run_pass
                  ∧ focused_trace_pass ∧ aggregate_gate_pass)
  | outcome ≔ {COMPLETE, COMPLETE_NO_WRITE, BLOCKED, HALTED}
  | source_scope_after ≔ source_scope_before
  | interrupted_invocation → replan_from_snapshot
  | on_failure → report(applied_actions, failed_action, remaining_actions) ∧ reverify(applied_targets)
  | stop only if(exact_contract_impossibility ∨ mutually_exclusive_approved_contract
                 ∨ undefined_stakeholder_semantics ∨ missing_authoritative_evidence)
  | report(exact_conflict ∧ resolutions_applied ∧ unresolved_authority)
  | final report:
      evidence_table
      probe_example_paths
      modular_and_single_header_results
      example_compile_link_run
      unresolved_items
      HTML_deferred
      make_git_not_performed
      commits_not_performed

λ checkpoint().
  emit(copy_pasteable, concise, fields_below)

```text
WORKFLOW=complete
API=
MODE_OR_LAYER=
LAST_COMMAND_STATUS=
COMPLETED=
MODIFIED_PATHS=
CURRENT_VALIDATIONS=
NO_HEAP_EVIDENCE=
DOXYGEN_EXAMPLE_EVIDENCE=
INVALIDATED=
OPEN_DECISIONS=
NEXT_ACTION=
```
