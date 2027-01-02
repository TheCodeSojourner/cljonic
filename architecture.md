# cljonic - System Architecture

## Current Scope

λ current_scope(x). implemented_value_domain(x) ≡ Vector ∧ MapEntry ∧ Map ∧ Set ∧ Queue ∧ String ∧ Variant ∧ Range ∧ Repeat ∧ Cycle ∧ Iterate ∧ Repeatedly ∧ TakeWhile ∧ DropWhile ∧ DropLastProducer
  ∧ direct_construction(x) ∧ member_observation(x)
  ∧ vector_factory(x) ∧ hash_map_factory(x) ∧ map_entry_factory(x) ∧ set_factory(x)
  ∧ queue_factory(x) ∧ string_factory(x) ∧ variant_factory(x)
  ∧ producer_factories(range ∧ repeat ∧ cycle ∧ iterate ∧ repeatedly ∧ take_while ∧ drop_while)(x)
  ∧ producer_materialization(into ∧ preflight(fits_into))(x)
  | collection_callable_lookup(x) → Vector ∨ Map ∨ Set ∨ String
  | module3(x) → concrete_array_backed_bounded_types(x)
    ∧ contiguous_storage_strategies(x) ∧ linear_scan_lookup(x)
    ∧ swap_and_remove_policies(x) ∧ primitive_free_functions(x)
  | cpp_interoperability(x) → require(ConstRangeTraversal(x) ∧ ReadOnlyInteropAccessor(x))
    | Queue(x) → require(LogicalTraversalOrder(x)) ∧ ¬require(ContiguousConstView(x))
  | module4_active_slice(x) → Range(x) ∧ Repeat(x) ∧ Cycle(x) ∧ Iterate(x) ∧ Repeatedly(x) ∧ into(x) ∧ fits_into(x)
  | sequence_conversion(x) → seq(x) ∈ current_collection_api(x) under REQ-SEQ-010
  | stored_collection_building_blocks(x) → govern(higher_order_algorithms(x))
  | active_higher_order_algorithms(x) ≡ map ∧ map_indexed ∧ mapv ∧ concat ∧ reduce ∧ filter ∧ filterv ∧ take ∧ drop ∧ split_at ∧ second ∧ take_while ∧ drop_while ∧ drop_last ∧ butlast ∧ nth ∧ nthnext ∧ nthrest ∧ keep ∧ keep_indexed
  | concat_producer(x) ≡ concat(source...) ∧ sequential_owned_sources(x) ∧ exact_bounded_count(x)
  | interleave_producer(x) ≡ interleave(x) ∧ round_robin(x) ∧ shortest_source_termination(x)
  | interpose_producer(x) ≡ interpose(separator, source) ∧ owning_finite_source_traversal(separator_insertion(x))
  | future_expansion(transformations_except(map ∧ map_indexed ∧ mapv ∧ concat ∧ reduce ∧ filter ∧ filterv ∧ take ∧ drop ∧ split_at ∧ second ∧ take_while ∧ drop_while ∧ drop_last ∧ butlast ∧ nth ∧ nthnext ∧ nthrest ∧ keep ∧ keep_indexed) ∨ numeric_algorithms ∨ callable_adapters ∨ set_algebra
      ∨ relational_models ∨ regexes ∨ formatting ∨ KeywordEnumNameMapping)
    → describe(approved_future_expansion) ∧ remain_inactive_until(module_propagated(x))

λ current_concept_model(x). two_level_concept_model(x) → gate(current_public_collection_surface ∧ current_public_producer_surface ∧ current_free_function_surface)
  | CollectionConcept_layer(x) → admit(ClosedNominalCollectionDomain)
  | ProducerConcept_layer(x) → admit(CljonicProducer)
  | CapabilityConcept_layer(x) → express(indexed ∨ lookup ∨ associative ∨ conjable semantic_capability)
  | model_active(x) → true_for(current_value_surface(x))

λ capability_based_source_admission(x). public_sequence_consumer(x) → admit(CljonicSource(x) ∨ named_capability_gate(x) ∨ explicit_narrower_capability_gate(x))
  | constraint(x) → ¬enumerate(producer_kind_of_v(x) ∨ nominal_producer_family_list(x) ∨ fixed_registered_kind_list(x))
  | registration(x) → new_collection_or_producer_kind(x) requires_no_unrelated_source_consumer_edit(x)
  | narrowing(x) → require(binding_semantic_distinction(x) ∧ admitted_domain(x) ∧ rationale(x) ∧ targeted_rejection_diagnostic(x))
  | nominal_kind_identity(x) → permitted_for(producer_registration ∧ genuinely_kind_specific_operation)
  | traces_to(REQ-CAP-006A ∧ REQ-DIAG-009)

λ approved_predicate_producer_scope(x). contract_approved(TakeWhile ∧ DropWhile)(x)
  | requirements_binding(REQ-FN-039 ∧ REQ-FN-040 ∧ REQ-FN-041)
  | separate_human_implementation_approval_and_verification_per_operation = satisfied
  | include_in(implemented_value_domain ∧ current_public_producer_surface)
  | ¬include_in(current_public_collection_surface) ∧ preserve(conditional_collection_element_storage)

## S5 - Identity

The embedded-first policy keeps resource bounds, deterministic outcomes, and value ownership auditable on constrained targets; weakening those guarantees would change cljonic's purpose.

λ S5_identity_intro(x). identity(x) ≡ embedded_first ∧ HeaderOnlyDistribution ∧ C++23 ∧ functional_collection_system
  | identity(x) → bounded(x) ∧ deterministic_by_default(x) ∧ semantically_clear(x)
  | preserve_identity(x) → CopyOnModifyCollection(x) ∧ SentinelBasedAccess(x) ∧ ProbeFirstAccess(x) ∧ strict_resource_determinism(x)

λ S5_identity(x). embedded_first(x) ∧ determinism_by_default(x) ∧ fixed_capacity_value_semantics(x)
  | cljonic_code(x) → ¬heap_allocation(x) ∧ ¬heap_deallocation(x) ∧ ¬throw_exceptions(x)
  | user_code(x) → assume(¬heap_allocation(x) ∧ ¬heap_deallocation(x) ∧ ¬throw_exceptions(x))
    ∧ application_obligation(x) ∧ human_governed(x) ∧ not_generally_mechanically_verifiable(x)
    ∧ ¬claim(general_compile_time_verification_of_user_code(x))
  | canonical_vocabulary_governs(x)

λ S5_failure(x). violate(NoHeapConstraint) ∨ violate(NoExceptionConstraint)
  | violate(S5_authorized_effect_policy)
  | violate(CopyOnModifyCollection)
  → not_cljonic_identity(x)

λ S5_values(x). clarity(x) ∧ predictability(x) ∧ safety(x)
  | clojure_parity_when_constraints_allow(x)

λ S5_vector_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_Vector_construction
  | mechanism(x) → preserve_type_construction_and_source_admission_boundaries)
  | traces_to(REQ-FN-029A)

λ S5_map_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_Map_construction
  | mechanism(x) → preserve_type_construction_and_source_admission_boundaries)
  | traces_to(REQ-FN-029D)

λ S5_map_entry_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_MapEntry_construction
  | mechanism(x) → preserve_type_identity_and_factory_admission_boundaries)
  | traces_to(REQ-FN-029E)

λ S5_set_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_Set_construction
  | mechanism(x) → preserve_type_construction_and_source_admission_boundaries)
  | traces_to(REQ-FN-029F)

λ S5_queue_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_Queue_construction
  | mechanism(x) → preserve_type_construction_and_source_admission_boundaries)
  | traces_to(REQ-FN-029G)

λ S5_string_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_String_construction
  | mechanism(x) → preserve_type_construction_and_source_admission_boundaries)
  | traces_to(REQ-FN-029H)

λ S5_variant_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_Variant_construction
  | mechanism(x) → preserve_closed_alternative_admission_and_variant_identity)
  | traces_to(REQ-CAP-012A)

λ S5_range_and_repeat_creation_policy(x). factory_surface(x) → coordinate_vocabulary_canonical_creation_with_existing_producer_construction
  | mechanism(x) → preserve_parameter_admission_count_normalization_and_ownership_boundaries)
  | traces_to(REQ-FN-013I ∧ REQ-FN-013B)

λ S5_change_policy(x). public_change(x) → preserve(S5_identity(x))

λ S5_authorized_effect_policy(x). public_operation(x) → require(DeterministicBehavior(x) ∧ ReferentialTransparency(x))
    unless(explicit_governing_contract_authorizes_effect(x))
  | authorized_effect(x) → limited_to(explicitly_declared_effect_scope(x))
    ∧ ¬authorize(additional_effects(x) ∨ mutation_of_input_collection_storage(x))
    ∧ (hidden_library_state(x) → forbidden_unless(explicitly_selected_ConversionDiagnosticMode_error_code(x)))
  | authorized_effect(x) → preserve(NoHeapConstraint(x) ∧ NoExceptionConstraint(x)
    ∧ SingleThreadedExecutionModel(x))
  | effect_authorization(x) → ¬imply(implemented(x) ∨ implementation_ready(x))

λ S5_resource_boundaries(x). supported_operation(x) → bounded_inspectable_resources(x)
  ∧ NoHeapConstraint(x) ∧ NoExceptionConstraint(x) ∧ NoRttiConstraint(x)
  ∧ NoHiddenGlobalInitialization(x) ∧ SingleThreadedExecutionModel(x)
  | rationale: explicit resource and runtime-service boundaries keep embedded behavior auditable

λ S5_domain_and_conversion_safety(x). value_domain(x) → explicitly_governed(x)
  | argument_conversion(x) → preserve_information_and_semantic_domain(x)
    unless(explicitly_specified_exception_with_checked_or_exact_domain_policy(x))
  | rationale: admission must not silently lose information or change an operation's meaning

λ S5_checked_arithmetic_policy(x). CheckedArithmeticOperation(x) → preserve(ArithmeticOperandDomain ∧ ArithmeticResultType ∧ mathematical_failure_semantics)
  | policy_boundary(x) → keep_checked_arithmetic_behavior_authoritative_in_requirements_and_specs)
  | responsibility(x) → implement_failures_without_silent_overflow_underflow_or_domain_crossing)
  | rationale: predictable arithmetic failures and sign semantics protect embedded determinism)
  | traces_to(REQ-NUM-015A–REQ-NUM-015L)

λ S5_value_and_failure_semantics(x). collection_update(x) → independently_valid_persistent_result(x)
  | owning_result(x) → independent_of_source_lifetime(x)
  | failure_or_incomplete_result(x) → explicit_predictable_policy(x) ∧ applicable_preflight_or_checked_outcome(x)
  | rationale: callers must be able to reason about value ownership and unsuccessful outcomes without hidden state

## S4 - Intelligence

λ S4_intelligence_intro(x). adapt(x) → profile_gated_evolution(x)
  | profile_evolution(x) → preserve(stable_public_vocabulary ∧ backward_compatible_semantic_contracts)
  | new_capability(x) → introduce_as(explicit_mode) ∧ ¬silent_behavior_drift(x)

λ S4_numeric_selection_coordination(x). NumericSelectionOperation(x) → coordinate(KeyFunction ∧ key_comparison_domain ∧ candidate_result_identity)
  | key_evaluation(x) → invoke(KeyFunction(candidate)) for_each(candidate) without_materialization
  | key_domain(x) → inherit_numeric_scalar_comparison_and_compile_time_rejection_policy(REQ-NUM-015M)
  | responsibility(x) → preserve(candidate_result_identity ∧ resource_contract) ∧ do_not_restate_requirement_selection_behavior
  | resource_contract(x) → constexpr_if_supported ∧ noexcept_if_supported ∧ nonmutating ∧ nonallocating
  | traces_to(REQ-NUM-015Y ∧ REQ-NUM-015Z)

λ S4_learning(x). detect(assumption_break) → capture_decision ∧ refine_policy
  | prefer_explicit_deprecation_windows(x)
  | stable_handle_model(x)

λ stable_handle_model(x). profile_change(x) → preserve(public_api_names)
  ∧ preserve(argument_shapes)
  ∧ preserve(result_contracts)
  | capability_variance(x) → select_by_profile_not_renaming(x)

## S3 - Control

λ S3_control_intro(x). enforce(x) → NoHeapConstraint ∧ NoExceptionConstraint ∧ deterministic_sentinel_and_overflow_behavior ∧ strict_quality_gates
  | resource_usage(x) ∧ policy_outcomes(x) → bounded ∧ auditable

λ S3_constraints(x). NoHeapConstraint(x) ∧ NoExceptionConstraint(x)
  | NoRttiConstraint(x) ∧ NoHiddenGlobalInitialization(x)
  | SingleThreadedExecutionModel(x)
  | DeterministicOverflowPolicy(x) ∧ SentinelBasedAccess(x)
  | enforce_in_all_profiles(x)
  | traces_to(S5_resource_boundaries)

λ S3_quality(x). require(quality_gates(x))
  | quality_gates(x) → enforce(S5_change_policy(x))
  | traces_to(S5_change_policy)
  | require(tests)
  | require(sanitizers_host_profiles)
  | require(clang_tidy)
  | require(clang_format)
  | require(documentation_checks)

λ quality_gates(x). tests_pass(x)
  ∧ lint_passes(x)
  ∧ docs_checks_pass(x)
  ∧ quality_gate_thresholds_met(x)
  | host_profiles(x) → sanitizers_pass(x)
  | no_heap_claim(x) → no_heap_verification_passes(x)

λ quality_gate_thresholds_met(x). host_profiles(x) → coverage_core_mvp_line_percent(x) ≡ 100
  | host_profiles(x) → asan_enabled(x) ∧ ubsan_enabled(x)
  | documentation_samples(x) → compile_and_test_pass(x)
  | docs_site(x) → doxygen_html_generated(x)

λ quality_gate_enforcement(x). any_quality_gate_fails(x) → reject_change(x)

