CMAKE ?= cmake
CTEST ?= ctest
ifndef VALIDATION_JOBS
VALIDATION_JOBS := $(shell python3 scripts/validation_jobs.py)
endif
export VALIDATION_JOBS
BUILD_JOBS ?= $(VALIDATION_JOBS)
BUILD_DIR ?= build
COVERAGE_BUILD_DIR ?= build-coverage
SANITIZER_BUILD_DIR ?= build-sanitizers
CLJONIC_HEADER ?= cljonic.hpp
CLJONIC_TEST_BINARY ?= $(BUILD_DIR)/cljonic-single-header-probe
CYCLOMATIC_COMPLEXITY_THRESHOLD ?= 4
FUNCTION_LENGTH_THRESHOLD ?= 25
COMPLEXITY_PATH ?= src
COVERAGE_THRESHOLD ?= 100
BROWSER ?= brave-browser
COVERAGE_FILE ?=
LINT_FILE ?=
UPSERT_COVERAGE_FILE ?= cljonic-collection-vector.hpp
UPSERT_FAST_FILE ?= src/$(UPSERT_COVERAGE_FILE)
UPSERT_FAST_COMPLEXITY_PATH ?= $(UPSERT_FAST_FILE)
_COVERAGE_SRC = $(if $(COVERAGE_FILE),$(CURDIR)/src/$(COVERAGE_FILE),$(CURDIR)/src/*)
TRACEABILITY_DIR ?= spec-to-code-traceability
TRACEABILITY_SNAPSHOT ?= $(TRACEABILITY_DIR)/spec-to-code-obligation-ids.snapshot.txt
TRACEABILITY_IDS_CURRENT ?= $(BUILD_DIR)/.traceability-obligation-ids.current.tmp
TRACEABILITY_TEST_IDS_CURRENT ?= $(BUILD_DIR)/.traceability-ids-in-tests.tmp

COMPILE_FAIL_TARGETS = \
	implicit-conversion-compile-fail \
	range-compile-fail \
	variant-compile-fail \
	numeric-predicates-compile-fail \
	min-max-compile-fail \
	min-compile-fail \
	max-compile-fail \
	max-key-compile-fail \
	min-key-compile-fail \
	is-zero-compile-fail \
	is-positive-compile-fail \
	is-negative-compile-fail \
	is-even-compile-fail \
	is-odd-compile-fail \
	identity-compile-fail \
	find-compile-fail \
	try-find-compile-fail \
	try-get-in-compile-fail \
	try-peek-compile-fail \
	get-in-compile-fail \
	frequencies-compile-fail \
	group-by-compile-fail \
	distinct-compile-fail \
	some-compile-fail \
	is-every-compile-fail \
	nth-compile-fail \
	has-find-compile-fail \
	has-get-compile-fail \
	has-get-in-compile-fail \
	has-last-compile-fail \
	has-nth-compile-fail \
	has-peek-compile-fail \
	has-some-compile-fail \
	flatten-compile-fail \
	interleave-compile-fail \
	concat-compile-fail \
	interpose-compile-fail \
	take-compile-fail \
	drop-compile-fail \
	split-at-compile-fail \
	split-with-compile-fail \
	next-compile-fail \
	take-nth-compile-fail \
	partition-compile-fail \
	partition-all-compile-fail \
	partition-by-compile-fail \
	ffirst-compile-fail \
	fnext-compile-fail \
	nfirst-compile-fail \
	first-compile-fail \
	second-compile-fail \
	pop-compile-fail \
	dissoc-compile-fail \
	disj-compile-fail \
	drop-last-compile-fail \
	take-last-compile-fail \
	nthnext-compile-fail \
	nthrest-compile-fail \
	has-next-compile-fail \
	has-rest-compile-fail \
	has-first-compile-fail \
	has-second-compile-fail \
	has-fnext-compile-fail \
	has-ffirst-compile-fail \
	constantly-compile-fail \
	complement-compile-fail \
	every-pred-compile-fail \
	fnil-compile-fail \
	juxt-compile-fail \
	compare-compile-fail \
	equal-compile-fail \
	is-distinct-compile-fail \
	map-compile-fail \
	map-indexed-compile-fail \
	mapcat-compile-fail \
	mapv-compile-fail \
	merge-with-compile-fail \
	reduce-compile-fail \
	filter-compile-fail \
	keep-indexed-compile-fail \
	keys-compile-fail \
	vals-compile-fail \
	merge-compile-fail \
	not-equal-compile-fail \
	assoc-compile-fail \
	assoc-in-compile-fail \
	can-assoc-compile-fail \
	primitive-compile-fail \
	can-conj-compile-fail \
	conj-compile-fail \
	character-is-valid-compile-fail \
	source-construction-compile-fail \
	producer-compile-fail \
	vector-factory-compile-fail \
	hash-map-factory-compile-fail \
	map-entry-factory-compile-fail \
	hash-set-factory-compile-fail \
	queue-factory-compile-fail \
	string-factory-compile-fail \
	ctad-compile-fail

GIT_INDEPENDENT_CHECKS = lint-check complexity-cli header-guards diagnostic-coverage \
	diagnostic-message-labels traceability-spec-to-code docs docs-examples

.DEFAULT_GOAL := help

.PHONY: compile-fail compile-fail-registry
.PHONY: is-every-compile-fail
.PHONY: identity-compile-fail find-compile-fail try-find-compile-fail get-in-compile-fail frequencies-compile-fail group-by-compile-fail distinct-compile-fail some-compile-fail has-some-compile-fail flatten-compile-fail ffirst-compile-fail fnext-compile-fail nfirst-compile-fail first-compile-fail second-compile-fail has-fnext-compile-fail has-ffirst-compile-fail complement-compile-fail every-pred-compile-fail fnil-compile-fail juxt-compile-fail compare-compile-fail numeric-predicates-compile-fail min-max-compile-fail min-compile-fail max-compile-fail is-zero-compile-fail is-positive-compile-fail is-negative-compile-fail is-even-compile-fail is-odd-compile-fail
.PHONY: try-get-in-compile-fail try-peek-compile-fail has-find-compile-fail has-get-compile-fail has-get-in-compile-fail has-last-compile-fail has-nth-compile-fail has-peek-compile-fail
.PHONY: pop-compile-fail dissoc-compile-fail disj-compile-fail drop-last-compile-fail take-last-compile-fail nthnext-compile-fail nthrest-compile-fail has-next-compile-fail has-rest-compile-fail has-first-compile-fail has-second-compile-fail
.PHONY: pop-compile-fail dissoc-compile-fail disj-compile-fail drop-last-compile-fail take-last-compile-fail nthnext-compile-fail nthrest-compile-fail has-next-compile-fail has-rest-compile-fail has-first-compile-fail has-second-compile-fail
.PHONY: interleave-compile-fail concat-compile-fail mapcat-compile-fail
.PHONY: mapv-compile-fail merge-with-compile-fail
.PHONY: interpose-compile-fail take-compile-fail drop-compile-fail split-at-compile-fail split-with-compile-fail nth-compile-fail take-nth-compile-fail partition-compile-fail partition-all-compile-fail partition-by-compile-fail next-compile-fail
.PHONY: distclean
.PHONY: _git-preflight _git-prepare _git-checks _git-resource-checks _git-probe
.PHONY: help all test clean configure coverage coverage-cli sanitizer sanitizer-cli complexity complexity-cli format format-doc-samples core-cheatsheet-format docs-examples lint no-heap-src single-threaded-src no-heap-symbols no-heap-build no-heap-runtime no-heap range-compile-fail find-compile-fail frequencies-compile-fail group-by-compile-fail some-compile-fail has-some-compile-fail flatten-compile-fail ffirst-compile-fail fnext-compile-fail second-compile-fail has-ffirst-compile-fail variant-compile-fail equal-compile-fail is-distinct-compile-fail every-pred-compile-fail fnil-compile-fail map-compile-fail reduce-compile-fail filter-compile-fail keep-indexed-compile-fail take-compile-fail not-equal-compile-fail assoc-compile-fail assoc-in-compile-fail can-assoc-compile-fail can-conj-compile-fail conj-compile-fail character-is-valid-compile-fail primitive-compile-fail source-construction-compile-fail producer-compile-fail ctad-compile-fail vector-factory-compile-fail hash-map-factory-compile-fail map-entry-factory-compile-fail hash-set-factory-compile-fail queue-factory-compile-fail string-factory-compile-fail header-guards diagnostic-coverage diagnostic-message-labels requirements-structure vocabulary-structure audit-scripts trace-id-check _traceability-obligation-ids-current _traceability-test-ids-current traceability-spec-to-code traceability-spec-to-code-update-snapshot traceability-category-report upsert-fast upsert-gate-fast upsert-gate upsert-gate-strict docs git validate cljonic cljonic-test

help:
	@printf '%-12s %s\n' 'all' 'Incremental parallel build and test run'
	@printf '%-12s %s\n' 'clean' 'Clean compiled outputs while preserving configuration and downloaded dependencies'
	@printf '%-12s %s\n' 'distclean' 'Remove build directories, including configuration and dependency caches'
	@printf '%-12s %s\n' 'cljonic' 'Generate the single public header at $(CLJONIC_HEADER)'
	@printf '%-12s %s\n' 'cljonic-test' 'Compile and run the standalone single-header probe'
	@printf '%-12s %s\n' 'complexity' 'Run lizard on COMPLEXITY_PATH (default src); set CYCLOMATIC_COMPLEXITY_THRESHOLD and FUNCTION_LENGTH_THRESHOLD'
	@printf '%-12s %s\n' 'complexity-cli' 'Quiet lizard warning-only check on COMPLEXITY_PATH; fails if thresholds are exceeded'
	@printf '%-12s %s\n' 'primitive-compile-fail' 'Check collection primitive rejection diagnostics and admitted calls'
	@printf '%-12s %s\n' 'coverage' 'Build with instrumentation, run tests, enforce $(COVERAGE_THRESHOLD)% line coverage'
	@printf '%-12s %s\n' 'coverage-cli' 'Same as coverage but print lines % to stdout; set COVERAGE_FILE=foo.hpp to narrow scope'
	@printf '%-12s %s\n' 'docs' 'Generate Doxygen HTML documentation to docs/'
	@printf '%-12s %s\n' 'character-is-valid-compile-fail' 'Verify unsupported character_is_valid inputs produce a targeted diagnostic'
	@printf '%-12s %s\n' 'can-conj-compile-fail' 'Verify can_conj rejection diagnostics for unsupported collections and values'
	@printf '%-12s %s\n' 'conj-compile-fail' 'Verify conj rejection diagnostics for unsupported collections and values'
	@printf '%-12s %s\n' 'diagnostic-coverage' 'Verify every src/ public free-function header is classified as fallback, pending, or excluded (REQ-DIAG-009)'
	@printf '%-12s %s\n' 'identity-compile-fail' 'Verify identity arity and copy-construction rejection diagnostics'
	@printf '%-12s %s\n' 'find-compile-fail' 'Verify Find Map/key domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'get-in-compile-fail' 'Verify get_in nested-domain, path, fallback, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'frequencies-compile-fail' 'Verify Frequencies source-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'group-by-compile-fail' 'Verify GroupBy callback, source-domain, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'some-compile-fail' 'Verify Some callback, source-domain, result, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'has-some-compile-fail' 'Verify HasSome callback, source-domain, result, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'flatten-compile-fail' 'Verify flatten source domain, nested type, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'fnext-compile-fail' 'Verify fnext source-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'first-compile-fail' 'Verify first pair/tuple rejection diagnostics'
	@printf '%-12s %s\n' 'second-compile-fail' 'Verify second source-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'has-fnext-compile-fail' 'Verify has_fnext source-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'ffirst-compile-fail' 'Verify ffirst nested-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'fnext-compile-fail' 'Verify fnext source-domain and arity rejection diagnostics'
	@printf '%-12s %s\n' 'has-ffirst-compile-fail' 'Verify has_ffirst arity and unsupported nested-domain rejection diagnostics'
	@printf '%-12s %s\n' 'complement-compile-fail' 'Verify complement arity, copy, and predicate-result rejection diagnostics'
	@printf '%-12s %s\n' 'every-pred-compile-fail' 'Verify EveryPred arity, copy, invocation, result, and throwing predicate rejection diagnostics'
	@printf '%-12s %s\n' 'is-every-compile-fail' 'Verify is_every callback, source-domain, result, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'nth-compile-fail' 'Verify nth source-domain, index, fallback, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'fnil-compile-fail' 'Verify Fnil arity, copy, conversion, and invocation rejection diagnostics'
	@printf '%-12s %s\n' 'juxt-compile-fail' 'Verify Juxt arity, copy, invocation, and parameter rejection diagnostics'
	@printf '%-12s %s\n' 'compare-compile-fail' 'Verify compare and boolean-ordering operand-domain rejection diagnostics'
	@printf '%-12s %s\n' 'diagnostic-message-labels' 'Verify every src/ diagnostic message opens with a cljonic::<entity>: label (REQ-DIAG-011)'
	@printf '%-12s %s\n' 'requirements-structure' 'Audit requirement IDs, declared domains, attribution, and rationale provenance'
	@printf '%-12s %s\n' 'vocabulary-structure' 'Audit term metadata and Related links in vocabulary.md'
	@printf '%-12s %s\n' 'audit-scripts' 'Run validation-tool regressions and structural/trace-ID audit self-tests'
	@printf '%-12s %s\n' 'compile-fail' 'Run registered checks with VALIDATION_JOBS workers (auto: $(VALIDATION_JOBS)); audit completeness first'
	@printf '%-12s %s\n' 'compile-fail-registry' 'Reject missing, duplicate, or stale compile-fail registrations'
	@printf '%-12s %s\n' 'trace-id-check' 'Focused Allium obligation check; set SPEC=... TESTS="..." (optional EXACT=1 for dedicated tests)'
	@printf '%-12s %s\n' 'docs-examples' 'Compile Doxygen samples with VALIDATION_JOBS workers (auto: $(VALIDATION_JOBS))'
	@printf '%-12s %s\n' 'format' 'Format source/test C/C++ files and Doxygen C++ sample blocks'
	@printf '%-12s %s\n' 'format-doc-samples' 'Format Doxygen C++ sample blocks in src/* headers with clang-format'
	@printf '%-12s %s\n' 'git' 'Bounded pre-commit gate (VALIDATION_JOBS=$(VALIDATION_JOBS)); quiet by default, GIT_QUIET=0 for verbose'
	@printf '%-12s %s\n' 'header-guards' 'Verify every src/ and tests/ header uses #pragma once (no include guards)'
	@printf '%-12s %s\n' 'help' 'Show available targets'
	@printf '%-12s %s\n' 'lint' 'Run clang-format and clang-tidy checks; set LINT_FILE=src/foo.hpp or tests/bar.cpp to narrow scope'
	@printf '%-12s %s\n' 'lint-check' 'Check formatting and clang-tidy without rewriting source files'
	@printf '%-12s %s\n' 'no-heap' 'Strict resource gate for modular/generated headers: source checks, probe builds, and symbol scan'
	@printf '%-12s %s\n' 'no-heap-src' 'Fail if src contains common heap-allocation APIs or heap-backed STL containers'
	@printf '%-12s %s\n' 'no-heap-symbols' 'Fail if compiled artifact contains forbidden allocator symbols'
	@printf '%-12s %s\n' 'single-threaded-src' 'Fail if src creates or synchronizes threads internally'
	@printf '%-12s %s\n' 'range-compile-fail' 'Verify statically oversized range sources fail for all collections and header variants'
	@printf '%-12s %s\n' 'variant-compile-fail' 'Verify Variant storage rejection and free-function targeted diagnostics for all header variants'
	@printf '%-12s %s\n' 'sanitizer' 'Build with ASan+UBSan and run tests'
	@printf '%-12s %s\n' 'sanitizer-cli' 'Quiet ASan+UBSan run for loops; prints sanitizer:ok on pass'
	@printf '%-12s %s\n' 'source-construction-compile-fail' 'Verify source-construction admission: cljonic sources rejected unless element-type or enclosure; C++ range/view sources admitted'
	@printf '%-12s %s\n' 'producer-compile-fail' 'Verify producer factory rejections use targeted RejectionDiagnostic messages'
	@printf '%-12s %s\n' 'vector-factory-compile-fail' 'Verify vector factory admission, argument bounds, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'hash-map-factory-compile-fail' 'Verify hash_map factory admission, capacity bounds, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'hash-set-factory-compile-fail' 'Verify hash_set factory admission, capacity bounds, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'queue-factory-compile-fail' 'Verify queue factory admission, capacity bounds, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'string-factory-compile-fail' 'Verify string factory admission, capacity bounds, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'map-entry-factory-compile-fail' 'Verify map_entry factory arity, element admission, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'map-compile-fail' 'Verify map source, callback, and result admission with targeted rejection diagnostics'
	@printf '%-12s %s\n' 'map-indexed-compile-fail' 'Verify map_indexed source, callback, and result admission'
	@printf '%-12s %s\n' 'reduce-compile-fail' 'Verify reduce source, function, accumulator, and conversion admission with targeted rejection diagnostics'
	@printf '%-12s %s\n' 'filter-compile-fail' 'Verify filter source, predicate, conversion, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'keep-indexed-compile-fail' 'Verify Keep Indexed source, transformer, conversion, and targeted rejection diagnostics'
	@printf '%-12s %s\n' 'partition-compile-fail' 'Verify partition source, pad, count, step, and arity rejection diagnostics'
	@printf '%-12s %s\n' 'ctad-compile-fail' 'Verify out-of-domain Range deduction fails with one labeled REQ-DIAG-012 message'
	@printf '%-12s %s\n' 'test' 'Incremental parallel rebuild and modular/generated parallel test run'
	@printf '%-12s %s\n' 'traceability-category-report' 'Non-blocking obligation-family diagnostics from snapshot vs test TRACE_ID coverage'
	@printf '%-12s %s\n' 'traceability-spec-to-code' 'Strict spec-to-code traceability gate (set-scoped allium, snapshot sync, test macro trace coverage)'
	@printf '%-12s %s\n' 'traceability-spec-to-code-update-snapshot' 'Regenerate committed spec-to-code obligation snapshot from current specs'
	@printf '%-12s %s\n' 'upsert-fast' 'Fast scoped loop: lint and complexity-cli for UPSERT_FAST_FILE'
	@printf '%-12s %s\n' 'upsert-gate-fast' 'Coherent-slice gate: lint, complexity, active traceability, and no-heap'
	@printf '%-12s %s\n' 'upsert-gate' 'Fail-fast loop gate: lint, complexity-cli, asan-ubsan, coverage-cli for UPSERT_COVERAGE_FILE'
	@printf '%-12s %s\n' 'upsert-gate-strict' 'Pre-final gate: upsert-gate plus strict spec-to-code traceability and no-heap verification'
	@printf '%-12s %s\n' 'validate' 'Non-mutating green-state validation: format, lint, complexity, sanitizers, coverage, traceability, and no-heap without doc regeneration'

all: test

.PHONY: implicit-conversion-compile-fail
implicit-conversion-compile-fail: cljonic
	@python3 scripts/check-implicit-conversion-compile-failures.py

cljonic: scripts/amalgamate.py $(wildcard src/*.hpp)
	@python3 scripts/amalgamate.py --source-dir src --root cljonic-core.hpp --output $(CLJONIC_HEADER)
	@echo "cljonic:ok:header=$(CLJONIC_HEADER)"

cljonic-test: cljonic tests/cljonic-single-header-probe.cpp
	@mkdir -p $(BUILD_DIR)
	@$(CXX) -std=c++23 -Wall -Wextra -Werror -I . tests/cljonic-single-header-probe.cpp -o $(CLJONIC_TEST_BINARY)
	@$(CLJONIC_TEST_BINARY)
	@rm -f $(CLJONIC_TEST_BINARY)
	@echo "cljonic-test:ok"

test: configure
	$(CMAKE) --build $(BUILD_DIR) --parallel $(BUILD_JOBS)
	$(CTEST) --test-dir $(BUILD_DIR) --output-on-failure --parallel $(BUILD_JOBS)

configure: $(BUILD_DIR)/CMakeCache.txt

$(BUILD_DIR)/CMakeCache.txt: CMakeLists.txt
	@$(CMAKE) -S . -B $(BUILD_DIR) > /dev/null

coverage:
	@if [ -d "$(COVERAGE_BUILD_DIR)" ]; then find "$(COVERAGE_BUILD_DIR)" -name '*.gcda' -delete; fi
	$(CMAKE) -S . -B $(COVERAGE_BUILD_DIR) -DCLJONIC_COVERAGE=ON
	$(CMAKE) --build $(COVERAGE_BUILD_DIR) --parallel $(BUILD_JOBS)
	lcov --zerocounters --directory $(COVERAGE_BUILD_DIR)
	$(CTEST) --test-dir $(COVERAGE_BUILD_DIR) --output-on-failure
	lcov --capture --directory $(COVERAGE_BUILD_DIR) \
	     --include '$(CURDIR)/src/*' \
	     --output-file $(COVERAGE_BUILD_DIR)/coverage.info
	lcov --extract $(COVERAGE_BUILD_DIR)/coverage.info '$(CURDIR)/src/*' \
	     --output-file $(COVERAGE_BUILD_DIR)/coverage-src.info
	genhtml $(COVERAGE_BUILD_DIR)/coverage-src.info \
	        --output-directory $(COVERAGE_BUILD_DIR)/coverage-report
	$(BROWSER) file://$(CURDIR)/$(COVERAGE_BUILD_DIR)/coverage-report/index.html &
	lcov --summary $(COVERAGE_BUILD_DIR)/coverage-src.info \
	     --fail-under-lines $(COVERAGE_THRESHOLD)

coverage-cli:
	@if [ -d "$(COVERAGE_BUILD_DIR)" ]; then find "$(COVERAGE_BUILD_DIR)" -name '*.gcda' -delete; fi
	@$(CMAKE) -S . -B $(COVERAGE_BUILD_DIR) -DCLJONIC_COVERAGE=ON > /dev/null
	@$(CMAKE) --build $(COVERAGE_BUILD_DIR) --parallel $(BUILD_JOBS) > /dev/null
	@lcov --zerocounters --directory $(COVERAGE_BUILD_DIR) \
	     > $(COVERAGE_BUILD_DIR)/.lcov-out.tmp 2>&1 || \
	     (cat $(COVERAGE_BUILD_DIR)/.lcov-out.tmp; exit 1)
	@$(CTEST) --test-dir $(COVERAGE_BUILD_DIR) --output-on-failure \
	     > $(COVERAGE_BUILD_DIR)/.ctest-out.tmp 2>&1 || \
	     (cat $(COVERAGE_BUILD_DIR)/.ctest-out.tmp; exit 1)
	@lcov --capture --directory $(COVERAGE_BUILD_DIR) \
	     --include '$(CURDIR)/src/*' \
	     --output-file $(COVERAGE_BUILD_DIR)/coverage.info \
	     > $(COVERAGE_BUILD_DIR)/.lcov-out.tmp 2>&1 || \
	     (cat $(COVERAGE_BUILD_DIR)/.lcov-out.tmp; exit 1)
	@lcov --extract $(COVERAGE_BUILD_DIR)/coverage.info '$(_COVERAGE_SRC)' \
	     --output-file $(COVERAGE_BUILD_DIR)/coverage-src.info \
	     > $(COVERAGE_BUILD_DIR)/.lcov-out.tmp 2>&1 || \
	     (cat $(COVERAGE_BUILD_DIR)/.lcov-out.tmp; exit 1)
	@lcov --summary $(COVERAGE_BUILD_DIR)/coverage-src.info \
	     --fail-under-lines $(COVERAGE_THRESHOLD) \
	     > $(COVERAGE_BUILD_DIR)/.lcov-out.tmp 2>&1 || \
	     (cat $(COVERAGE_BUILD_DIR)/.lcov-out.tmp; exit 1)
	@awk '/lines\.\.\./{printf "coverage:lines=%s\n", $$2}' $(COVERAGE_BUILD_DIR)/.lcov-out.tmp

sanitizer:
	$(CMAKE) -S . -B $(SANITIZER_BUILD_DIR) -DCLJONIC_SANITIZERS=asan-ubsan
	$(CMAKE) --build $(SANITIZER_BUILD_DIR) --parallel $(BUILD_JOBS)
	$(CTEST) --test-dir $(SANITIZER_BUILD_DIR) --output-on-failure --parallel $(BUILD_JOBS)

sanitizer-cli:
	@$(CMAKE) -S . -B $(SANITIZER_BUILD_DIR) -DCLJONIC_SANITIZERS=asan-ubsan > /dev/null
	@$(CMAKE) --build $(SANITIZER_BUILD_DIR) --parallel $(BUILD_JOBS) > /dev/null
	@$(CTEST) --test-dir $(SANITIZER_BUILD_DIR) --output-on-failure \
	     > $(SANITIZER_BUILD_DIR)/.ctest-out.tmp 2>&1 || \
	     (cat $(SANITIZER_BUILD_DIR)/.ctest-out.tmp; exit 1)
	@echo "sanitizer:ok"

complexity:
	@command -v lizard > /dev/null 2>&1 || (echo "missing required tool: lizard" >&2; exit 1)
	@lizard -C $(CYCLOMATIC_COMPLEXITY_THRESHOLD) -L $(FUNCTION_LENGTH_THRESHOLD) $(COMPLEXITY_PATH)

complexity-cli:
	@command -v lizard > /dev/null 2>&1 || (echo "missing required tool: lizard" >&2; exit 1)
	@lizard -C $(CYCLOMATIC_COMPLEXITY_THRESHOLD) -L $(FUNCTION_LENGTH_THRESHOLD) -w $(COMPLEXITY_PATH)
	@echo "complexity:ok"

range-compile-fail: cljonic scripts/check-range-compile-failures.py
	@python3 scripts/check-range-compile-failures.py

variant-compile-fail: cljonic scripts/check-variant-compile-failures.py
	@python3 scripts/check-variant-compile-failures.py

equal-compile-fail: cljonic scripts/check-equal-compile-failures.py
	@python3 scripts/check-equal-compile-failures.py

is-distinct-compile-fail: cljonic scripts/check-is-distinct-compile-failures.py
	@python3 scripts/check-is-distinct-compile-failures.py

not-equal-compile-fail: cljonic scripts/check-not-equal-compile-failures.py
	@python3 scripts/check-not-equal-compile-failures.py

map-compile-fail: cljonic scripts/check-map-compile-failures.py
	@python3 scripts/check-map-compile-failures.py

map-indexed-compile-fail: cljonic scripts/check-map-indexed-compile-failures.py
	@python3 scripts/check-map-indexed-compile-failures.py

reduce-compile-fail: cljonic scripts/check-reduce-compile-failures.py
	@python3 scripts/check-reduce-compile-failures.py

filter-compile-fail: cljonic scripts/check-filter-compile-failures.py
	@python3 scripts/check-filter-compile-failures.py

keep-indexed-compile-fail: cljonic scripts/check-keep-indexed-compile-failures.py
	@python3 scripts/check-keep-indexed-compile-failures.py

keys-compile-fail: cljonic scripts/check-keys-compile-failures.py
	@python3 scripts/check-keys-compile-failures.py

vals-compile-fail: cljonic scripts/check-vals-compile-failures.py
	@python3 scripts/check-vals-compile-failures.py

merge-compile-fail: cljonic scripts/check-merge-compile-failures.py
	@python3 scripts/check-merge-compile-failures.py

assoc-compile-fail: cljonic scripts/check-assoc-compile-failures.py
	@python3 scripts/check-assoc-compile-failures.py

assoc-in-compile-fail: cljonic scripts/check-assoc-in-compile-failures.py
	@python3 scripts/check-assoc-in-compile-failures.py

can-assoc-compile-fail: cljonic scripts/check-can-assoc-compile-failures.py
	@python3 scripts/check-can-assoc-compile-failures.py

can-conj-compile-fail: cljonic scripts/check-can-conj-compile-failures.py
	@python3 scripts/check-can-conj-compile-failures.py

conj-compile-fail: cljonic scripts/check-conj-compile-failures.py
	@python3 scripts/check-conj-compile-failures.py

character-is-valid-compile-fail: cljonic scripts/check-character-is-valid-compile-failures.py
	@python3 scripts/check-character-is-valid-compile-failures.py

identity-compile-fail: cljonic scripts/check-identity-compile-failures.py
	@python3 scripts/check-identity-compile-failures.py

numeric-predicates-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py

is-zero-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py is_zero

is-positive-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py is_positive

is-negative-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py is_negative

is-even-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py is_even

is-odd-compile-fail: cljonic scripts/check-numeric-predicates-compile-failures.py
	@python3 scripts/check-numeric-predicates-compile-failures.py is_odd

min-max-compile-fail: cljonic scripts/check-min-max-compile-failures.py
	@python3 scripts/check-min-max-compile-failures.py

min-compile-fail: cljonic scripts/check-min-max-compile-failures.py
	@python3 scripts/check-min-max-compile-failures.py min

max-compile-fail: cljonic scripts/check-min-max-compile-failures.py
	@python3 scripts/check-min-max-compile-failures.py max

max-key-compile-fail: cljonic scripts/check-max-key-compile-failures.py
	@python3 scripts/check-max-key-compile-failures.py

min-key-compile-fail: cljonic scripts/check-min-key-compile-failures.py
	@python3 scripts/check-min-key-compile-failures.py

find-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive find

try-find-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive try_find

try-get-in-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive try_get_in

try-peek-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive try_peek

has-find-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_find

has-get-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_get

has-get-in-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_get_in

has-last-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_last

has-nth-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_nth

has-peek-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_peek

get-in-compile-fail: cljonic scripts/check-get-in-compile-failures.py
	@python3 scripts/check-get-in-compile-failures.py

frequencies-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive frequencies

group-by-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive group_by

distinct-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive distinct

some-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive some

is-every-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive is_every

nth-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive nth

has-some-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_some

flatten-compile-fail: cljonic scripts/check-flatten-compile-failures.py
	@python3 scripts/check-flatten-compile-failures.py

interleave-compile-fail: cljonic scripts/check-interleave-compile-failures.py
	@python3 scripts/check-interleave-compile-failures.py

concat-compile-fail: cljonic scripts/check-concat-compile-failures.py
	@python3 scripts/check-concat-compile-failures.py

mapcat-compile-fail: cljonic scripts/check-mapcat-compile-failures.py
	@python3 scripts/check-mapcat-compile-failures.py

mapv-compile-fail: cljonic scripts/check-mapv-compile-failures.py
	@python3 scripts/check-mapv-compile-failures.py

merge-with-compile-fail: cljonic scripts/check-merge-with-compile-failures.py
	@python3 scripts/check-merge-with-compile-failures.py

interpose-compile-fail: cljonic scripts/check-interpose-compile-failures.py
	@python3 scripts/check-interpose-compile-failures.py

take-compile-fail: cljonic scripts/check-take-compile-failures.py
	@python3 scripts/check-take-compile-failures.py

drop-compile-fail: cljonic scripts/check-drop-compile-failures.py
	@python3 scripts/check-drop-compile-failures.py

split-at-compile-fail: cljonic scripts/check-split-at-compile-failures.py
	@python3 scripts/check-split-at-compile-failures.py

split-with-compile-fail: cljonic scripts/check-split-with-compile-failures.py
	@python3 scripts/check-split-with-compile-failures.py

next-compile-fail: cljonic scripts/check-next-compile-failures.py
	@python3 scripts/check-next-compile-failures.py

take-nth-compile-fail: cljonic scripts/check-take-nth-compile-failures.py
	@python3 scripts/check-take-nth-compile-failures.py

partition-compile-fail: cljonic scripts/check-partition-compile-failures.py
	@python3 scripts/check-partition-compile-failures.py

partition-all-compile-fail: cljonic scripts/check-partition-all-compile-failures.py
	@python3 scripts/check-partition-all-compile-failures.py

partition-by-compile-fail: cljonic scripts/check-partition-by-compile-failures.py
	@python3 scripts/check-partition-by-compile-failures.py

ffirst-compile-fail: cljonic scripts/check-ffirst-compile-failures.py
	@python3 scripts/check-ffirst-compile-failures.py

fnext-compile-fail: cljonic scripts/check-fnext-compile-failures.py
	@python3 scripts/check-fnext-compile-failures.py

nfirst-compile-fail: cljonic scripts/check-nfirst-compile-failures.py
	@python3 scripts/check-nfirst-compile-failures.py

first-compile-fail: cljonic scripts/check-first-compile-failures.py
	@python3 scripts/check-first-compile-failures.py

second-compile-fail: cljonic scripts/check-second-compile-failures.py
	@python3 scripts/check-second-compile-failures.py

pop-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive pop

dissoc-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive dissoc

disj-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive disj

drop-last-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive drop_last

take-last-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive take_last

nthnext-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive nthnext

nthrest-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive nthrest

has-next-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_next

has-rest-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_rest

has-first-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_first

has-second-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py --primitive has_second

has-fnext-compile-fail: cljonic scripts/check-has-fnext-compile-failures.py
	@python3 scripts/check-has-fnext-compile-failures.py

has-ffirst-compile-fail: cljonic scripts/check-has-ffirst-compile-failures.py
	@python3 scripts/check-has-ffirst-compile-failures.py

constantly-compile-fail: cljonic scripts/check-constantly-compile-failures.py
	@python3 scripts/check-constantly-compile-failures.py

complement-compile-fail: cljonic scripts/check-complement-compile-failures.py
	@python3 scripts/check-complement-compile-failures.py

every-pred-compile-fail: cljonic scripts/check-every-pred-compile-failures.py
	@python3 scripts/check-every-pred-compile-failures.py

fnil-compile-fail: cljonic scripts/check-fnil-compile-failures.py
	@python3 scripts/check-fnil-compile-failures.py

juxt-compile-fail: cljonic scripts/check-juxt-compile-failures.py
	@python3 scripts/check-juxt-compile-failures.py

compare-compile-fail: cljonic scripts/check-compare-compile-failures.py
	@python3 scripts/check-compare-compile-failures.py

primitive-compile-fail: cljonic scripts/check-primitive-compile-failures.py
	@python3 scripts/check-primitive-compile-failures.py $(if $(PRIMITIVE),--primitive "$(PRIMITIVE)",)

source-construction-compile-fail: cljonic scripts/check-source-construction-compile-failures.py
	@python3 scripts/check-source-construction-compile-failures.py

producer-compile-fail: cljonic scripts/check-producer-compile-failures.py
	@python3 scripts/check-producer-compile-failures.py

vector-factory-compile-fail: cljonic scripts/check-vector-factory-compile-failures.py
	@python3 scripts/check-vector-factory-compile-failures.py

hash-map-factory-compile-fail: cljonic scripts/check-hash-map-factory-compile-failures.py
	@python3 scripts/check-hash-map-factory-compile-failures.py

map-entry-factory-compile-fail: cljonic scripts/check-map-entry-factory-compile-failures.py
	@python3 scripts/check-map-entry-factory-compile-failures.py

hash-set-factory-compile-fail: cljonic scripts/check-hash-set-factory-compile-failures.py
	@python3 scripts/check-hash-set-factory-compile-failures.py

queue-factory-compile-fail: cljonic scripts/check-queue-factory-compile-failures.py
	@python3 scripts/check-queue-factory-compile-failures.py

string-factory-compile-fail: cljonic scripts/check-string-factory-compile-failures.py
	@python3 scripts/check-string-factory-compile-failures.py

ctad-compile-fail: cljonic scripts/check-ctad-diagnostics.py
	@python3 scripts/check-ctad-diagnostics.py

header-guards:
	@python3 scripts/check-header-guards.py

diagnostic-coverage:
	@python3 scripts/check-free-function-diagnostics.py

diagnostic-message-labels:
	@python3 scripts/check-diagnostic-message-labels.py

requirements-structure:
	@python3 scripts/check-requirements-structure.py

vocabulary-structure:
	@python3 scripts/check-vocabulary-structure.py

audit-scripts:
	@out=$$(python3 scripts/test-validation-tools.py 2>&1) || { printf '%s\n' "$$out"; exit 1; }
	@python3 scripts/check-requirements-structure.py --self-test
	@python3 scripts/check-vocabulary-structure.py --self-test
	@python3 scripts/check-spec-test-trace-ids.py --self-test

compile-fail-registry:
	@python3 scripts/check_compile_fail_registry.py --makefile Makefile --targets $(COMPILE_FAIL_TARGETS)

compile-fail: compile-fail-registry
	+@python3 scripts/run-compile-fail.py --jobs "$(VALIDATION_JOBS)" --make "$(MAKE)" --targets $(COMPILE_FAIL_TARGETS)

trace-id-check:
	@test -n "$(SPEC)" || (echo "usage: make trace-id-check SPEC=specs/primitives/foo.allium TESTS=\"tests/foo.cpp tests/shared.cpp\"" >&2; exit 2)
	@test -n "$(TESTS)" || (echo "trace-id-check: TESTS is required" >&2; exit 2)
	@python3 scripts/check-spec-test-trace-ids.py $(if $(EXACT),--exact,) "$(SPEC)" $(TESTS)

format:
	@command -v clang-format > /dev/null 2>&1 || (echo "missing required tool: clang-format" >&2; exit 1)
	@find src tests -type f \( -name '*.hpp' -o -name '*.h' -o -name '*.cpp' -o -name '*.cc' \) -print0 | \
		xargs -0 -r clang-format -i
	@$(MAKE) --no-print-directory -s format-doc-samples > /dev/null
	@echo "format:ok"

format-doc-samples:
	@command -v clang-format > /dev/null 2>&1 || (echo "missing required tool: clang-format" >&2; exit 1)
	@find src -type f \( -name '*.hpp' -o -name '*.h' \) -print0 | \
		xargs -0 -r -n 1 -P "$(VALIDATION_JOBS)" scripts/format-doc-samples.pl
	@$(MAKE) --no-print-directory -s core-cheatsheet-format
	@echo "format-doc-samples:ok"

core-cheatsheet-format:
	@python3 scripts/check-core-cheatsheet-format.py --self-test

docs-examples: cljonic
	@python3 scripts/compile-doc-samples.py --source-dir src --build-dir $(BUILD_DIR)/docs-examples --header $(CLJONIC_HEADER) --jobs "$(VALIDATION_JOBS)"
	@echo "docs-examples:ok"

lint: format
	@$(MAKE) --no-print-directory lint-check

.PHONY: lint-check
lint-check: configure
	@command -v clang-format > /dev/null 2>&1 || (echo "missing required tool: clang-format" >&2; exit 1)
	@command -v clang-tidy > /dev/null 2>&1 || (echo "missing required tool: clang-tidy" >&2; exit 1)
	@$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON > /dev/null
	@if [ -n "$(LINT_FILE)" ]; then \
		clang-format --dry-run --Werror "$(LINT_FILE)"; \
	else \
		find src tests -type f \( -name '*.hpp' -o -name '*.h' -o -name '*.cpp' -o -name '*.cc' \) -print0 | \
		xargs -0 -r clang-format --dry-run --Werror; \
	fi
	@if [ -n "$(LINT_FILE)" ]; then \
		case "$(LINT_FILE)" in \
			src/*.hpp|src/*.h) clang-tidy tests/cljonic-vector-spec-tests.cpp -p $(BUILD_DIR) --quiet --header-filter="^$(CURDIR)/(src|tests)/.*" > $(BUILD_DIR)/.clang-tidy-out.tmp 2>&1 ;; \
			*) clang-tidy "$(LINT_FILE)" -p $(BUILD_DIR) --quiet --header-filter="^$(CURDIR)/(src|tests)/.*" > $(BUILD_DIR)/.clang-tidy-out.tmp 2>&1 ;; \
		esac; \
		status=$$?; \
		grep -E "^$(CURDIR)/(src|tests)/|^src/|^tests/" $(BUILD_DIR)/.clang-tidy-out.tmp | grep -Ev ': note:' || true; \
		rm -f $(BUILD_DIR)/.clang-tidy-out.tmp; \
		exit $$status; \
	else \
		clang-tidy tests/cljonic-vector-spec-tests.cpp -p $(BUILD_DIR) --quiet --header-filter="^$(CURDIR)/(src|tests)/.*" > $(BUILD_DIR)/.clang-tidy-out.tmp 2>&1; \
		status=$$?; \
		grep -E "^$(CURDIR)/(src|tests)/|^src/|^tests/" $(BUILD_DIR)/.clang-tidy-out.tmp | grep -Ev ': note:' || true; \
		rm -f $(BUILD_DIR)/.clang-tidy-out.tmp; \
		exit $$status; \
	fi
	@echo "lint:ok"

no-heap-src:
	@command -v rg > /dev/null 2>&1 || (echo "missing required tool: rg" >&2; exit 1)
	@# Source-level no-heap gate for strict profiles: block common dynamic allocation paths.
	@if rg -n --color never -S -g 'src/**' \
		-e '(^|[^[:alnum:]_])new[[:space:]]' \
		-e '(^|[^[:alnum:]_])delete([[:space:]]|$$)' \
		-e '(^|[^[:alnum:]_])(malloc|calloc|realloc|free|aligned_alloc|posix_memalign)\s*\(' \
		-e 'std::make_unique\s*\(' \
		-e 'std::make_shared\s*\(' \
		-e 'std::allocator\b' \
		-e 'std::pmr::' \
		-e 'std::(vector|deque|list|forward_list|map|multimap|set|multiset|unordered_map|unordered_set|string|basic_string)\b' src; then \
		echo "no-heap-src:fail" >&2; \
		echo "no-heap-src: forbidden heap-allocation pattern found in src" >&2; \
		exit 1; \
	fi
	@echo "no-heap-src:ok"

single-threaded-src:
	@command -v rg > /dev/null 2>&1 || (echo "missing required tool: rg" >&2; exit 1)
	@if rg -n --color never -S -g 'src/**' \
		-e 'std::(jthread|thread|async|mutex|timed_mutex|recursive_mutex|recursive_timed_mutex|shared_mutex|shared_timed_mutex|lock_guard|unique_lock|shared_lock|condition_variable|condition_variable_any|atomic(_flag)?|call_once|once_flag)\b' \
		-e '\b(thread_local|pthread_[[:alnum:]_]*|thrd_[[:alnum:]_]*)\b' \
		-e '\b(CreateThread|CreateRemoteThread|_beginthread(ex)?)\b' src; then \
		echo "single-threaded-src:fail" >&2; \
		echo "single-threaded-src: thread creation or synchronization facility found in src" >&2; \
		exit 1; \
	fi
	@echo "single-threaded-src:ok"

no-heap-symbols:
	@command -v nm > /dev/null 2>&1 || (echo "missing required tool: nm" >&2; exit 1)
	@# Binary-level no-heap gate: verify no allocator symbols in either compiled artifact.
	@for BINARY in $(BUILD_DIR)/cljonic_no_heap_probe $(BUILD_DIR)/cljonic_single_header_no_heap_probe; do \
		if nm "$$BINARY" 2>/dev/null | grep -E '^[0-9a-f]+ [UT] (malloc|free|calloc|realloc|aligned_alloc|posix_memalign|_Znwm|_Znam|_ZdlPv|_ZdaPv)' > /dev/null; then \
			echo "no-heap-symbols:fail:binary=$$BINARY" >&2; \
			echo "no-heap-symbols: forbidden allocator symbol found in binary" >&2; \
			exit 1; \
		fi; \
	done
	@echo "no-heap-symbols:ok"

no-heap:
	+@python3 scripts/run-no-heap.py --jobs "$(VALIDATION_JOBS)" --make "$(MAKE)" --build-jobs "$(BUILD_JOBS)"

no-heap-build:
	@$(CMAKE) -S . -B $(BUILD_DIR) > /dev/null
	@$(CMAKE) --build $(BUILD_DIR) --target cljonic_no_heap_probe cljonic_single_header_no_heap_probe --parallel $(BUILD_JOBS) > /dev/null

no-heap-runtime:
	@$(MAKE) --no-print-directory -s no-heap-symbols
	@$(BUILD_DIR)/cljonic_no_heap_probe
	@$(BUILD_DIR)/cljonic_single_header_no_heap_probe

traceability-spec-to-code-update-snapshot:
	@mkdir -p $(TRACEABILITY_DIR)
	@$(MAKE) --no-print-directory -s _traceability-obligation-ids-current
	@cp $(TRACEABILITY_IDS_CURRENT) $(TRACEABILITY_SNAPSHOT)
	@echo "traceability-spec-to-code-update-snapshot:ok"

_traceability-obligation-ids-current:
	@command -v allium > /dev/null 2>&1 || (echo "missing required tool: allium" >&2; exit 1)
	@command -v rg > /dev/null 2>&1 || (echo "missing required tool: rg" >&2; exit 1)
	@mkdir -p $(BUILD_DIR)
	@spec_files=$$(find specs -type f -name '*.allium' | sort); \
	if [ -z "$$spec_files" ]; then \
		echo "traceability: no .allium files under specs/" >&2; \
		exit 1; \
	fi; \
	for f in $$spec_files; do \
		if grep -q '^-- lifecycle: deferred$$' "$$f"; then continue; fi; \
		allium plan "$$f"; \
	done | \
		rg -No '"id":\s*"([^"]+)"' | \
		sed -E 's/.*"id":\s*"([^"]+)"/\1/' | \
		sort -u > $(TRACEABILITY_IDS_CURRENT)

_traceability-test-ids-current:
	@command -v perl > /dev/null 2>&1 || (echo "missing required tool: perl" >&2; exit 1)
	@mkdir -p $(BUILD_DIR)
	@find tests -type f \( -name '*.cpp' -o -name '*.cc' \) -print0 | \
		xargs -0 -r cat | \
		sed -E '/^[[:space:]]*#define[[:space:]]+TRACE_ID\(/d' | \
		perl -0777 -ne 'while(/TRACE_ID\((.*?)\);/sg){@s=($$1 =~ /"([^"]*)"/g); $$text=join("", @s); while($$text =~ /((?:entity-fields\.[A-Za-z0-9_]+|invariant\.[A-Za-z0-9_]+\.[A-Za-z0-9_]+))(?=(?:entity-fields|invariant)|$$)/g){print "$$1\n";}}' | \
		sort -u > $(TRACEABILITY_TEST_IDS_CURRENT)

traceability-spec-to-code:
	@test -f $(TRACEABILITY_SNAPSHOT) || (echo "missing snapshot: $(TRACEABILITY_SNAPSHOT). Run 'make traceability-spec-to-code-update-snapshot'." >&2; exit 1)
	@allium check specs > /dev/null
	@allium analyse specs > /dev/null
	@$(MAKE) --no-print-directory -s _traceability-obligation-ids-current
	@diff -u $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_IDS_CURRENT) > /dev/null || \
		(echo "traceability-spec-to-code: snapshot drift detected. Run 'make traceability-spec-to-code-update-snapshot'." >&2; diff -u $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_IDS_CURRENT) >&2; exit 1)
	@$(MAKE) --no-print-directory -s _traceability-test-ids-current
	@if [ ! -s $(TRACEABILITY_TEST_IDS_CURRENT) ]; then \
		echo "traceability-spec-to-code: no TRACE_ID references found in tests" >&2; \
		exit 1; \
	fi
	@if comm -23 $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_TEST_IDS_CURRENT) | grep -q .; then \
		echo "traceability-spec-to-code: test TRACE_ID coverage does not match snapshot obligations" >&2; \
		comm -23 $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_TEST_IDS_CURRENT) >&2; \
		exit 1; \
	fi
	@for f in $$(find tests -type f \( -name '*.cpp' -o -name '*.cc' \) | sort); do \
		awk 'BEGIN { RS = "TEST_CASE\\("; ORS = "" } \
		NR > 1 { block = "TEST_CASE(" $$0; \
		if (block ~ /TRACE_ID[[:space:]]*\(/) { \
			if (block !~ /CHECK[[:alnum:]_]*[[:space:]]*\(/ && block !~ /REQUIRE[[:alnum:]_]*[[:space:]]*\(/) { \
				print "traceability-spec-to-code: traced block missing assertion in " FILENAME "\\n" > "/dev/stderr"; \
				exit 1; \
			} \
		} \
		}' "$$f" || exit 1; \
	done
	@echo "traceability-spec-to-code:ok"

traceability-category-report:
	@command -v perl > /dev/null 2>&1 || { echo "traceability-category-report:status=skip:reason=missing_perl"; exit 0; }
	@test -f $(TRACEABILITY_SNAPSHOT) || { echo "traceability-category-report:status=skip:reason=missing_snapshot:path=$(TRACEABILITY_SNAPSHOT)"; exit 0; }
	@$(MAKE) --no-print-directory -s _traceability-test-ids-current
	@if [ ! -s $(TRACEABILITY_TEST_IDS_CURRENT) ]; then \
		echo "traceability-category-report:status=warn:reason=no_trace_ids_in_tests"; \
		exit 0; \
	fi
	@awk -F'.' '{print $$1}' $(TRACEABILITY_SNAPSHOT) | sort | uniq -c | awk '{printf "traceability-category-report:category=%s:snapshot=%s\n", $$2, $$1}'
	@awk -F'.' '{print $$1}' $(TRACEABILITY_TEST_IDS_CURRENT) | sort | uniq -c | awk '{printf "traceability-category-report:category=%s:tests=%s\n", $$2, $$1}'
	@comm -23 $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_TEST_IDS_CURRENT) | \
		awk -F'.' '{c[$$1]++} END {for (k in c) printf "traceability-category-report:category=%s:missing=%s\n", k, c[k]}' | sort
	@comm -13 $(TRACEABILITY_SNAPSHOT) $(TRACEABILITY_TEST_IDS_CURRENT) | \
		awk -F'.' '{c[$$1]++} END {for (k in c) printf "traceability-category-report:category=%s:extra=%s\n", k, c[k]}' | sort
	@echo "traceability-category-report:status=ok"

upsert-fast:
	@$(MAKE) --no-print-directory -s lint LINT_FILE=$(UPSERT_FAST_FILE)
	@$(MAKE) --no-print-directory -s complexity-cli COMPLEXITY_PATH=$(UPSERT_FAST_COMPLEXITY_PATH)
	@echo "upsert-fast:ok:file=$(UPSERT_FAST_FILE)"

upsert-gate:
	@$(MAKE) --no-print-directory -s implicit-conversion-compile-fail
	@$(MAKE) --no-print-directory -s requirements-structure
	@$(MAKE) --no-print-directory -s vocabulary-structure
	@$(MAKE) --no-print-directory -s audit-scripts
	@$(MAKE) --no-print-directory -s lint
	@$(MAKE) --no-print-directory -s complexity-cli
	@$(MAKE) --no-print-directory -s range-compile-fail
	@$(MAKE) --no-print-directory -s variant-compile-fail
	@$(MAKE) --no-print-directory -s compare-compile-fail
	@$(MAKE) --no-print-directory -s equal-compile-fail
	@$(MAKE) --no-print-directory -s not-equal-compile-fail
	@$(MAKE) --no-print-directory -s map-compile-fail
	@$(MAKE) --no-print-directory -s assoc-compile-fail
	@$(MAKE) --no-print-directory -s can-assoc-compile-fail
	@$(MAKE) --no-print-directory -s primitive-compile-fail
	@$(MAKE) --no-print-directory -s can-conj-compile-fail
	@$(MAKE) --no-print-directory -s conj-compile-fail
	@$(MAKE) --no-print-directory -s character-is-valid-compile-fail
	@$(MAKE) --no-print-directory -s source-construction-compile-fail
	@$(MAKE) --no-print-directory -s producer-compile-fail
	@$(MAKE) --no-print-directory -s vector-factory-compile-fail
	@$(MAKE) --no-print-directory -s hash-map-factory-compile-fail
	@$(MAKE) --no-print-directory -s hash-set-factory-compile-fail
	@$(MAKE) --no-print-directory -s queue-factory-compile-fail
	@$(MAKE) --no-print-directory -s string-factory-compile-fail
	@$(MAKE) --no-print-directory -s ctad-compile-fail
	@$(MAKE) --no-print-directory -s header-guards
	@$(MAKE) --no-print-directory -s diagnostic-coverage
	@$(MAKE) --no-print-directory -s diagnostic-message-labels
	@$(MAKE) --no-print-directory -s sanitizer-cli
	@$(MAKE) --no-print-directory -s coverage-cli COVERAGE_FILE=$(UPSERT_COVERAGE_FILE)

upsert-gate-fast:
	@$(MAKE) --no-print-directory -s requirements-structure
	@$(MAKE) --no-print-directory -s vocabulary-structure
	@$(MAKE) --no-print-directory -s audit-scripts
	@$(MAKE) --no-print-directory -s lint
	@$(MAKE) --no-print-directory -s complexity-cli
	@$(MAKE) --no-print-directory -s diagnostic-coverage
	@$(MAKE) --no-print-directory -s diagnostic-message-labels
	@$(MAKE) --no-print-directory -s traceability-spec-to-code
	@$(MAKE) --no-print-directory -s no-heap
	@echo "upsert-gate-fast:ok"

upsert-gate-strict:
	@$(MAKE) --no-print-directory -s upsert-gate
	@$(MAKE) --no-print-directory -s traceability-spec-to-code
	@$(MAKE) --no-print-directory -s no-heap

validate:
	@$(MAKE) --no-print-directory -s implicit-conversion-compile-fail
	@$(MAKE) --no-print-directory -s requirements-structure
	@$(MAKE) --no-print-directory -s vocabulary-structure
	@$(MAKE) --no-print-directory -s audit-scripts
	@$(MAKE) --no-print-directory -s format
	@$(MAKE) --no-print-directory -s lint
	@$(MAKE) --no-print-directory -s complexity-cli
	@$(MAKE) --no-print-directory -s range-compile-fail
	@$(MAKE) --no-print-directory -s variant-compile-fail
	@$(MAKE) --no-print-directory -s compare-compile-fail
	@$(MAKE) --no-print-directory -s equal-compile-fail
	@$(MAKE) --no-print-directory -s not-equal-compile-fail
	@$(MAKE) --no-print-directory -s map-compile-fail
	@$(MAKE) --no-print-directory -s assoc-compile-fail
	@$(MAKE) --no-print-directory -s can-assoc-compile-fail
	@$(MAKE) --no-print-directory -s primitive-compile-fail
	@$(MAKE) --no-print-directory -s can-conj-compile-fail
	@$(MAKE) --no-print-directory -s conj-compile-fail
	@$(MAKE) --no-print-directory -s character-is-valid-compile-fail
	@$(MAKE) --no-print-directory -s source-construction-compile-fail
	@$(MAKE) --no-print-directory -s producer-compile-fail
	@$(MAKE) --no-print-directory -s vector-factory-compile-fail
	@$(MAKE) --no-print-directory -s hash-map-factory-compile-fail
	@$(MAKE) --no-print-directory -s hash-set-factory-compile-fail
	@$(MAKE) --no-print-directory -s queue-factory-compile-fail
	@$(MAKE) --no-print-directory -s string-factory-compile-fail
	@$(MAKE) --no-print-directory -s ctad-compile-fail
	@$(MAKE) --no-print-directory -s header-guards
	@$(MAKE) --no-print-directory -s diagnostic-coverage
	@$(MAKE) --no-print-directory -s diagnostic-message-labels
	@$(MAKE) --no-print-directory -s sanitizer-cli
	@$(MAKE) --no-print-directory -s coverage-cli
	@$(MAKE) --no-print-directory -s traceability-spec-to-code
	@$(MAKE) --no-print-directory -s no-heap
	@echo "validate:ok"

_git-preflight:
	@PYTHONPATH=scripts python3 -c 'import sys; from validation_commands import positive_jobs; positive_jobs(sys.argv[1])' "$(VALIDATION_JOBS)"
	@$(MAKE) --no-print-directory -s -j"$(VALIDATION_JOBS)" requirements-structure vocabulary-structure audit-scripts compile-fail-registry

_git-prepare: _git-preflight
	@$(MAKE) --no-print-directory -s -j1 format
	@$(MAKE) --no-print-directory -s -j1 cljonic

GIT_QUIET ?= 1

_git-checks: _git-prepare
	+@python3 scripts/run-compile-fail.py $(if $(filter 1,$(GIT_QUIET)),--quiet,) --jobs "$(VALIDATION_JOBS)" --make "$(MAKE)" --targets $(COMPILE_FAIL_TARGETS) --checks $(GIT_INDEPENDENT_CHECKS)

_git-resource-checks: _git-checks
	+@python3 scripts/run-git-resource-checks.py --jobs "$(VALIDATION_JOBS)" --make "$(MAKE)"

_git-probe: _git-resource-checks
	@$(MAKE) --no-print-directory -s -j1 cljonic-test

git: _git-probe
	@echo "git:ok"

docs:
	@command -v doxygen > /dev/null 2>&1 || (echo "missing required tool: doxygen" >&2; exit 1)
	@rm -rf docs/
	@cd doc && doxygen Doxyfile > /dev/null
	@echo "docs:ok"

clean:
	@for directory in "$(BUILD_DIR)" "$(COVERAGE_BUILD_DIR)" "$(SANITIZER_BUILD_DIR)" build-missing-vector; do \
		if [ -f "$$directory/CMakeCache.txt" ]; then \
			$(CMAKE) --build "$$directory" --target clean || exit $$?; \
		fi; \
	done
	@$(MAKE) --no-print-directory cljonic

distclean:
	rm -rf "$(BUILD_DIR)" "$(COVERAGE_BUILD_DIR)" "$(SANITIZER_BUILD_DIR)" build-missing-vector