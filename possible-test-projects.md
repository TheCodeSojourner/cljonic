# Benchmark Specification: Evaluating `cljonic` in Non-Critical Embedded C++ Layers

## Objective & Context
Evaluate the viability of **`cljonic`** (`https://github.com/TheCodeSojourner/cljonic`) for **non-critical, supervisory, and application-logic layers** in resource-constrained embedded C++ systems (explicitly excluding hard real-time ISRs, high-rate DSP loops, and low-level hardware drivers).

The goal is to re-engineer specific supervisory modules from five open-source C++ projects into `cljonic`, validate behavioral parity using existing host simulators and unit test suites, and benchmark target binary footprint, stack/RAM usage, and soft-deadline latency.

---

## Candidate Benchmark Projects

### 1. Weigh Scale Indicator (Supervisory & UI Layer)
* **Target Repositories:** `sparkfun/OpenScale` (or `b-a-t-t-l-e/esp32-ble-scale`)
* **Target MCU / Constraints:** ATmega328P (32 KB Flash, 2 KB RAM) or ESP32 / Cortex-M0+
* **Scope to Re-Engineer in `cljonic` (Non-Critical):**
  * Serial/BLE command interpreter and menu parser (tare, calibration factor, unit switching `g`/`kg`/`lbs`/`oz`, threshold configuration).
  * High-level operational state machines (e.g., auto-tare, cup placement, pouring/flow detection, stable-weight detection, shot/session timer).
  * Telemetry and display output formatting (CSV/JSON packets, LCD/OLED view buffers).
  * *Exclude:* HX711 bit-banging and raw ADC filtering.
* **Host Simulation & Testing Harness:** Catch2 or GoogleTest harness running on x86_64/ARM64 driven by scripted command inputs and simulated/recorded filtered weight curves.

### 2. EV Charger / Energy Management Controller
* **Target Repositories:** `OpenEVSE/ESP32_WiFi_V4.x` (or `OpenEVSE/open_evse`)
* **Target MCU / Constraints:** ESP32 / AVR
* **Scope to Re-Engineer in `cljonic` (Non-Critical):**
  * Charging session state machine and safety rule evaluation (J1772 high-level state transitions, scheduled charging windows, RFID allow-list checks).
  * Solar-divert surplus calculation and current-allocation logic.
  * OCPP/MQTT JSON telemetry construction and status view models.
  * *Exclude:* Pilot-signal PWM generation and CT current-sense ADC sampling.
* **Host Simulation & Testing Harness:** Native host test build replaying 24-hour solar generation profiles and vehicle plug/unplug event traces.

### 3. Spacecraft Command & Data Handling (C&DH)
* **Target Repositories:** `nasa/fprime` (NASA JPL F´)
* **Target MCU / Constraints:** Flight-grade embedded targets (zero heap allocation post-init)
* **Scope to Re-Engineer in `cljonic` (Non-Critical):**
  * Core `Svc` supervisory components: `CmdDispatcher` (command routing/validation), `TlmPacketizer` (telemetry grouping/formatting), `PrmDb` (parameter database), or `ActiveLogger` (event filtering/serialization).
  * *Exclude:* Hard real-time guidance, navigation, and attitude control loops.
* **Host Simulation & Testing Harness:** Native Linux/macOS build with F´ Ground Data System (GDS) simulator and upstream GoogleTest suites (`fprime-util check`).

### 4. Smartwatch / Wearable Operating System
* **Target Repositories:** `InfiniTimeOrg/InfiniTime` (PineTime)
* **Target MCU / Constraints:** Nordic nRF52832 (512 KB Flash, 64 KB RAM, FreeRTOS)
* **Scope to Re-Engineer in `cljonic` (Non-Critical):**
  * Application controllers and bounded data managers: `NotificationManager`, `AlarmController`, `WeatherService`, and `HeartRateController` history aggregation.
  * UI view-model state transformations.
  * *Exclude:* NimBLE Bluetooth stack and SPI DMA display drivers.
* **Host Simulation & Testing Harness:** Official desktop simulator (`InfiniSim` via LVGL + SDL2) and Catch2 unit test suite.

### 5. 3D Printer UI & Cloud Telemetry Layer
* **Target Repositories:** `prusa3d/Prusa-Firmware-Buddy`
* **Target MCU / Constraints:** STM32F4 / STM32H7 (FreeRTOS)
* **Scope to Re-Engineer in `cljonic` (Non-Critical):**
  * USB G-code file browser filtering/sorting pipelines.
  * Printer status aggregation and Prusa Connect network telemetry serialization.
  * GUI state synchronization (`marlin_client` / `gui` view-model layer).
  * *Exclude:* Stepper pulse generation ISR and look-ahead motion planner.
* **Host Simulation & Testing Harness:** Native host Catch2 unit tests and Renode board emulation.

---

## Evaluation & Benchmarking Criteria
When building and comparing the `cljonic` re-implementations against the imperative C++ baselines, measure:
1. **Flash (`.text`) Footprint:** Total binary size and template instantiation scaling (`arm-none-eabi-size -A` / `avr-size` under `-Os` and `-O2`).
2. **Static RAM (`.bss`/`.data`) & Peak Stack Depth:** High-water mark verification to ensure immutable collection transformations fit within constrained RTOS task stacks (e.g., 1 KB–2 KB).
3. **Soft-Deadline Latency / Jitter:** Cycle count or wall-clock execution time on host/Renode/DWT to confirm compliance with soft UI/protocol deadlines (e.g., <10 ms frame budget) without starving real-time tasks.
4. **Code Clarity & Safety:** Reduction in lines of code (LOC), cyclomatic complexity, mutable state bugs, and off-by-one/buffer-overflow vectors.

---

## Instructions for AI Scaffolding
When I ask you to create a starting place for one or more of these projects, generate:
1. A self-contained, host-compilable C++ project skeleton (CMake + Catch2/GoogleTest) isolating the chosen supervisory module.
2. A clean boundary/interface mocking the underlying real-time hardware/driver layer so tests run natively on a desktop machine.
3. Both the baseline imperative C++ reference implementation and the idiomatic `cljonic` equivalent side-by-side, wired into an initial test suite and ready for cross-compilation size/stack benchmarking.