λ S3_resource_policy(x). static_storage_only(x)
  | collection_maximum_element_count(x) ≡ CollectionMaximumElementCount
  | StaticInspectableStorage(x)
  | automatic_or_static_storage_duration(x)
  | ClosedNominalCollectionDomain(x) ∧ NominalCollectionRecognition(x)
  | CollectionKind(x) → distinguish_supported_collection_families(x)
  | SimpleAggregateBoundary(x)
  | closed_numeric_domain(x)
  | reject_out_of_policy_inputs(x)
  | traces_to(S5_resource_boundaries ∧ S5_domain_and_conversion_safety)

λ S3_collection_storage_admission(x). stored_user_defined_type(x) → require(NothrowCollectionElement(x))
  | traces_to(S5_resource_boundaries ∧ S5_domain_and_conversion_safety)
  | NothrowCollectionElement(x) → require(nothrow_default_construction(x)
    ∧ nothrow_copy_construction(x) ∧ nothrow_copy_assignment(x) ∧ nothrow_destruction(x))
  | storage_admission(x) → not_imply(StableEquality ∨ TotalOrder ∨ hashing ∨ parsing ∨ traversal)
  | collection_storage_position(x) ≡ element ∨ map_key ∨ map_value
  | String(x) → apply(non_throwing_storage_and_destruction(x))

λ S3_explicit_conversion_surface(x). governed_by(REQ-NUM-008 ∧ REQ-NUM-009 ∧ REQ-NUM-010 ∧ REQ-NUM-010A–010E ∧ REQ-NUM-012 ∧ REQ-NUM-013 ∧ REQ-NUM-017)
  | mechanism(x) → centralize(named_destination_admission, loss_policy_selection, preflight_agreement, and diagnostic_mode_configuration)
  | responsibility(x) → share(numeric_character_byte_conversion_policy_across_free_functions_and_preflights)
  | component_boundary(x) → preserve(application_selected_diagnostic_handler_boundary_and_library_managed_error_code_boundary)
  | traces_to(S5_domain_and_conversion_safety)

λ S3_conversion_admission(destination, source). governed_by(REQ-CONV-001 ∧ REQ-CONV-002 ∧ REQ-CONV-003)
  | mechanism(x) → centralize(type_admission_and_element_construction_gates_at_conversion_boundaries)
  | responsibility(x) → share_one_safe_conversion_and_checked_normalization_service_across_public_admission_paths)
  | component_boundary(x) → keep_operation_specific_failure_and_diagnostic_policy_in_requirements_and_specs)
  | traces_to(S5_domain_and_conversion_safety)

λ S3_string_character_validation_service(x). character_validity(x) → centralize(String_character_validation_for_members_and_free_function_overloads)
  | component_boundary(x) → leave(byte_domain ∧ argument_admission ∧ result_behavior ∧ diagnostics_in(REQ-COLL-013 ∧ REQ-FN-002V))
  | traces_to(REQ-COLL-013 ∧ REQ-FN-002V ∧ S5_domain_and_conversion_safety)

λ S3_cpp_interoperability(x). supported_collection(x)
  → require(ConstRangeTraversal(x) ∧ ReadOnlyInteropAccessor(x))
  | Queue(x) → require(LogicalTraversalOrder(x)) ∧ ¬require(ContiguousConstView(x))
  | traces_to(S5_resource_boundaries ∧ S5_value_and_failure_semantics)

λ S3_value_policy(x). PersistentValueSemantics(x) ∧ DeepCopyUpdate(x)
  | enforce(S5_authorized_effect_policy(x))
  | conditional_on(user_defined_types_obeying_applicable_purity_effect_and_allocation_contracts(x))
  | user_code_effects(x) → limit_enforcement_to(statically_checkable_type_and_signature_constraints(x))
    ∧ ¬claim(general_verification_of_allocation_or_exception_effects(x))
  | preserve_input_collection_values(x) ∧ return(OwningValue(x))
  | traces_to(S5_value_and_failure_semantics)

λ S3_effect_control(x). explicitly_authorized_effect(x) → enforce(declared_effect_scope(x))
  | effectful_callback_or_reference_operation(x) → require(explicit_governing_contract(x))
  | unauthorized_effect(x) → reject(x)
  | traces_to(S5_authorized_effect_policy ∧ S5_resource_boundaries)

λ S3_result_contract(x). result_contract_rules(x) → active_for(all_public_operations)
  | approved_operation(x) → comply_with(result_contract_rules(x))
  | new_operation(x) → comply_with(S3_result_contract_policy ∧ S2_result_status_model)
  | traces_to(S5_value_and_failure_semantics ∧ S5_resource_boundaries)

λ S3_result_contract_policy(x). operation_result(x) → classify_as(CompleteResult ∨ BoundedResult ∨ BoundedPrefixResult ∨ DefaultReturningResult ∨ CheckedFailureResult ∨ ProducerOnlyResult)
  | traces_to(S5_value_and_failure_semantics ∧ S5_resource_boundaries)
  | may_fail_complete_result(x) → require(PreflightPredicate ∨ CheckedFailureResult)
  | preflight_and_operation(x) → require(semantic_equivalence_on_success_and_failure_conditions)
  | semantically_infinite_producer(x) → bound_synthesis_by(CollectionMaximumElementCount)
  | oversized_finite_producer(x) → classify_as(BoundedPrefixResult) ∧ bound_synthesis_by(CollectionMaximumElementCount)
  | SourceConstruction(x) → classify_as(BoundedResult) ∧ require(owned_copy ∧ no_checked_constructor)

λ S3_presence_result_policy(x). approved_presence_operation(x) → require_mechanism(explicit_presence_result(x))
  | presence_result(x) → establish(stack_only_storage_boundary ∧ aggregate_presentation_boundary)
  | presence_result(x) → preserve(existing_resource_boundaries ∧ existing_operation_admission)
  | presence_result(x) ≠ preflight_predicate(x) ∧ presence_result(x) ≠ richer_checked_failure(x)
  | traces_to(REQ-ERR-011 ∧ REQ-FN-060)
  | SourceConstruction(x) → admit_only(external_non_cljonic_range_or_view(x)) ∧ ¬admit(CljonicCollection(x) ∨ CljonicProducer(x))
  | SameTypeArgumentIsOneElement(x) → single_argument_same_type_as_element(x) → select_pack_construction(x) ∧ ¬select(SourceConstruction(x))
  | EnclosureConstruction(x) → deduce_element_type_from_argument(x) ∧ capacity_one(x) ∧ produce_one_element(x) ∧ ¬copy(x) ∧ ¬materialize(x) ∧ mirrors(Clojure_literal_enclosure)
  | RangeViewMaterialization(x) → direct_source_construction(x) ∧ copy_prefix_to(destination_capacity(x))
  | static_extent_source_overflow(x) → reject_at_compile_time(x) ∧ diagnostic_not_result_status(x)
  | runtime_extent_source_overflow(x) → classify_as(BoundedPrefixResult) ∧ preserve(source_traversal_order)
  | complete_source_materialization(x) → require(fits_into(x) ∧ into(x))
  | fits_into((Vector ∨ Queue)(destination) ∧ finite_source) → compare(source_count ≤ remaining_destination_capacity) ∧ avoid(unsigned_addition_overflow)
  | fits_into((Set ∨ Map)(destination) ∧ finite_source) → measure(capacity_needed_by_ordered_insertion_fold) ∧ account_for(existing_and_source_duplicates ∨ matching_keys)
  | fits_into(destination ∧ unbounded_producer) → return(false)
  | finite_source(x) ∧ complete_consumption_exceeds_approved_traversal_bound(x)
    → fits_into(destination, x) = false ∧ ¬inspect(unobservable_suffix(x))
    ∧ applies_even_when(Set_duplicates ∨ Map_key_replacements avoid_capacity_growth)
  | finite_source_capacity_preflight(x) → require(complete_consumption_within_approved_traversal_bound(x))
  | compile_time_known_capacity_or_representability_failure(x) → reject_at_compile_time(x) ∧ diagnostic_not_result_status(x)
  | synthesis_cap(x) → classify_as(CollectionMaximumElementCount)
  | effective_size(x) → authoritative_for(ProducerIteration ∧ ProducerMaterialization)
  | effective_endpoint(x) → normalized_to(EffectiveBoundedPrefixBoundary)
  | producer_materialization(x) → require(ProducerMaterialization) ∧ enforce_synthesis_cap(x)

λ S3_domain_boundary(x). implemented_value_domain(x) → resolve_from(requirements_backed_public_surface)
  | domain_expansion(x) → require(explicit_approved_requirement)
  | traces_to(S5_domain_and_conversion_safety)

λ S3_vocabulary_enforcement(x). vocabulary_or_public_surface_change(x) → require(vocabulary_consistency_gate(x))
  | vocabulary_consistency_gate(x) → enforce(canonical_vocabulary_governs) ∧ traces_to(S5_identity)
  | vocabulary_consistency_gate_fails(x) → reject_change(x)

λ S3_rejection_diagnostic(x). governed_by(REQ-DIAG-001 ∧ REQ-DIAG-003 ∧ REQ-DIAG-009 ∧ REQ-DIAG-010)
  | mechanism(x) → use(concept_based_admission_overloads_and_instantiation_dependent_diagnostic_redirects)
  | responsibility(x) → keep_public_rejection_language_user_facing_and_stable_across_closed_domains)
  | component_boundary(x) → centralize(diagnostic_coverage_gate_for_free_functions_and_source_constructors)
  | traces_to(S5_domain_and_conversion_safety ∧ S5_value_and_failure_semantics)

λ S3_higher_order_function_admission(x). higher_order_function(function) → concept_gate(captured_arguments ∧ invocation_surface)
  | mechanism(function) → reuse(concept_based_admission ∧ instantiation_dependent_diagnostic_redirect ∧ no_heap_no_throw_resource_controls)
  | responsibility(function) → enforce(admission_consistency_across_public_higher_order_function_family)
  | traces_to(S3_rejection_diagnostic ∧ S5_resource_boundaries ∧ S5_authorized_effect_policy)

λ S3_diagnostic_message_label(x). targeted_compile_time_diagnostic_message(x) ∧ emitted_in(src/)
  → require(fixed_label(x))
  | fixed_label(x) ≡ "cljonic::" ∧ entity_name(x) ∧ ": " ∧ message_body(x)
  | entity_name(x) ≡ public_free_function_name(x) ∨ class_template_name(x)
  | message_body_language(x) → governed_separately_by(user_facing_diagnostic_language_decision(x)) ∧ ¬governed_by(this_rule(x))
  | applies_to(class_internal_assertions(x) ≡ capacity ∧ initializer_count ∧ constructor ∧ range_view ∧ static_extent)
  | concatenated_message_literals(x) → label_binds(first_literal(x))
  | ¬applies_to(class_template_gated_rejection_without_message(x))
  | label_convention(x) → mechanically_checkable(x) ∧ surfaced_by(diagnostic_message_label_gate(x))
  | traces_to(S3_rejection_diagnostic ∧ S5_value_and_failure_semantics)
  | violation(x) → conformance_defect(x) ∧ surface_by(diagnostic_message_label_gate(x))
  | forward_binding(x) → bind(every_future_diagnostic_message(x))

## S2 - Coordination

λ S2_coordination_intro(x). coordination(x) → driven_by(canonical_vocabulary ∧ interaction_protocols)
  | component_consistency(x) → ProbeFirstAccess(x) ∧ stable_handle_contracts(x) ∧ prefer(Clojure_semantic_consistency) when(embedded_constraints_permit(x))

λ S2_protocol(x). canonical_vocabulary_controls_interfaces(x)
  ∧ canonical_vocabulary_controls_docs(x)
  | caller_needs_to_distinguish_absence_or_invalidity_from_valid_default_value(x)
    → require(ProbeFirstAccess(x))
  | caller_accepts_documented_default_returning_access(x) → ¬require(prior_probe(x))
  | semantic_predicate_names(x) → enforce(StatePredicate ∧ VerbPredicate)
  | state_or_adjectival_predicate(x) → use(IsPredicatePrefix)
  | readable_verb_predicate(x) → retain(direct_verb_form(x))
  | established_capability_or_preflight_prefix(x)
    → retain(CanPredicatePrefix ∨ HasPredicatePrefix ∨ ValidPredicatePrefix)
  | api_surface_status(x) → enforce(LifecycleClassification)

λ S2_integral_state_predicates(x). predicate_family(x) → coordinate_shared_integral_admission_and_resource_controls
  | mechanism(x) → reuse_supported_integral_scalar_detection_across_public_predicate_headers)
  | responsibility(x) → preserve_one_diagnostic_and_constexpr_noexcept_no_alloc_no_mutation_surface)
  | traces_to(REQ-NUM-015N ∧ REQ-NUM-015O ∧ REQ-NUM-015P ∧ REQ-NUM-015Q ∧ REQ-NUM-015R)

λ S2_boolean_ordering_predicates(x). ordering_family(x) → coordinate_shared_compare_admission_and_resource_controls
  | mechanism(x) → reuse_compare_domain_conversion_and_short_circuit_evaluation_components)
  | responsibility(x) → preserve_one_boolean_result_surface_without_runtime_preflight_or_producer_materialization)
  | traces_to(REQ-NUM-015S ∧ REQ-NUM-015T ∧ REQ-NUM-015U ∧ REQ-NUM-015V)

λ S2_integral_selection_functions(x). selection_family(x) → coordinate_shared_integral_admission_and_common_type_mechanisms
  | mechanism(x) → reuse_complete_operand_list_type_selection_and_resource_controls)
  | responsibility(x) → preserve_one_constexpr_noexcept_no_alloc_no_mutation_selection_surface)
  | traces_to(REQ-NUM-015W ∧ REQ-NUM-015X)

λ S2_modular_header_taxonomy(x). collection_type_header(x) → name(cljonic-collection-<name>.hpp)
  | producer_type_header(x) → name(cljonic-producer-<name>.hpp)
  | standalone_FreeFunction_header(x) → name(cljonic-<operation>.hpp) ∧ ¬suffix(-function)
  | include_build_test_and_documentation_references(x) → follow(canonical_header_name(x))

λ S2_try_result_shared_type(x). TryResult<T> → repository_owned_presence_result_for_the_try_free_function_family
  | mechanism(x) → define_one_bounded_stack_only_aggregate_in(cljonic-try-result.hpp)
  | responsibility(x) → preserve_explicit_presence_and_no_implicit_conversion_to_T_across_try_operations
  | operation_role(x) → try_free_functions_consume_TryResult<T> ∧ must_not_redefine_or_duplicate_it
  | service_role(x) → present_and_deref_coordinate_presence_queries_and_candidate_extraction
  | traces_to(REQ-ERR-011 ∧ REQ-FN-060 ∧ REQ-FN-061)

λ S2_try_lookup_sequence_family(x). try_lookup_sequence_family(x) →
  try_get(x) ∧ try_get_in(x) ∧ try_first(x) ∧ try_last(x) ∧ try_nth(x) ∧ try_peek(x) ∧ try_ffirst(x) ∧ try_fnext(x) ∧ try_nfirst(x) ∧ try_some(x)
  | mechanism(x) → preserve_existing_operation_admission_and_derive_presence_from_authoritative_access_or_match
  | responsibility(x) → share_one_TryResult<T>_surface_without_replacing_find_get_first_last_nth_or_some
  | preflight_role(x) → contains_has_first_has_fnext_and_has_some_remain_independent_public_presence_queries
  | try_correspondence_role(x) → every_try_lookup_has(a_public_has_or_is_presence_api) ∧ existing_authoritative_preflights_remain_canonical
  | presence_api_correspondence(x) → coordinate_presence_services_without_repeating_requirements_contract_details under REQ-FN-084
  | nested_lookup_role(x) → get_in_presence_stops_at_first_missing_exact_lookup_or_invalid_index
  | traces_to(REQ-FN-061 ∧ REQ-FN-062 ∧ REQ-FN-063 ∧ REQ-FN-064 ∧ REQ-FN-065 ∧ REQ-FN-066 ∧ REQ-FN-067 ∧ REQ-FN-068 ∧ REQ-FN-082 ∧ REQ-FN-083 ∧ REQ-FN-084)

λ S2_api_lifecycle_gate(x). public_function(x) → classify_as(RequirementsBacked ∨ CandidateStatus ∨ DeferredStatus ∨ ExcludedStatus)
  | classify_as(RequirementsBacked) → requires(approved_behavioral_contracts)
  | classify_as(CandidateStatus ∨ DeferredStatus ∨ ExcludedStatus) → not_supported_behavior(x)
  | public_function(x) → classified_before(api_surface_finalization)
  | RequirementsBacked(x) → require(approved_req_mapping)
  | implemented_supported_operation(x) → require(RequirementsBacked(x) ∧ executable_test_coverage(x))
  | CandidateStatus(x) → awaiting(specification)
  | DeferredStatus(x) → awaiting(approved_design)
  | ExcludedStatus(x) → out_of_scope(x)

λ S2_relational_operations_gate(x). relational_ops(index ∨ project ∨ rename ∨ join)
  → require(RelationModel ∧ approved_behavioral_contracts) before RequirementsBacked
  | relation_model_minimum(x) → require(row_representation ∧ key_value_capabilities ∧ duplicate_row_key_semantics ∧ nested_result_representation ∧ traversal_order_semantics ∧ capacity_arithmetic ∧ complete_result_preflight ∧ bounded_failure_behavior)

λ S2_profile_coherence(x). profile_change(x) → preserve(stable_handle_model(x))
  | preserve(api_shape)
  | preserve(core_semantics)

λ S2_semantic_alignment(x). prefer(clojure_parity)
  | compatible_with(EmbeddedConstraint ∧ S5_authorized_effect_policy)

λ S2_concept_bootstrap(x). concepts_gate_free_functions(x)
  | minimal_concept_requirements(x) → only_what_current_functions_need(x)
  | future_requirements(x) → add_when_first_function_needs_them(x)
  | yagni_evolution(x) → preserve(backward_compat) ∧ prevent(feature_creep)

λ S2_higher_order_function_surface(x). public_higher_order_function(function) → coordinate_with(function_representation ∧ concept_constrained_admission)
  | EveryPred(function) → participate_in(shared_higher_order_function_surface_and_lifecycle)
  | IsEvery(function) → participate_in(shared_higher_order_function_surface_and_lifecycle)
  | Fnil(function) → participate_in(shared_higher_order_function_surface_and_lifecycle)
  | Juxt(function) → participate_in(shared_higher_order_function_surface_and_lifecycle)
  | Juxt(function) → preserve(tuple_result_position_type_and_left_to_right_invocation)
  | public_surface_change(function) → preserve(canonical_vocabulary_governs ∧ approved_requirement_authority)
  | mechanism_only(x) → architecture_coordinates(function_integration) ∧ ¬restates(operation_contract)
  | Juxt(function) → traces_to(REQ-FN-025F)

λ S2_capability_model(x). public_capability(x) → express_as(named_concept_or_equivalent_constraint)
  | capability(x) → remain_orthogonal_to(nominal_collection_identity)
  | storage_admission(x) → not_imply(StableEquality ∨ TotalOrder ∨ other_operation_capability)
  | capability_required_by(operation) → constrain_at(public_api_boundary)
  | public_concept_name(x) → identify(capability_or_constraint)
  | vague_concept_name(x) → reject(x)

λ S2_capability_participation(x). capability_matrix(x) ≡ {
  Vector: Indexed ∧ Lookup ∧ Associative ∧ Conjable,
  Map: Lookup ∧ Associative ∧ Conjable,
  Set: Lookup ∧ Conjable,
  String: Indexed ∧ Lookup ∧ Associative ∧ Conjable,
  Queue: none_of(Indexed ∧ Lookup ∧ Associative) ∧ Conjable
  }

λ S2_get_lookup_boundary(x). get_lookup_boundary(x) ≡
  admitted(x) → LookupCollection(x) ∨ IndexedCollection(x)
  ∧ result(x) → collection_lookup_result(x)
  ∧ key(x) → map_key(x) ∨ set_element(x) ∨ integer_index(x)
  ∧ producer(x) → ¬admitted(x)
  | Partition(x) → ¬admitted(get(x, index))
  | Queue(x) → ¬admitted(get(x, key))
  | Seqable(x) → closed_capability(x) for each_supported_collection(x) ∧ ¬∃ external_or_new_type_declares(Seqable(x))
    ∧ sequence_requirements_are_implementation_backed_through(seq ∧ REQ-SEQ-010) ∧ trace_to(REQ-CAP-014)
  | capability_matrix(x) → govern(public_concepts ∧ free_function_constraints ∧ documentation_names)

λ S2_hash_map_factory_contract(x). hash_map(k1, v1, ...) → construct(owning_Map_by_associating_alternating_key_value_pairs_in_order(x))
  | mechanism(x) → coordinate_type_deduction_capacity_validation_and_alternating_key_value_insertion)
  | responsibility(x) → preserve_one_factory_surface_and_copy_on_associate_result_boundary)
  | trace_to(REQ-FN-029D) ∧ realize(S5_map_creation_policy)

λ S2_variant_factory_contract(x). variant<Alternatives...>() → construct(default_Variant_with_first_alternative_active(x))
  | mechanism(x) → coordinate_explicit_alternative_deduction_with_variant_storage_admission)
  | responsibility(x) → preserve_closed_variant_type_identity_and_non_allocating_result_boundary)
  | trace_to(REQ-CAP-012A) ∧ realize(S5_variant_creation_policy)

λ S2_set_factory_contract(x). hash_set(args...) → construct(owning_Set_from_individual_arguments_in_order(x))
  | mechanism(x) → coordinate_type_deduction_capacity_bounds_and_set_deduplication)
  | responsibility(x) → preserve_one_factory_surface_and_independent_owning_result_boundary)
  | trace_to(REQ-FN-029F) ∧ realize(S5_set_creation_policy)

λ S2_queue_factory_contract(x). queue(args...) → construct(owning_Queue_from_individual_arguments_in_Fifo_order(x))
  | mechanism(x) → coordinate_type_deduction_capacity_bounds_and_FIFO_construction_order)
  | responsibility(x) → preserve_one_factory_surface_and_independent_owning_result_boundary)
  | trace_to(REQ-FN-029G) ∧ realize(S5_queue_creation_policy)

λ S2_string_factory_contract(x). string(text_source) → construct(owning_String_from_text_source(x))
  | mechanism(x) → coordinate_text_source_admission_capacity_and_bounded_string_import)
  | responsibility(x) → preserve_one_factory_surface_and_independent_owning_text_result_boundary)
  | trace_to(REQ-FN-029H) ∧ realize(S5_string_creation_policy)

λ S2_range_factory_contract(x). RangeFactory(x) → coordinate(type_deduction, constructor_defaults, and range_parameter_ownership)
  | mechanism(x) → reuse(Range_construction_rules_and_observation_cap_across_typed_untyped_factories)
  | responsibility(x) → target(one_compile_time_diagnostic_surface_and_one_public_factory_surface)
  | traces_to(REQ-FN-013I ∧ REQ-FN-012 ∧ REQ-FN-013 ∧ REQ-DIAG-009)

λ S2_repeat_factory_contract(x). repeat(value) → construct(unbounded_Repeat_owning_value_copy(x))
  | repeat(count, value) → construct(finite_Repeat_owning_value_copy_with_normalized_count(x))
  | preserve(existing_factory_domain ∧ count_first_ordering ∧ nonpositive_count_normalization)
  | equivalent_Repeat_constructor(x) → same_result_type_and_behavior(x)
  | trace_to(REQ-FN-013B ∧ REQ-CONV-002E) ∧ realize(S5_range_and_repeat_creation_policy)

λ S2_associative_contract(x). Associative(collection) → coordinate_assoc_and_can_assoc_service_surfaces
  | mechanism(x) → reuse_collection_admission_capacity_validation_and_copy_on_modify_services)
  | responsibility(x) → preserve_one_association_and_preflight_integration_boundary)
  | traces_to(requirements/requirements-module-2.md ∧ requirements/requirements-module-3.md)

λ S2_assoc_in_contract(x). assoc_in(root, path, value) ∧ can_assoc_in(root, path, value)
  → coordinate_nested_association_and_preflight_composition
  | mechanism(x) → reuse_root_shape_path_navigation_assoc_and_can_assoc_services)
  | responsibility(x) → preserve_copy_on_modify_nested_result_and_diagnostic_boundaries)

λ S2_dissoc_contract(x). dissoc(map, keys...) → coordinate_map_removal_and_fold_services
  | mechanism(x) → reuse_map_key_conversion_swap_remove_and_left_to_right_fold_components)
  | responsibility(x) → preserve_copy_on_modify_result_and_targeted_boundary_diagnostic)
  | traces_to(requirements/requirements-module-3.md)

λ S2_conj_contract(x). conj(collection, value) → coordinate_collection_extension_and_preflight_services
  | mechanism(x) → reuse_nominal_collection_admission_capacity_validation_and_copy_on_modify_components)
  | responsibility(x) → preserve_one_conj_can_conj_surface_and_left_to_right_fold_integration)
  | traces_to(requirements/requirements-module-3.md)

λ S2_variant_value(x). cljonic::Variant<Alternatives...> → component_of(CompositeValueDomain)
  | mechanism(x) → enforce(nominal_alternative_admission, capability_gated_equality_and_ordering, and closed_component_recognition)
  | responsibility(x) → coordinate_variant_storage_with_collection_storage_and_composite_equality_policy)
  | component_boundary(x) → preserve_no_valueless_no_exception_variant_access_boundary)
  | free_function_api(x) → expose(index ∧ holds(type_or_compile_time_index_or_runtime_index) ∧ get(type_or_compile_time_index_or_default_or_fallback) ∧ can_get(type_or_compile_time_index) ∧ count(type) ∧ alternative(index_and_type))(x)
  | closed_surface(x) → ¬expose(std_variant_visit ∧ exception_based_get ∧ valueless_state)(x)
  | variant_value(x) → trace_to(REQ-CAP-011 ∧ REQ-CAP-012)

λ S2_collection_equality(x). bounded_collection(x) ∧ stable_equality_components(x)
  | mechanism(x) → centralize_capability_gated_collection_equality_across_bounded_collection_kinds)
  | responsibility(x) → preserve_order_sensitive_and_semantically_unordered_comparison_boundaries)
    ∧ trace_to(REQ-COLL-021)

λ S2_result_status_model(x). public_operation(x) → declare(CompleteResult ∨ BoundedResult ∨ BoundedPrefixResult
  ∨ DefaultReturningResult ∨ CheckedFailureResult ∨ ProducerOnlyResult)
  | operation(x) → document(status ∧ preflight ∧ failure_or_default_semantics)
  | complete_result_may_fail_to_fit(x) → require(PreflightPredicate(x))
  | preflight(x) → non_throwing(x) ∧ non_allocating(x)
  | preflight(x) → measure_same_domain_and_failure_conditions_as(corresponding_operation)
  | DefaultReturningResult(x) ≠ CheckedFailureResult(x)

λ S2_presence_result_model(x). presence_operation(x) → coordinate(candidate_storage ∧ presence_state ∧ extraction_boundary)
  | presence_candidate(T) → share(operation_ownership_boundary ∧ operation_storage_constraints)
  | presence_preflight(operation) → share_authoritative_result_or_helper when(exact_preflight_exists)
  | presence_composition(operation) → require(explicit_presence_handling ∧ no_generic_implicit_unwrapping)
  | TryFind(x) → coordinate(existing_find_access ∧ contains_preflight ∧ try_find_presence_surface)
  | TryFind(x) → traces_to(REQ-FN-051 ∧ REQ-FN-061)

λ S2_preflight_model(x). default_returning_access(x) → require(pre_access_predicate(x))
  | pre_access_predicate(x) → not(inspect_accessed_value(x))
  | pre_access_predicate(x) → distinguish(empty ∨ index_out_of_range ∨ missing_key ∨ full_state)
  | predicate_true(x) ↔ corresponding_operation_can_produce_valid_or_complete_result(x)
  | predicate_false(x) → follow(documented_default_bounded_or_failure_policy(x))
  | complete_materialization_into(destination, producer) → use(fits_into)
  | fits_into(destination, source) → require((CljonicVector ∨ CljonicSet ∨ CljonicMap ∨ CljonicQueue ∨ CljonicString)(destination) ∧ CljonicSource(source))
    ∧ require(same_compatibility_domain_as(into)) ∧ measure(complete_result_cardinality_and_insertion_semantics)
  | finite_source ∧ (Set ∨ Map)(destination) → allow(value_sensitive_source_traversal ∧ producer_callback_evaluation)
    ∧ account_for(existing_destination_and_prior_source_values_or_keys) ∧ reject_at(first_capacity_failure)
  | finite_source ∧ String(destination) → compare(source_count ≤ remaining_character_capacity) ∧ ¬evaluate(character_validity)
  | fits_into(destination, finite_source) ∧ (Set ∨ Map)(destination) → preserve(input_values) ∧ ¬share(realization_cache_with(into))
    ∧ allow(callback_effects_through_external_state) ∧ completeness_prediction_requires(same_values_on_subsequent_traversal)
  | fits_into(destination, unbounded_source) → return(false)
  | fits_into(destination, finite_source) → require(complete_consumption_within_approved_traversal_bound(source))
    ∧ otherwise_return(false) ∧ ¬inspect(unobservable_suffix(source))
    ∧ applies_even_when(duplicates_or_replacements_consume_no_capacity)

λ S2_into_function_contract(x). into(destination, source) → coordinate_complete_or_bounded_source_materialization
  | mechanism(x) → reuse_destination_admission_source_admission_fold_and_fits_into_services)
  | responsibility(x) → preserve_owning_result_selection_and_copy_on_modify_source_isolation)
  | resource_boundary(x) → integrate_capacity_storage_evaluation_and_bounded_traversal_controls)

λ S2_peek_function_contract(x). peek(collection) → coordinate_non_mutating_front_or_last_observation
  | mechanism(x) → dispatch_by_collection_specific_logical_access_rule)
  | responsibility(x) → preserve_source_value_no_heap_no_exception_observation_boundary)
  | traces_to(REQ-COLL-020Z ∧ REQ-DIAG-009)

λ S2_pop_function_contract(x). pop(collection) → coordinate_copy_on_remove_across_supported_stack_sources
  | mechanism(x) → dispatch_by_Vector_last_or_Queue_front_logical_policy)
  | responsibility(x) → preserve_source_capacity_type_order_and_independent_result_boundary)
  | traces_to(REQ-COLL-020AA ∧ REQ-COLL-022 ∧ REQ-DIAG-009)

λ S2_get_in_function_contract(x). get_in(root, path, not_found...)
  | mechanism(x) → dispatch_by_exact_root_and_intermediate_collection_shape(Map ∨ Vector ∨ Set ∨ String)
  | responsibility(x) → preserve_all_inputs ∧ return_statically_known_nested_lookup_result
  | mechanism(x) → Map_key_lookup ∨ Set_element_lookup ∨ Vector_or_String_integer_index_lookup
  | responsibility(x) → missing_or_invalid_lookup_returns_supplied_or_default_not_found_value
  | mechanism(x) → reject_unsupported_root_inner_shape_path_or_fallback_at_public_boundary
  | responsibility(x) → constexpr ∧ noexcept ∧ non_allocating ∧ no_RTTI ∧ no_mutation
  | traces_to(REQ-FN-029I ∧ REQ-CONV-001 ∧ REQ-COLL-002A ∧ REQ-COLL-004B ∧ REQ-DIAG-009)

λ S2_operation_vocabulary(x). canonical_collection_operations(x) ∧ requirements_backed_operations(x)
  | mechanism(x) → centralize_operation_naming_admission_and_header_taxonomy)
  | responsibility(x) → preserve_canonical_vocabulary_and_requirements_backed_lifecycle_boundaries)
  | deferred_collection_shaping_traversal_family(x) ≡ rseq ∧ remaining_deferred_operations
  | nth_contract(x) → binding_positional_lookup under REQ-FN-081A ∧ REQ-FN-081B ∧ REQ-FN-081C ∧ REQ-FN-081D
  | try_nth_contract(x) → preserve_authoritative_nth_admission_and_trace_presence_result under REQ-FN-081E ∧ REQ-FN-081F ∧ REQ-FN-082
  | nthnext_and_nthrest_contract(x) → active_lazy_drop_aliases under REQ-FN-071 ∧ REQ-FN-038
  | deferred_collection_shaping_traversal_family(x) → remain_outside(current_collection_api(x))
  | traces_to(REQ-FN-081A ∧ REQ-FN-081B ∧ REQ-FN-081C ∧ REQ-FN-081D ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_count_function_contract(x). count(value) → coordinate_exact_observation_count_across_admitted_source_kinds
  | mechanism(x) → reuse_sequenceability_capabilities_and_source_specific_fresh_traversal_services)
  | responsibility(x) → preserve_bounded_collection_and_producer_counting_integration)

λ S2_is_empty_function_contract(x). is_empty(value) → coordinate_presence_observation_with_counting_services
  | mechanism(x) → reuse_sequenceability_source_traversal_and_empty_state_capabilities)
  | responsibility(x) → preserve_single_public_empty_test_without_source_mutation)

λ S2_empty_function_contract(x). empty(collection) → coordinate_independent_empty_value_construction
  | mechanism(x) → reuse_nominal_collection_type_preservation_and_capacity_services)
  | responsibility(x) → preserve_copy_on_modify_empty_result_integration)

λ S2_first_function_contract(x). first(value) → coordinate_one_needed_first_access_across_collections_producers_and_MapEntry
  | mechanism(x) → use_one_pass_source_window_and_first_element_presence_preflight_internals)
  | responsibility(x) → preserve_producer_state_copy_rules_and_collection_specific_projection_boundary)
  | pair_tuple_projection(x) → project_pair_first_or_tuple_index_zero_with_compile_time_arity_and_member_admission)
  | pair_tuple_result(x) → return_exact_unqualified_member_type_by_value_without_heap_adaptation)
  | traces_to(REQ-FN-074 ∧ REQ-FN-002A1 ∧ REQ-DIAG-009)

λ S2_has_first_has_second_presence_contract(x). pair_tuple_presence(argument) → report_fixed_arity_or_sequence_presence
  | pair_tuple_shape(x) → has_first_accepts_pairs_and_tuples_with_at_least_one_admitted_member ∧ has_second_accepts_pairs_and_tuples_with_at_least_two_admitted_members)
  | member_admission(x) → require_NothrowProjectionMember_for_every_relevant_pair_or_tuple_member)
  | result_boundary(x) → return_compile_time_boolean_without_traversal_materialization_or_heap_adaptation)
  | existing_domains(x) → preserve_HasFirst_collections_producers_and_MapEntry ∧ HasSecond_reuses_collection_count_next_tail_and_MapEntry_value_presence)
  | operation_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → emit_targeted_RejectionDiagnostic_naming_has_first_or_has_second_and_supported_presence_domains)
  | traces_to(REQ-FN-074 ∧ REQ-FN-075 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_ffirst_function_contract(x). ffirst(argument) → coordinate_two_admitted_first_operations
  | mechanism(x) → compose_one_fresh_outer_first_observation_with_one_inner_first_observation_of_the_outer_result)
  | outer_admission(x) → reuse_the_complete_first_API_admission_including_MapEntry)
  | intermediate_admission(x) → derive_the_value_type_from_outer_first_and_require_it_to_be_admitted_by_first)
  | traversal(x) → preserve_each_first_call_observation_policy_without_exact_count_prepass_or_cross_call_cache)
  | absence(x) → preserve_the_typed_DefaultElement_behavior_of_each_nested_first_call_without_materialized_result_or_wrapper)
  | unordered_traversal(x) → retain_Map_and_Set_LogicalTraversalOrder_semantics_at_either_first_call)
  | operation_boundary(x) → constexpr_when_nested_first_supports_constant_evaluation ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → emit_one_targeted_RejectionDiagnostic_naming_ffirst_and_the_unsupported_nested_first_admission)
  | traces_to(REQ-FN-049 ∧ REQ-FN-002A1 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_fnext_function_contract(x). fnext(argument) → coordinate_one_next_tail_with_one_first_observation
  | mechanism(x) → reuse_the_existing_next_and_first_admission_services_and_return_first(next(argument)))
  | collection_tail(x) → preserve_the_existing_collection_kind_logical_tail_order_and_capacity_reduction)
  | producer_tail(x) → reuse_the_existing_capability_admitted_next_producer_tail_and_first_observation_policy)
  | absence(x) → return_the_tail_element_type_DefaultElement_with_no_result_wrapper)
  | unordered_traversal(x) → retain_Map_and_Set_LogicalTraversalOrder_semantics)
  | operation_boundary(x) → constexpr_when_next_and_first_support_constant_evaluation ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → emit_one_targeted_RejectionDiagnostic_naming_fnext_and_supported_next_first_domains)
  | traces_to(REQ-FN-053 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_nfirst_function_contract(x). nfirst(argument) → coordinate_one_first_result_with_one_next_tail
  | mechanism(x) → reuse_the_complete_first_admission_for_the_outer_argument_and_require_next_admission_for_first(argument))
  | outer_admission(x) → include_every_CljonicSource_and_fixed_arity_member_domain_admitted_by_first)
  | inner_admission(x) → require_the_outer_first_result_to_be_a_NextSequenceableCollection_or_NextSequenceableProducer)
  | result(x) → return_next(first(argument))_without_result_wrapper_or_nested_materialization)
  | collection_tail(x) → preserve_the_nested_collection_kind_and_existing_logical_tail_order)
  | producer_tail(x) → reuse_the_existing_capability_admitted_next_producer_tail_ownership_and_traversal_policy)
  | unordered_traversal(x) → retain_Map_and_Set_LogicalTraversalOrder_semantics)
  | operation_boundary(x) → constexpr_when_first_and_next_support_constant_evaluation ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → emit_one_targeted_RejectionDiagnostic_naming_nfirst_and_supported_nested_domains)
  | traces_to(REQ-FN-091 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_has_nfirst_function_contract(x). has_nfirst(argument) → report_observable_result_of_nfirst(argument)
  | mechanism(x) → derive_presence_from_first(argument)_and_has_next(first(argument))
  | collection_presence(x) → reject_empty_outer_values_and_inner_tails_without_a_nested_tail_element)
  | producer_presence(x) → derive_presence_from_one_observed_outer_first_value_and_existing_next_tail_presence)
  | MapEntry_presence(x) → derive_presence_from_the_key_as_the_inner_first_value)
  | fixed_arity_presence(x) → support_admitted_pair_and_tuple_domains)
  | state_boundary(x) → preserve_source_and_callback_state ∧ no_exact_count_pass ∧ no_complete_materialization)
  | operation_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → reject_wrong_arity_and_unsupported_outer_or_inner_collection_producer_MapEntry_pair_tuple_domains_with_one_targeted_RejectionDiagnostic_naming_has_nfirst)
  | traces_to(REQ-FN-092 ∧ REQ-FN-091 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_try_nfirst_function_contract(x). try_nfirst(argument) → carry_nfirst_result_with_explicit_presence
  | mechanism(x) → use_nfirst(argument)_for_the_present_candidate_and_has_nfirst(argument)_for_presence)
  | absent_result(x) → return_TryResult<T>{T{}, false}_without_implicit_unwrapping)
  | present_result(x) → return_the_exact_nested_tail_value_with_presence_true)
  | fixed_arity_admission(x) → support_admitted_collection_producer_MapEntry_pair_and_tuple_domains)
  | state_boundary(x) → preserve_source_and_callback_state ∧ no_materialized_nested_result_cache)
  | operation_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → reject_wrong_arity_and_unsupported_outer_or_inner_collection_producer_MapEntry_pair_tuple_domains_with_one_targeted_RejectionDiagnostic_naming_try_nfirst)
  | traces_to(REQ-FN-093 ∧ REQ-FN-092 ∧ REQ-FN-091 ∧ REQ-ERR-011 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_second_function_contract(x). second(argument) → coordinate_MapEntry_value_projection_or_one_next_tail_with_one_first_observation
  | source_admission(x) → admit_every_capability_compatible_CljonicSource ∧ no_producer_registration_edit)
  | mechanism(x) → for_non_MapEntry_inputs_reuse_the_existing_next_and_first_admission_services_and_return_first(next(argument)))
  | operation_boundary(x) → constexpr_when_MapEntry_value_access_or_next_and_first_support_constant_evaluation ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | traces_to(REQ-FN-073 ∧ REQ-FN-074 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_has_fnext_function_contract(x). has_fnext(argument) → report_observable_result_of_fnext(argument)
  | mechanism(x) → dispatch_through_existing_Next_admission_and_has_next_tail_presence_services)
  | collection_presence(x) → count_existing_logical_elements_and_exclude_empty_and_singleton_tails)
  | producer_presence(x) → derive_the_existing_next_tail_and_observe_only_tail_presence)
  | state_boundary(x) → preserve_source_and_callback_state ∧ no_exact_count_pass ∧ no_complete_materialization)
  | unordered_traversal(x) → retain_Map_and_Set_LogicalTraversalOrder_semantics)
  | operation_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | rejected_domain(x) → emit_one_targeted_RejectionDiagnostic_naming_has_fnext_and_supported_Next_domains)
  | traces_to(REQ-FN-054 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_frequencies_source_admission(x). frequencies_source_admission → coordinate_source_traversal_key_equality_and_bounded_Map_mechanisms
  | mechanism(x) → admit_source_through(CljonicSource ∧ operation_specific_key_capability)
  | mechanism(x) → reuse_shared_source_traversal_stable_key_equality_and_bounded_Map_services)
  | mechanism(x) → ¬use(producer_kind_whitelist) ∧ ¬require_consumer_edit_when_nominal_producer_kind_is_registered)
  | responsibility(x) → keep_source_admission_and_Map_construction_boundaries_independent_without_hidden_result_state)
  | traces_to(REQ-FN-055 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_group_by_function_contract(x). group_by(callback, source) → coordinate_callback_keyed_bounded_group_construction
  | source_admission(x) → admit_every_capability_compatible_CljonicSource ∧ ¬use(producer_kind_whitelist))
  | mechanism(x) → reuse_source_traversal_callback_admission_stable_key_equality_Map_and_Vector_services)
  | responsibility(x) → preserve_observation_order_grouping_and_no_hidden_result_state)
  | traces_to(REQ-FN-056 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_has_ffirst_function_contract(x). has_ffirst(argument) → coordinate_one_outer_presence_and_value_observation_with_one_inner_presence_observation
  | mechanism(x) → use_existing_first_and_has_first_services_without_independently_reobserving_a_producer_argument)
  | outer_observation(x) → determine_presence_and_retain_the_first_value_within_the_same_observation)
  | intermediate_admission(x) → derive_the_outer_result_type_and_require_first_admission_at_compile_time)
  | inner_presence(x) → distinguish_an_observed_first_value_from_First_DefaultElement_absence)
  | producer_effects(x) → preserve_existing_first_and_has_first_callback_and_zero_limit_rules_without_count_prepass)
  | MapEntry(x) → treat_key_as_the_outer_first_result_and_check_its_presence_when_admitted)
  | resource_boundary(x) → constexpr_when_underlying_observations_support_it ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | traces_to(REQ-FN-050 ∧ REQ-FN-002A1 ∧ REQ-FN-002A8 ∧ REQ-FN-049 ∧ REQ-DIAG-009)

λ S2_map_function_contract(x). map(transform, sources...) → coordinate_multi_source_transform_traversal_in_an_owning_producer
  | mechanism(x) → share(source_admission_callback_storage_and_iterator_services)
  | responsibility(x) → own_callback_and_sources_terminate_at_shortest_source_and_preserve_source_values)
  | traces_to(REQ-FN-032 ∧ REQ-DIAG-009)

λ S2_filter_function_contract(x). filter(predicate, source) → coordinate_predicate_admission_and_lazy_filtered_producer
  | mechanism(x) → share(predicate_inspection_source_bound_and_owning_producer_services)
  | responsibility(x) → own_predicate_and_source_and_evaluate_matches_during_observation)
  | traces_to(REQ-FN-035 ∧ REQ-DIAG-009)

λ S2_filterv_eager_vector_contract(x). filterv(predicate, source) → eager_owning_Vector_boundary
  | mechanism(x) → share_predicate_source_admission_and_traversal_with_filter
  | responsibility(x) → eagerly_append_matching_elements_to_a_source_bounded_Vector)
  | traces_to(REQ-FN-036 ∧ REQ-FN-035 ∧ REQ-DIAG-009)

λ S2_take_function_contract(x). take(count, source) → coordinate_bounded_prefix_production
  | mechanism(x) → compose(normalized_count_admission ∧ source_copy ∧ TakeProducer_traversal_services)
  | responsibility(x) → integrate_lazy_prefix_production_with_existing_observation_window_services)
  | traces_to(REQ-FN-037 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_drop_function_contract(x). drop(count, source) → coordinate_original_window_skip_and_suffix_production
  | mechanism(x) → compose(normalized_count_admission ∧ source_copy ∧ DropProducer_traversal_services)
  | responsibility(x) → integrate_lazy_suffix_production_with_existing_original_window_services)
  | traces_to(REQ-FN-038 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_split_at_function_contract(x). split_at(count, source) → coordinate_pair_of_independent_take_and_drop_views
  | mechanism(x) → compose(two_independent_source_copies ∧ TakeProducer_prefix_view ∧ DropProducer_suffix_view)
  | responsibility(x) → preserve_the_shared_original_window_without_cross_view_cache_or_result_materialization)
  | traces_to(REQ-FN-072 ∧ REQ-FN-037 ∧ REQ-FN-038 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_nth_tail_contract(x). nthnext(source, n) → return(drop(n, source))
  | mechanism(x) → coordinate(nthnext_forwarding ∧ nthrest_alias_forwarding)
  | responsibility(x) → preserve(requirements_owned_tail_contract ∧ implementation_forwards_to_drop)
  | boundary(x) → keep(result_contract ∧ argument_contract ∧ count_policy ∧ traversal_policy_authoritative_in(requirements))
  | traces_to(REQ-FN-071 ∧ REQ-FN-038 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_take_last_function_contract(x). take_last(count, source) → coordinate_bounded_suffix_selection
  | mechanism(x) → reuse_one_window_traversal_and_bounded_Vector_capacity_services)
  | responsibility(x) → retain_only_the_original_window_trailing_selection)
  | traces_to(REQ-FN-042 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_take_nth_function_contract(x). take_nth(stride, source) → coordinate_stride_selection_across_one_source_window
  | mechanism(x) → construct_a_finite_owning_TakeNthProducer_with_lazy_offset_iteration)
  | responsibility(x) → preserve_original_window_endpoint_callback_source_state_and_nested_producer_rules)
  | traces_to(REQ-FN-045 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_partition_function_contract(x). partition(n, source) ∨ partition(n, step, source) ∨ partition(n, step, pad, source)
  → coordinate_lazy_bounded_chunk_production_from_one_source_window
  | mechanism(x) → compose(normalized_count_admission ∧ positive_step_admission ∧ optional_owned_pad_copy ∧ source_copy
    ∧ PartitionProducer_chunk_services)
  | responsibility(x) → materialize_each_observed_partition_element_as_one_independent_bounded_owning_Vector
    with_capacity(normalized_n_saturated_at(CollectionMaximumElementCount))
  | chunk_boundary(x) → use(no_pad_short_chunk omission ∧ padded_final_chunk_fill ∧ repeating_pad_observation
    ∧ source_offset_step_not_source_chunk_step)
  | traversal_boundary(x) → no_construction_traversal ∧ no_complete_partition_matrix ∧ no_result_cache ∧ no_ring_buffer
    ∧ independent_fresh_source_and_pad_observations_for_chunk_and_count_observation)
  | callback_boundary(x) → preserve_supported_source_callback_timing_and_callback_state_rules_assuming_pure_callback_replay)
  | domain_boundary(x) → admit_only(cljonic_collections_and_supported_cljonic_producers)
    ∧ reject(external_ranges ∧ containers ∧ MapEntry ∧ arrays ∧ scalars ∧ unsafe_pad_conversion)
  | lifecycle_boundary(x) → binding_requirement_only_until_separate_architecture_propagation_specification_test_and_implementation_approvals
  | traces_to(REQ-FN-076 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_partition_all_function_contract(x). partition_all(n, source) ∨ partition_all(n, step, source)
  → coordinate_lazy_bounded_chunk_production_with_final_short_chunk
  | mechanism(x) → compose(normalized_count_admission ∧ positive_step_admission ∧ source_copy
    ∧ PartitionAllProducer_chunk_services)
  | responsibility(x) → materialize_each_observed_partition_all_element_as_one_independent_bounded_owning_Vector
    with_capacity(normalized_n_saturated_at(CollectionMaximumElementCount))
  | chunk_boundary(x) → include_every_nonempty_final_short_chunk ∧ step_offsets_are_logical_source_positions)
  | traversal_boundary(x) → no_construction_traversal ∧ no_complete_partition_matrix ∧ no_result_cache ∧ no_ring_buffer
    ∧ independent_fresh_source_observations_for_chunk_and_count_observation)
  | callback_boundary(x) → preserve_supported_source_callback_timing_and_callback_state_rules_assuming_pure_callback_replay)
  | domain_boundary(x) → admit_only(cljonic_collections_and_supported_cljonic_producers)
    ∧ reject(external_ranges ∧ containers ∧ MapEntry ∧ arrays ∧ scalars)
  | lifecycle_boundary(x) → binding_contract_specification_tests_implementation_and_generated_header_convergence_complete
  | traces_to(REQ-FN-077 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_partition_by_function_contract(x). partition_by(callback, source)
  → coordinate_lazy_consecutive_callback_key_partition_production
  | mechanism(x) → compose(callback_copy ∧ source_copy ∧ stable_callback_key_equality
    ∧ PartitionByProducer_chunk_services)
  | responsibility(x) → materialize_each_observed_consecutive_key_run_as_one_independent_bounded_owning_Vector
    with_capacity(SourceObservationCapacity_saturated_at(CollectionMaximumElementCount))
  | key_boundary(x) → invoke(callback, source_element) once_per_logical_element_per_traversal
    ∧ start_new_chunk_when(stable_key_equality(previous_key, current_key) == false))
  | traversal_boundary(x) → no_construction_traversal ∧ no_complete_partition_matrix ∧ no_key_table
    ∧ no_result_cache ∧ no_source_window_cache ∧ no_ring_buffer
    ∧ independent_fresh_source_observations_for_chunk_and_count)
  | callback_boundary(x) → callback_and_source_are_owned_copies ∧ pure_callback_replay_is_permitted
    ∧ independent_chunk_and_count_traversals_may_repeat_callback_work)
  | domain_boundary(x) → admit_only(capability_compatible_cljonic_sources_and_stable_nothrow_callback_keys)
    ∧ reject(external_ranges ∧ containers ∧ MapEntry ∧ arrays ∧ scalars ∧ floating_callable_or_opaque_keys)
  | result_status(x) → finite_owning_lazy_producer ∧ exact_count_uses_fresh_bounded_traversal)
  | lifecycle_boundary(x) → binding_contract_only_until_separate_specification_test_and_implementation_approvals
  | traces_to(REQ-FN-078 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_drop_last_function_contract(x). drop_last(count, source) → coordinate_original_window_prefix_retention
  | mechanism(x) → construct_a_finite_owning_DropLastProducer_with_independent_original_window_views)
  | responsibility(x) → preserve_source_count_callback_state_without_materialized_suffix_cache_or_ring_buffer)
  | traces_to(REQ-FN-043 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_butlast_function_contract(x). butlast(source) → coordinate_original_window_prefix_retention_with_single_element_suffix_removal
  | mechanism(x) → return_a_finite_owning_DropLastProducer_configured_for_one_removed_element
  | responsibility(x) → preserve_the_lazy_producer_boundary_and_defer_behavioral_details_to_REQ_FN_044
  | traces_to(REQ-FN-044 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_last_function_contract(x). last(source) → coordinate_one_result_last_access_across_collections_MapEntry_and_producers
  | mechanism(x) → use_one_window_final_tracking_and_source_specific_projection_services)
  | responsibility(x) → preserve_no_prepass_no_cache_and_no_input_mutation_boundaries)
  | traces_to(REQ-FN-046 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_find_function_contract(x). find(map, key) → coordinate(Map_key_access ∧ MapEntry_result_construction)
  | mechanism(x) → reuse(Map_key_admission_and_stable_equality ∧ NothrowElementConstruction)
  | responsibility(x) → integrate(direct_free_function_surface ∧ targeted_public_boundary_diagnostic)
  | resource_boundary(x) → preserve(fixed_capacity_value_semantics ∧ no_heap ∧ no_throw ∧ no_RTTI)
  | traces_to(REQ-FN-051 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S2_predicate_producer_contract(x). TakeWhile(x) ∨ DropWhile(x)
  | mechanism(x) → coordinate_owned_source_and_predicate_admission_with_fresh_bounded_traversal)
  | responsibility(x) → preserve_adapter_state_copy_effect_scope_and_consumer_integration_boundary)
  | component_boundary(x) → keep_take_while_and_drop_while_boundary_rules_in_requirements_and_specs)
  | classify_as(RequirementsBacked) ∧ trace_to(REQ-FN-041)

λ S2_take_while_producer_contract(x). take_while(predicate, source) → S2_predicate_producer_contract(TakeWhile)(x)
  | examine(each_source_value_once) ∧ yield(initial_consecutive_true_prefix)
  | first_predicate_failure → examine_but_exclude(failing_value) ∧ stop_without_further_source_advance
  | all_true_window → yield(entire_window) ∧ stop_at(window_endpoint)
  | count(x) → count(yielded_prefix_by_fresh_traversal_including_first_false_boundary_probe)
  | require(separate_take_while_implementation_approval_and_verification)
  | trace_to(REQ-FN-039 ∧ REQ-FN-041 ∧ REQ-SEQ-022)

λ S2_drop_while_producer_contract(x). drop_while(predicate, source) → S2_predicate_producer_contract(DropWhile)(x)
  | examine(initial_prefix_until_first_false) ∧ skip(initial_consecutive_true_prefix)
  | first_predicate_failure → retain(failing_value) ∧ yield(remaining_original_window)
    ∧ ¬invoke(predicate_after_first_failure)
  | all_true_window → yield(empty_traversal)
  | first_result_access → permit(scanning_entire_matching_prefix)
  | count(x) → count(yielded_suffix_by_fresh_traversal_without_retesting_suffix_values)
  | require(separate_drop_while_implementation_approval_and_verification)
  | trace_to(REQ-FN-040 ∧ REQ-FN-041 ∧ REQ-SEQ-022)

λ S2_keep_producer_contract(x). keep(transformer, source) → owning_lazy(KeepProducer)
  | mechanism(x) → coordinate(TryResult_presence ∧ bounded_source_traversal ∧ output_type_storage)
  | responsibility(x) → own(transformer_copy ∧ source_copy) ∧ emit_only_explicit_present_outputs
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_cache ∧ bounded_window ∧ independent_traversal)
  | output_type(x) → derive(T) from(TryResult<T>) ∧ permit(T != source_element_type)
  | traces_to(REQ-FN-085 ∧ REQ-SEQ-022)

λ S2_keep_indexed_producer_contract(x). keep_indexed(transformer, source) → owning_lazy(KeepIndexedProducer)
  | mechanism(x) → coordinate(zero_based_index ∧ TryResult_presence ∧ bounded_source_traversal ∧ output_type_storage)
  | responsibility(x) → own(transformer_copy ∧ source_copy) ∧ restart(index) at each independent_traversal ∧ emit_only_explicit_present_outputs
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_cache ∧ bounded_window ∧ independent_traversal)
  | callback_boundary(x) → pass(std::size_t_index ∧ const_source_element) ∧ follow_KeepFunction_source_admission
  | traces_to(REQ-FN-086 ∧ REQ-SEQ-022)

λ S2_map_indexed_producer_contract(x). map_indexed(callback, source) → owning_lazy(MapIndexedProducer)
  | mechanism(x) → coordinate(zero_based_index ∧ callback_result_storage ∧ bounded_source_traversal)
  | responsibility(x) → own(callback_copy ∧ source_copy) ∧ restart(index) at each_independent_traversal
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_cache ∧ bounded_window ∧ independent_traversal)
  | callback_boundary(x) → pass(std::size_t_index ∧ const_source_element) ∧ follow_MapFunction_source_admission
  | traces_to(REQ-FN-087 ∧ REQ-SEQ-022)

λ S2_concat_producer_contract(x). concat(source...) → owning_lazy(ConcatProducer)
  | mechanism(x) → coordinate(source_copies ∧ sequential_source_traversal ∧ common_element_storage ∧ bounded_count)
  | responsibility(x) → own(all_source_copies) ∧ yield(each_source_in_argument_order) ∧ preserve_bounded_window
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_cache ∧ independent_traversal ∧ exact_capped_count)
  | source_boundary(x) → admit(CljonicSource) ∧ reject(external_ranges_and_incompatible_element_types)
  | traces_to(REQ-FN-088 ∧ REQ-SEQ-022)

λ S2_mapcat_producer_contract(x). mapcat(callback, source...) → owning_lazy(MapcatProducer)
  | mechanism(x) → coordinate(callback_copy ∧ source_copies ∧ lockstep_traversal ∧ callback_result_traversal ∧ common_element_storage)
  | responsibility(x) → own(callback_copy ∧ all_source_copies) ∧ advance_to_first_exhausted_source ∧ emit(each_callback_result_in_traversal_order)
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_cache ∧ bounded_window ∧ exact_capped_count ∧ independent_traversal)
  | callback_boundary(x) → admit(nothrow_callback ∧ safe_source_parameters ∧ CljonicSource_result) ∧ reject(external_ranges_and_unsafe_results)
  | traces_to(REQ-FN-089 ∧ REQ-SEQ-022)

λ S2_mapv_eager_vector_contract(x). mapv(callback, source...) → eager_bounded_owned_Vector
  | mechanism(x) → coordinate(callback_copy ∧ source_copies ∧ lockstep_traversal ∧ callback_result_storage)
  | responsibility(x) → advance_to_first_exhausted_source ∧ eagerly_append(each_callback_result) ∧ ignore_remaining_elements
  | resource_boundary(x) → preserve(no_heap ∧ bounded_owning_result ∧ no_hidden_source_mutation)
  | callback_boundary(x) → share(MapFunction_source_admission ∧ safe_nothrow_callback_policy) ∧ reject(external_ranges_and_unsafe_results)
  | result_boundary(x) → distinguish(MapProducer_from_mapv) ∧ emit(storable_nothrow_callback_result)
  | traces_to(REQ-FN-090 ∧ REQ-FN-032 ∧ REQ-SEQ-022)

λ S2_keys_producer_contract(x). keys(map) → owning_lazy(KeysProducer)
  | mechanism(x) → coordinate(Map_owned_copy ∧ const_key_traversal ∧ logical_Map_iteration)
  | responsibility(x) → yield(copied_map_keys) ∧ preserve(input_map) ∧ provide_bounded_count
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_key_cache ∧ independent_const_traversal)
  | domain_boundary(x) → admit_exactly_one(CljonicMap) ∧ reject(external_ranges ∧ containers ∧ scalar ∧ producer ∧ MapEntry ∧ wrong_arity)
  | traces_to(REQ-FN-029J)

λ S2_vals_producer_contract(x). vals(map) → owning_lazy(ValsProducer)
  | mechanism(x) → coordinate(Map_owned_copy ∧ const_value_traversal ∧ logical_Map_iteration)
  | responsibility(x) → yield(copied_map_values) ∧ preserve(input_map) ∧ provide_bounded_count
  | resource_boundary(x) → preserve(no_heap ∧ no_materialized_value_cache ∧ independent_const_traversal)
  | domain_boundary(x) → admit_exactly_one(CljonicMap) ∧ reject(external_ranges ∧ containers ∧ scalar ∧ producer ∧ MapEntry ∧ wrong_arity)
  | traces_to(REQ-FN-029K)

λ S2_merge_map_contract(x). bounded_merge_implementation_coordination
  | mechanism(x) → coordinate(Map_copying ∧ safe_key_value_conversion ∧ duplicate_key_replacement)
  | responsibility(x) → implement_later_mapping_replacement_without_mutating_source_maps
  | resource_boundary(x) → preserve(no_heap ∧ bounded_result ∧ no_hidden_mutation)
  | component_boundary(x) → expose(one owning Map implementation surface ∧ retain_arity_and_capacity_decision_in_requirements_and_specification)

λ S2_merge_with_contract(x). merge_with(callback, maps...) → bounded_owned_Map
  | mechanism(x) → coordinate(Map_copies ∧ safe_callback_copy ∧ left_to_right_duplicate_fold ∧ lossless_result_storage)
  | responsibility(x) → isolate(Map_copy_storage ∧ callback_result_storage ∧ left_to_right_accumulator_update)
  | resource_boundary(x) → preserve(no_heap ∧ bounded_capacity ∧ constexpr_when_supported ∧ no_hidden_mutable_state)
  | traces_to(REQ-FN-029M)

λ S2_split_with_contract(x). split_with(predicate, source) → pair(TakeWhile(predicate, source) ∧ DropWhile(predicate, source))
  | predicate_and_source_admission(x) → inherit(REQ-FN-041)
  | ownership(x) → independent_predicate_and_source_copies_for_both_views
  | observation_window(x) → shared_original_bounded_source_window
  | prefix(x) → TakeWhile_true_prefix_excludes_first_false
  | suffix(x) → DropWhile_initial_true_prefix_skip_retains_first_false_and_remaining_window
  | construction(x) → no_traversal ∧ no_predicate_invocation
  | traversal(x) → independent_fresh_views ∧ exact_count_by_fresh_traversal
  | storage(x) → no_result_cache ∧ no_cross_view_cache ∧ no_ring_buffer
  | classify_as(RequirementsBacked) ∧ trace_to(REQ-FN-079 ∧ REQ-FN-041 ∧ REQ-SEQ-022)
  | lifecycle(x) → contract_binding ∧ implementation_and_verification_approval_separate

λ S2_reduce_function_contract(x). reduce(f, source) → coordinate_left_fold_across_supported_source_windows
  | mechanism(x) → share(callable_signature_accumulator_and_source_bound_services)
  | responsibility(x) → fold_one_original_observation_and_preserve_complete_result_semantics)
  | traces_to(REQ-FN-034 ∧ REQ-DIAG-009)

λ S2_disj_function_contract(x). disj(set, values...) → coordinate_set_removal_fold_and_diagnostic_services
  | mechanism(x) → reuse_Set_admission_value_conversion_swap_removal_and_left_to_right_fold_components)
  | responsibility(x) → preserve_one_copy_on_modify_result_surface_and_targeted_boundary_diagnostic)

λ traceability_coverage_policy(x). active_implementation_backed_specification(x)
  → require(every_obligation_has_traceable_test(x))
  | deferred_behavioral_specification(x) → classify_as(DeferredStatus)
    ∧ preserve(contract ∧ optional_contract_tests)
    ∧ exclude_from(strict_spec_to_code_gate(x))
    ∧ report(deferred_obligations(x))
    ∧ ¬claim(implementation_backed(x) ∨ test_covered(x) ∨ converged(x))
    ∧ preserve(independently_approved_requirements_backed_api_scope(x))

## S1 - Operations

λ S1_operations_intro(x). operations(x) → C++23 ∧ FP_oriented ∧ HeaderOnlyDistribution
  | development(x) → CMake_orchestration ∧ Catch2_v3_testing ∧ deterministic_quality_tooling
  | distribution(x) → single_AmalgamatedHeader_artifact(x)

λ S1_language(x). programming_language_version(x) ≡ C++23
  | paradigm_preference(x) ≡ FP_oriented

λ S1_test(x). test_framework(x) ≡ Catch2_v3
  | compatible_with(C++23)

λ S1_build(x). build_system(x) ≡ CMake
  | compatible_with(C++23)

λ S1_package_manager(x). package_manager(x) ≡ none_vendored_only
  | optional_dev_dependency_manager(x) ≡ none

λ S1_delivery(x). deployment_method(x) ≡ single_amalgamated_header_release_artifact

λ S1_distribution(x). HeaderOnlyDistribution(x)
  | AmalgamatedHeader(x) → usable_with(one_public_include(x))
  | production_sources(x) → remain_header_only(x)
  | generated_distribution(x) → preserve(source_of_truth_in_modular_headers(x))

λ S1_modular_header_names(x). Collection_type_header(x) → file(cljonic-collection-<name>.hpp)
  | Producer_type_header(x) → file(cljonic-producer-<name>.hpp)
  | standalone_FreeFunction_header(x) → file(cljonic-<operation>.hpp) ∧ ¬suffix(-function)

λ S1_ci_cd(x). ci_cd(x) ≡ local_makefile_target_workflow
  | remote_ci_pipeline(x) ≡ not_required_for_current_scope

λ S1_quality_tools(x). linter_formatter(x) ≡ clang_tidy ∧ clang_format
  | optional_static_analysis(x) ≡ cppcheck ∧ include_what_you_use
  | docs(x) ≡ doxygen_html_site

λ S1_interfaces(x). current_interface_types(x) ≡ header_only_member_api
  ∧ concept_constrained_free_functions ∧ callable_collection_lookup ∧ producer_values
  ∧ explicit_materialization_functions
  | required_callable_member_adapters(x) → permitted_when(explicitly_specified_and_behaviorally_equivalent(x))
  | optional_member_wrappers(x) ≡ non_canonical

λ S1_checked_arithmetic_operations(x). active_implementation(x)
  | specification_propagated(REQ-NUM-015A–015H)
  | modular_header(x) → file(cljonic-arithmetic.hpp) ∧ amalgamated_distribution(x) ≡ generated_from(modular_header)
  | focused_tests(x) → cover(operand_admission ∧ result_type_selection ∧ checked_failure ∧ division_semantics ∧ floating_edge_cases ∧ preflight_equivalence)
  | public_documentation(x) → explain(checked_failure_fallback ∧ no_loss_conversion ∧ quotient_remainder_modulus_examples)

λ S1_value_and_view_model(x). value_returns(x) → prefer(OwningValue)
  | collection_updates(x) → realize(PersistentValueSemantics ∧ DeepCopyUpdate)
  | public_operations(x) → obey(S5_authorized_effect_policy(x))
  | read_only_observation(x) → require(ReadOnlyInteropAccessor ∧ ConstRangeTraversal)
  | contiguous_observation(x) → use(ContiguousConstView) when(complete_active_logical_range_is_contiguous(x))
  | view_lifetime(x) → source_lifetime_bounded(x)

λ S1_sequence_guidance(x). sequence_and_materialization_rules(x) → active_for(approved_operations_and_producers)
  | producer_operation(x) → active(x) when(approved_by_any_governing_requirement(x)
    ∧ governed_by_behavioral_contract(x))

  | counted_Repeat_or_Repeatedly_factory_or_constructor(x) → normalize_finite_count_by(S3_conversion_admission)
  | counted_Repeat_or_Repeatedly_nonpositive_count(x) → represent(empty_finite_producer) ∧ count(0)
  | counted_Repeatedly_nonpositive_count(x) → exclude(callback_invocation_during_construction_or_traversal)
  | Repeatedly(x) → authorize(only_callback_state_and_side_effects_within_declared_step_contract(x))
    ∧ invoke(step_once_per_produced_element(x)) ∧ ¬invoke(step_during_construction(x))
    ∧ require(callback_is_non_throwing_and_non_allocating(x))
    ∧ obey(S3_effect_control(x))
  | Repeatedly(x) → permit(named_function ∨ lambda ∨ function_object) ∧ satisfy(CljonicSource) ∧ exclude(IndexedProducer ∧ CallableLookup ∧ Lookup) ∧ exclude(step_evaluation_during_construction)
  | semantically_infinite_producer(x) → materialize_at_most(CollectionMaximumElementCount)
  | oversized_finite_producer(x) → materialize_as(BoundedPrefixResult) ∧ adjust_effective_endpoint(x)
  | compile_time_known_capacity_or_representability_failure(x) → reject_at_compile_time(x) ∧ diagnostic_not_result_status(x)
  | effective_size(x) → authoritative_for(free_function_observation ∧ producer_iteration ∧ producer_materialization)
  | Range(x) → range_slice_contract(x) ∧ effective_endpoint_normalized_before_iteration(x) ∧ span_arithmetic_avoids_signed_overflow(x)
  | range_member_accessors(start ∧ end ∧ step) → classify_as(non_canonical)
  | bounded_collection_results(x) → require(explicit ProducerMaterialization)
  | implicit_unbounded_nested_materialization(x) → reject(x)

λ S1_is_every_operation(x). predicate_short_circuit(all_observed_source_elements) → return(false) at first_false ∧ return(true) at exhaustion
  | source_admission(x) → capability_based_CljonicSource(x) ∧ ¬producer_kind_source_consumer_edit
  | predicate_admission(x) → copy_constructible_without_throwing ∧ invocable_without_throwing ∧ exact_bool_result
  | traversal(x) → no_exact_count_prepass ∧ no_materialization ∧ stop_at_first_false
  | empty_source(x) → return(true) without(predicate_invocation)
  | unordered_traversal(x) → preserve_Map_and_Set_LogicalTraversalOrder_semantics
  | resource_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI
  | traces_to(REQ-FN-080 ∧ REQ-SEQ-022 ∧ REQ-CAP-006A ∧ REQ-DIAG-009)

λ S1_ffirst_operation(x). nested_first_pipeline(argument) → perform_two_sequential_first_calls_only_when_each_call_is_admitted
  | outer_pipeline(x) → dispatch_through_the_existing_first_services_for_every_admitted_input_including_MapEntry)
  | intermediate_pipeline(x) → derive_the_outer_first_result_type_at_compile_time_and_dispatch_through_existing_first_services_when_admitted)
  | traversal(x) → preserve_each_first_call_observation_policy_and_typed_absence_behavior)
  | result_type(x) → return_the_result_type_of_first(first(argument)) ∧ add_no_materialized_result_or_wrapper)
  | admission(x) → express_outer_and_intermediate_first_API_admission_at_compile_time ∧ use_one_targeted_compile_time_diagnostic_for_unsupported_nesting)
  | unordered_traversal(x) → preserve_Map_and_Set_LogicalTraversalOrder_semantics_at_either_stage)
  | resource_boundary(x) → constexpr_when_supported_by_nested_first ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | state_boundary(x) → fresh_traversal_each_call ∧ preserve_callback_source_copy_rules ∧ no_cache_materialization_or_advance_beyond_first)
  | traces_to(REQ-FN-049 ∧ REQ-FN-002A1 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S1_fnext_operation(x). next_then_first_pipeline(argument) → perform_one_owned_tail_access_then_one_first_observation
  | tail_pipeline(x) → dispatch_through_existing_next_collection_or_capability_admitted_producer_services)
  | first_pipeline(x) → dispatch_through_existing_first_services_on_the_returned_tail)
  | result_boundary(x) → return_the_first_result_of_the_next_result ∧ add_no_materialized_result_or_wrapper)
  | resource_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | traces_to(REQ-FN-053 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S1_second_operation(x). MapEntry_value_or_next_then_first_pipeline(argument) → project_MapEntry_value_or_perform_one_tail_and_first_observation
  | implementation_role(x) → compose_the_existing_MapEntry_projection_next_tail_and_first_observation_services)
  | resource_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | traces_to(REQ-FN-073 ∧ REQ-FN-074 ∧ REQ-FN-002A1 ∧ REQ-FN-002A2 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S1_has_fnext_operation(x). fnext_presence_pipeline(argument) → implement_through_existing_next_tail_presence
  | collection_pipeline(x) → use_existing_collection_next_tail_presence)
  | producer_pipeline(x) → use_existing_capability_admitted_next_tail_observation)
  | result_boundary(x) → return_a_boolean_without_a_typed_default_or_materialized_tail)
  | resource_boundary(x) → constexpr_when_supported ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | traces_to(REQ-FN-054 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ S1_has_ffirst_operation(x). nested_first_presence_pipeline(argument) → return_true_only_when_both_admitted_first_accesses_observe_values
  | outer_pipeline(x) → capture_outer_presence_and_value_from_one_collection_or_producer_first_access)
  | intermediate_pipeline(x) → check_the_captured_value_with_existing_has_first_service_when_admitted)
  | MapEntry(x) → capture_key_as_present_outer_value_then_apply_inner_has_first)
  | absence(x) → treat_DefaultElement_from_an_absent_outer_first_as_absence_not_as_an_observed_intermediate_value)
  | admission(x) → reject_unsupported_argument_or_intermediate_domains_at_compile_time_with_one_targeted_diagnostic)
  | traversal(x) → preserve_first_and_has_first_policies_without_exact_count_prepass_materialization_or_duplicate_outer_observation)
  | resource_boundary(x) → constexpr_when_supported_by_nested_observations ∧ noexcept ∧ non_allocating ∧ non_mutating ∧ no_RTTI)
  | state_boundary(x) → preserve_input_and_nested_value_owned_state ∧ only_existing_authorized_callback_effects)
  | traces_to(REQ-FN-050 ∧ REQ-FN-002A1 ∧ REQ-FN-002A8 ∧ REQ-FN-049 ∧ REQ-DIAG-009)

λ bounded_prefix_semantics(x). oversized_producer(x) → materialize_as(BoundedPrefixResult)
  | prefix_determinism(x) → preserve(source_traversal_order)
  | prefix_cardinality(x) → limited_to(destination_capacity)

λ S1_construction(x). collection_construction(x) ≡ CapacityConstruction
  | literal_deduced(x) → ctad_deduction_guides(x)
  | explicit_capacity(x) → empty_default_construction_valid(x)
  | oversized_initializer(x) → compile_time_failure(x)
  | SourceConstruction(x) → copy_into(owned_bounded_storage(x)) ∧ ¬retain(source_lifetime(x)) ∧ admit_only(external_non_cljonic_range_or_view(x))
  | SameTypeArgumentIsOneElement(x) → single_argument_whose_type_is_element_type(x) → construct_one_element(x) ∧ ¬materialize(x)
  | EnclosureConstruction(x) → sole_cljonic_argument_without_explicit_template_arguments(x) → deduce(element_type ← argument_type ∧ capacity ← one) ∧ produce_one_element(x) ∧ ¬copy(x) ∧ ¬materialize(x)
  | RangeViewMaterialization(x) → preserve(source_traversal_order) ∧ bounded_by(destination_capacity(x))
  | static_extent_source_overflow(x) → compile_time_failure(x)
  | runtime_extent_source_overflow(x) → materialize_as(BoundedPrefixResult)
  | complete_source_materialization(x) → preflight(fits_into) ∧ apply(into)
  | checked_constructor_error_channel(x) → reject(x)

λ S1_type_expression_policy(x). public_template_constraints(x) → prefer(concepts)
  | domain_constraints(x) → encode_as(repo_specific_concepts)
  | traits_usage(x) → allowed_only_if(no_clear_or_portable_concept_form(x))

λ S1_diagnostic_policy(x). compile_time_known_capability_failure(x) → reject_at(public_api_boundary)
  | compile_time_known_capacity_or_representability_overflow(x) → reject_at_compile_time(x)
  | context_dependent_compile_time_failure(x) → prefer(targeted_static_assert_diagnostic(x))
  | diagnostic(x) → identify(relevant_cljonic_capability_capacity_or_value_constraint)
  | diagnostic_wording(x) → specify(meaning_not_compiler_specific_text)
  | runtime_unknown_materialization_cardinality(x) → may_warn(default_maximum_capacity_usage)
  | warning(x) → not_replace(correctness_constraint(x))
  | concept_constraint_diagnostics(x) → enforce_at(public_api_boundary)
  | diagnostic_content(x) → identify(cljonic_capability_or_constraint) ∧ ¬depend_on(compiler_specific_text)

λ S1_constant_evaluation_policy(x). constexpr_eligible_operation(x) → prefer(constexpr)
  | required_compile_time_operation(x) → test_in_constant_expression(x)
  | consteval(x) → use_only_when_compile_time_execution_is_semantically_required
  | valid_input(x) ∧ compile_time_and_runtime_evaluation(x) → produce(equivalent_observable_results)
  | invalid_input(x) → follow(explicit_operation_specific_failure_policy(x))
    ∧ permit(compile_time_rejection_versus_documented_runtime_result(x))
      only_when(explicitly_declared_by_operation_contract(x))

λ S1_user_clarity_policy(x). public_api_constraints(x) → prefer(named_cljonic_concepts)
  | trait_mechanics(x) → hide_inside(cljonic_concepts_namespace)
  | likely_user_error_paths(x) → require(explicit_compile_time_messages)
  | collection_header_examples(x) → focus_on(collection_construction)
  | user_facing_names(x) → prefer(canonical_clojure_terms_like_count_is_empty_and_capacity)
  | cross_cutting_free_operations(x) → document_in(operation_specific_headers)

λ S1_pattern(x). architectural_pattern(x) ≡ functional_core_with_profile_gated_capabilities
  ∧ layered_bounded_value_collection_model

## Cross-Cutting Concept Architecture (S3/S2)

λ concept_architecture_intro(x). public_collection_type(x) ∨ primitive_free_function(x) → participate_in(two_level_concept_model(x))
  | two_level_model(x) → govern(admission ∧ capability) ∧ ¬mix(admission ∨ capability)

### Level 1: CollectionConcept (NominalCollectionRecognition)

λ CollectionConcept_level(x). gate(type) → nominal_cljonic_identity(x) ≡ admission(ClosedNominalCollectionDomain) ∧ classification(CollectionKind)
  | recognition(x) → cljonic_owned_traits(x) ∧ ¬structural_similarity(external_or_standard_container(x))
  | nominal_pattern(x) → applies_to(CljonicVector ∧ CljonicMap ∧ CljonicSet ∧ CljonicQueue ∧ CljonicString)

```cpp
template<class Type>
concept CljonicCollection = detail::is_cljonic_collection_v<Type>;

template<class Type>
concept CljonicVector =
    CljonicCollection<Type> &&
    (detail::collection_kind_of_v<Type> == detail::collection_kind::vector);
```

### Level 1B: CljonicProducer (ProducerConcept) and CljonicSource

λ CljonicProducer_level(x). gate(type) → nominal_producer_identity(x) ≡ admission(producer_domain(x)) ∧ classification(ProducerKind)
  | recognition(x) → cljonic_owned_traits(x) ∧ distinct_domain_from(ClosedNominalCollectionDomain(x))
  | nominal_pattern(x) → applies_to(CljonicRange ∧ CljonicRepeat ∧ CljonicCycle ∧ CljonicIterate ∧ CljonicRepeatedly ∧ TakeWhile ∧ DropWhile)
  | ConstInputRange(x) ≡ std::ranges::input_range<const x>
  | NothrowConstInputRange(x) ≡ ConstInputRange(x) ∧ noexcept(begin ∧ end ∧ dereference ∧ increment ∧ sentinel_compare(x))
  | CljonicSource(x) ≡ (CljonicCollection(x) ∨ CljonicProducer(x)) ∧ NothrowConstInputRange(x)
  | materialization_operations(into ∧ preflight(fits_into)) → constrain_source_by(CljonicSource)
  | producer_observation_api(x) → expose(member(is_finite))

```cpp
template<class Type>
concept CljonicProducer = detail::is_cljonic_producer_v<Type>;

template<class Type>
concept CljonicRange =
    CljonicProducer<Type> &&
    (detail::producer_kind_of_v<Type> == detail::producer_kind::range);

template<class Type>
concept CljonicIterate =
  CljonicProducer<Type> &&
  (detail::producer_kind_of_v<Type> == detail::producer_kind::iterate);

template<class Type>
concept CljonicRepeatedly =
  CljonicProducer<Type> &&
  (detail::producer_kind_of_v<Type> == detail::producer_kind::repeatedly);

template<class Type>
concept CljonicSource =
    (CljonicCollection<Type> || CljonicProducer<Type>) &&
    NothrowConstInputRange<Type>;

```

### Level 1C: CljonicVariant (VariantConcept)

λ CljonicVariant_level(x). gate(type) → nominal_variant_identity(x) ≡ admission(cljonic_variant_traits(x))
  | recognition(x) → cljonic_owned_traits(x) ∧ ¬structural_similarity(std::variant(x))
    ∧ std::variant(x) → ¬admit(x) because(¬cljonic_value_type(x))
  | nominal_pattern(x) → applies_to(cljonic::Variant<Alternatives...>)
  | component_recognition(x) → detail::is_cljonic_variant_v(x) ∧ recurse_into(alternatives(x))
  | walker_mirroring(x) → mirror(contains_floating_point ∧ contains_callable ∧ contains_standard_range)(x)
    ∧ nothrow_equality_recurses_over_alternatives(x)
  | storage_admission(x) → NothrowCollectionElement(alternative(x))
  | equality_admission(x) → ComparableVariantAlternative(alternative(x))

```cpp
template<class Type>
concept CljonicVariant = detail::is_cljonic_variant_v<Type>;

// Alternative admission is layered, mirroring the two-level value model:
// storage admission admits an alternative for map values, vector elements,
// and queue elements; equality admission additionally admits the
// cljonic::Variant itself into equality positions.
template<class Type>
concept NothrowVariantAlternative = NothrowCollectionElement<Type>;

template<class Type>
concept ComparableVariantAlternative =
    NothrowStableEqualityComparable<Type> && NothrowEqualityComparable<Type>;
```

### Level 2: CapabilityConcept (semantic capability gates)

λ CapabilityConcept_level(x). require(admitted_collection(x)) → expose(semantic_capability(x)) to(participate_in(operation(x)))
  | capability(x) → layered_on(CollectionConcept_admission(x))
  | value_capabilities(x) → separate_from(structural_capabilities(x))

```

```cpp
// SequenceableCollection is the current observation baseline; it does not imply
// the independent, closed Seqable capability (REQ-CAP-014), which no type outside
// the cljonic-owned collection family can declare. Emptiness is derived by the
// is_empty free function from count(), not required as a collection member.
template<class C>
concept SequenceableCollection =
    CljonicCollection<C> &&
    requires(const C& c) {
      { c.count() } noexcept -> std::same_as<std::size_t>;
    };

template<class C>
concept IndexedCollection =
    CljonicCollection<C> &&
    requires(const C& c, std::size_t i) {
      { c(i) };
      { c.contains(i) } -> std::same_as<bool>;
    };

template<class C>
concept LookupCollection =
    CljonicCollection<C> &&
    requires(const C& c) {
      typename C::lookup_type;
      { c(std::declval<const typename C::lookup_type&>()) };
      { c.contains(std::declval<const typename C::lookup_type&>()) } -> std::same_as<bool>;
    };

template<class C>
concept AssociativeCollection =
    CljonicCollection<C> &&
    requires(const C& c) {
      typename C::key_type;
      typename C::association_value_type;
      { c.can_assoc(std::declval<const typename C::key_type&>(),
                    std::declval<const typename C::association_value_type&>()) } -> std::same_as<bool>;
      { c.assoc(std::declval<const typename C::key_type&>(),
                std::declval<const typename C::association_value_type&>()) } -> std::same_as<C>;
    };

template<class C>
concept ConjableCollection =
    CljonicCollection<C> &&
    requires(const C& c) {
      typename C::value_type;
      { c.conj(std::declval<const typename C::value_type&>()) } -> std::same_as<C>;
      { c.can_conj(std::declval<const typename C::value_type&>()) } -> std::same_as<bool>;
    };
```

### Level 2B: SequenceableProducer (producer baseline capability gate)

λ SequenceableProducer_level(x). require(admitted_producer(x)) → expose(non_throwing_count(x)) to(participate_in(operation(x)))
  | capability(x) → layered_on(CljonicProducer_admission(x))
  | finite_producer_count(x) → exact_runtime_result_count(x)
    except(finite_Range(x) → min(complete_cardinality(x), CollectionMaximumElementCount))
  | unbounded_producer_count(x) → bounded_observable_traversal_cap(x) ∧ saturated_by(CollectionMaximumElementCount) ∧ ¬equivalent(complete_cardinality(x))
  | current_producer_family(x) → provide(is_finite(x) ∧ const_begin_end_traversal_bounded_by_count(x))
    ∧ family_guarantees(x) → ¬additional_checks_of(SequenceableProducer(x))
  | ¬imply(IndexedProducer(x) ∨ LookupCollection(x)) because(no_callable_operator_parenthesis(x))

```cpp
template<class C>
concept SequenceableProducer =
    CljonicProducer<C> &&
    requires(const C& c) {
      { c.count() } noexcept -> std::same_as<std::size_t>;
    };
```

### Level 2C: IndexedProducer (reserved producer positional-access gate)

λ range_slice_contract(x). Range(x) → provide(x.contains(index))
  ∧ x.contains(index) ↔ index < x.count()
  ∧ ¬provide(contains(x, index) ∨ get(x, key) ∨ x(index))
  ∧ ¬satisfy(Indexed ∨ IndexedProducer ∨ Lookup ∨ Associative)(x)
  ∧ ¬provide(positional_value_retrieval(x))

### Concept naming, scoping, and evolution

λ concept_guidelines_alignment(x). cpp_code(x) → follows(C++CoreGuidelines)
  | concept_identifier(x) → type_level_predicate(x) ∧ pascal_case(x) ∧ governed_by(NL.17)
  | function_identifier(x) → snake_case(x) ∧ namespace_identifier(x) → lowercase(x)
  | nominal_concept(x) → keep(Cljonic_domain_prefix) because(names_closed_collection_domain(x))
  | structural_or_value_capability_concept(x) → ¬require(Cljonic_prefix) because(gated_on_nominal_identity(x) ∧ scope_carried_by(suffix ∨ comparative_name))

λ clojure_library_names(x).
  clojure.core → cljonic::core
  | clojure.set → cljonic::lib_set
  | clojure.string → cljonic::lib_string
  | ∀ core_function(x) → declare_in(cljonic::core) ∧ ¬declare_in(cljonic::)
  | ∀ core_collection_type(x) → retain_in(cljonic::)
  | set_algebra_identifier(x) → prepend(set_, snake_case(x)) when(x ∈ {union, intersection, difference})
  | set_relation_predicate(x) → preserve(is_subset ∨ is_superset)

λ S2_some_predicate_search(x). some(predicate, source) ∧ has_some(predicate, source)
  → coordinate_short_circuit_predicate_search_across_one_cljonic_source_boundary
  | mechanism(x) → reuse_constexpr_range_traversal_typed_default_and_presence_services
  | family_role(x) → try_some(predicate, source) derives_presence_and_result_from(some)
  | boundary(x) → producer_kind_identifies_nominal_identity_only ∧
    ¬serve_as_normal_sequence_consumer_admission_list
  | traces_to(REQ-FN-057 ∧ REQ-FN-058 ∧ REQ-FN-068 ∧ REQ-SEQ-022)

λ S2_callable_collection_callback_admission(x). higher_order_api(callback, inputs...)
  → coordinate_collection_lookup_as_an_ordinary_callback_when_contracts_match
  | mechanism(x) → reuse(CallableLookup ∧ callback_parameter_inspection ∧ safe_implicit_conversion ∧ invoke_result_type_check)
  | responsibility(x) → preserve_each_consumer_traversal_result_effect_and_diagnostic_boundary
  | boundary(x) → keep_collection_lookup_as_callback_input_not_hidden_callback_state
  | component_role(x) → shared_admission_preflight_with_api_owned_traversal_and_result_services
  | traces_to(REQ-FN-059 ∧ REQ-FN-032 ∧ REQ-FN-034 ∧ REQ-FN-035 ∧ REQ-FN-039 ∧ REQ-FN-040 ∧ REQ-FN-056 ∧ REQ-FN-057 ∧ REQ-FN-058)

λ S2_flatten_free_producer(x). flatten(source) → coordinate_flattening_traversal_with_bounded_producer_services
  | mechanism(x) → coordinate_recursive_leaf_traversal_common_leaf_type_maximum_output_count_and_owning_producer_storage
  | responsibility(x) → preserve_incremental_emission_tail_integration_and_public_boundary_diagnostics
  | traces_to(REQ-FN-052 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022)

λ S2_next_tail_capability(x).
  tail_composition(x) → drop(1, source) ∧ source(admitted_by_CljonicSource)
  | collection_tail(x) → lazy_owning_DropProducer(source_element_type)
  | producer_tail(x) → lazy_owning_DropProducer(producer_element_type)
  | rest(x) → next(x) ∧ has_next(x) → first_observable(next(x)) ∧ has_rest(x) → has_next(x)
  | future_producer(x) → add_shared_source_admission ∧ no_specialized_next_tail_trait
  | flatten(source) → constexpr_when_supported ∧ noexcept ∧ non_mutating ∧ no_RTTI
  → traces_to(REQ-FN-052 ∧ REQ-SEQ-022)

λ S2_dedupe_free_producer(x). dedupe(source) → coordinate_consecutive_deduplication_with_bounded_producer_services
  | mechanism(x) → reuse_source_admission_stable_equality_owned_source_state_and_fresh_traversal)
  | responsibility(x) → preserve_explicit_producer_lifecycle_materialization_and_diagnostic_integration)

λ S2_distinct_free_producer(x). distinct(source) → coordinate_observed_value_deduplication_with_bounded_producer_services
  | source_admission(x) → admit_every_capability_compatible_CljonicSource ∧ require_stable_equality_source_elements)
  | mechanism(x) → reuse_source_traversal_stable_equality_owned_source_state_and_fresh_traversal)
  | responsibility(x) → preserve_explicit_producer_lifecycle_materialization_and_diagnostic_integration)
  | excluded_domain(x) → reject(Map ∨ Set ∨ MapEntry ∨ external_ranges ∨ containers ∨ arrays ∨ scalar_sources)
  | registration_boundary(x) → ¬use(producer_kind_whitelist) ∧ ¬require_consumer_edit_when_nominal_producer_kind_is_registered)
  | traces_to(REQ-FN-048 ∧ REQ-FN-002A9 ∧ REQ-SEQ-022 ∧ REQ-DIAG-009)

λ concept_naming(x). CollectionConcept_names(x) → identify_nominal_identity(x)
  | CapabilityConcept_names(x) → identify_semantic_capability(x)
  | public_concept_names(x) → capability_oriented(x) ∧ reject(vague_names)
  | concept_identifiers(x) → pascal_case(x) ∧ distinct_from_functions_and_namespaces(x)

λ concept_scoping(x). nominal_and_capability_concepts(x) → live_in(cljonic::concepts)
  | trait_mechanics(x) → hide_inside(cljonic::concepts_detail) ∨ detail
  | standard_concepts(x) → prefer_at_public_api_boundary

λ concept_storage_orthogonality(x). storage_admission(x) → not_imply(StableEquality ∨ TotalOrder ∨ other_capability)
  | capability_required_by(operation) → constrain_at(public_api_boundary)

λ concept_evolution(x). concepts_gate_free_functions(x)
  | minimal_concept_requirements(x) → only_what_current_functions_need(x)
  | future_requirements(x) → add_when_first_function_needs_them(x)
  | introduce_concept(x) → require(tested_api_boundary(x)) ∧ specify(consumers_and_diagnostics(x))

λ concept_member_naming(x). canonical_cardinality_member(x) ≡ count
  | is_empty(value) ↔ count(value) == 0
  | is_empty(x) → ¬require(collection_member_is_empty(x))
  | member_lookup(x) ≡ operator()(key, fallback = default_result) ∧ contains
  | index_bracket_lookup(x) → omitted_from_all_collections(x)

## Coherence Constraints (S5 → S1)

λ coherence_identity(x). S1 ∧ S2 ∧ S3 ∧ S4 → must_preserve(S5_identity)

λ coherence_control(x). operational_choice(x) → reject_if(violates_S3_constraints)

λ coherence_adaptation(x). adaptation(x) → valid_only_if(backward_compatible_vocabulary ∧ S5_authorized_effect_policy)

λ coherence_type_expression(x). implementation_expression(x) → reject_if(uses_traits_where_clear_concept_exists)

λ coherence_operation_surface(x). collection_operation_change(x) → reject_if(renames_or_redefines_canonical_operation_without_constraint_rationale)

λ coherence_result_semantics(x). architecture_change(x) → reject_if(omits_result_status_classification_or_preflight_alignment)
  | presence_result_change(x) → reject_if(omits_explicit_presence_and_default_value_disambiguation(x))

λ coherence_lifecycle_governance(x). api_scope_change(x) → reject_if(missing_LifecycleClassification_or_missing_RelationModel_gate)

## Traceability

λ traceability_authorities(x). foundation_authority(x) ≡ requirements/requirements-module-1.md ∧ Module1(nominal ∧ storage ∧ no_runtime_service ∧ persistent_value boundaries)
  | capability_authority(x) ≡ requirements/requirements-module-2.md ∧ Module2(concept ∧ result_status ∧ preflight ∧ diagnostic ∧ constant_evaluation ∧ vocabulary requirements)
  | vocabulary_authority(x) ≡ vocabulary.md ∧ canonical_terms(x) → govern(public_names ∧ architecture_references ∧ specifications ∧ tests)
  | module3_stored_collection_authority(x) ≡ requirements/requirements-module-3.md → govern(concrete_storage ∧ linear_scan ∧ swap_and_remove ∧ primitive_free_functions)
  | module4_producer_authority(x) ≡ requirements/requirements-module-4.md → govern(producers ∧ materialization ∧ interop)
  | module5_algorithm_authority(x) ≡ requirements/requirements-module-5.md → govern(composition ∧ traversal_family)
  | module6_numeric_authority(x) ≡ requirements/requirements-module-6.md → govern(checked_arithmetic ∧ callables)
  | module7_extended_domain_authority(x) ≡ requirements/requirements-module-7.md → govern(relations ∧ set_algebra ∧ regex ∧ Atom ∧ formatting ∧ KeywordEnumNameMapping)

λ current_implementation_boundary(x).
  active_presence_surface(x) ≡ TryResult ∧ try_get ∧ try_find ∧ try_get_in ∧ try_first ∧ try_last ∧ try_nth ∧ try_peek ∧ try_ffirst ∧ try_fnext ∧ try_some ∧ has_find ∧ has_get ∧ has_get_in ∧ has_first ∧ has_last ∧ has_nth ∧ has_peek ∧ has_ffirst ∧ has_fnext ∧ has_some
  active_surface(x) ≡ Vector ∧ MapEntry ∧ Map ∧ Set ∧ Queue ∧ String ∧ Variant ∧ Atom ∧ active_presence_surface(x) ∧ Range ∧ Repeat ∧ Cycle ∧ Iterate ∧ Repeatedly ∧ TakeWhile ∧ DropWhile ∧ DropLastProducer ∧ primitive_free_functions ∧ checked_arithmetic_operations ∧ explicit_conversions ∧ map ∧ reduce ∧ filter ∧ filterv ∧ take ∧ drop ∧ split_at ∧ second ∧ take_while ∧ drop_while ∧ drop_last ∧ butlast ∧ nth ∧ nthnext ∧ nthrest ∧ vector_factory ∧ hash_map_factory ∧ map_entry_factory ∧ set_factory ∧ queue_factory ∧ string_factory ∧ variant_factory ∧ atom_factory ∧ deref ∧ reset ∧ swap ∧ into ∧ fits_into
  | approved_but_unimplemented(algorithms_except(map ∧ reduce ∧ filter ∧ filterv ∧ take ∧ drop ∧ split_at ∧ second ∧ take_while ∧ drop_while ∧ drop_last ∧ butlast ∧ nth ∧ nthnext ∧ nthrest ∧ deref ∧ reset ∧ swap) ∨ regexes) → remain_outside(active_surface(x))
  | partition(x) → remain_outside(active_surface(x)) until(requirement_vocabulary_architecture_specification_test_and_implementation_approvals_propagated)
  | approved_but_unimplemented(x) → require(specification_and_implementation_propagated(x)) before(active_surface_inclusion(x))
