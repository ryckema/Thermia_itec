# CM930 Universal development history

## 1.1.0 Experimental — full target build matrix (2026-12-04)

- **TARGET COMPILED — 18/18**. All six model families and all three public profiles (Passive, DCM Read Only, Write User) passed actual ESPHome 2026.9.0 configuration validation and ESP32-S3 target compilation using pinned source `3a5f6145eac7cf3594624503fb1889cbd50636ac`.
- Evidence: [XTR Passive](https://github.com/ryckema/Thermia_itec/actions/runs/47322789661) plus [remaining 17 configurations](https://github.com/ryckema/Thermia_itec/actions/runs/47323567529); offline verifier also passed 18/18. Build-validation milestone: **COMPLETE / POSITIVE**.
- Physical testing of Universal 1.1.0: **PREPARED / NOT RUN**. Compilation is not evidence of live controller compatibility, session acceptance or semantic writes.
- Documentation only; the firmware source, pin, protocol permissions and production releases remain unchanged.

## 1.1.0 Experimental — first target compilation (2026-12-04)

- **TARGET COMPILED — XTR Passive only**, ESPHome 2026.9.0 / ESP32-S3, source `3a5f6145eac7cf3594624503fb1889cbd50636ac`. [CI run](https://github.com/ryckema/Thermia_itec/actions/runs/47322789661) succeeded in configuration validation and compilation. RAM 35.1% (120,019 / 341,760 bytes); flash 10.1% (821,922 / 8,126,464 bytes).
- Remaining 17 model/profile target builds initiated in a separate [CI matrix](https://github.com/ryckema/Thermia_itec/actions/runs/47323567529); no pass claims until individual jobs finish. Offline resolver remains 18/18 PASS. No flashing or live bus verification.
- Documentation only; the pinned firmware source is unchanged.

## 1.1.0 Experimental — Passive package fix (2026-12-04)

- Removed the empty `globals` module from all six Passive profiles after actual ESPHome configuration validation identified a required-type error. No protocol, entity, pin or write permission changes.
- Restricted verifier re-run: 18/18 combinations passed; original canonical profile digests reconstructed with the historical empty list only in the verification code.
- Actual XTR Passive pinned Git-package configuration: PASS, ESPHome 2026.9.0. [CI run](https://github.com/ryckema/Thermia_itec/actions/runs/47322789661). Target build and live operation pending.
- Updated source pin: `3a5f6145eac7cf3594624503fb1889cbd50636ac`.

## 1.1.0 Experimental — 2026-12-04

**SOURCE / STRUCTURAL CHECKS — PREPARED / NOT RUN.**

- Single-download `Thermia.yaml` with a pinned GitHub package. All 18 ESPHome modules use source-relative C++ header paths; the existing six model families and three profiles remain.
- Five optional read-only OEM operating-hour counters, using the existing cache and qualified decoder: cooling, auxiliary stages 1–3 and external heater. Both dashboards include availability-filtered rows; the entity catalog has been extended for all 18 combinations.
- Read-only publication null-buffer guard and optimized ordered page lookup ported from the current XT/XTR release. The lookup preserves all 43 original sequence indices; source-level equivalence checked for all 65,536 possible addresses.
- New distribution metadata identifies 1.1.0 independently of the original 1.0.0 profile IDs. Pinned source commit: `4e66e80030b651e533f97cee9bf950c7adc0301c`.
- Existing authentication, UART/DE ownership, session/refresh logic, native write guards and model qualification are retained. Service remains excluded; private energy/calibration models and other unported XT/XTR changes are excluded.
- Historical 1.0.0 configuration digests remain the baseline; the verifier checks the new overlays separately. Full verifier rerun, ESPHome schema validation/target compilation and live HA verification are pending.

Rollback: [Universal 1.0.0 at the previous commit](https://github.com/ryckema/Thermia_itec/tree/e1c2b3e01026207d199c7056ab7a7c0e7fd59247/experimental).


## 1.0.0 PUBLIC — dashboard and naming update

**SOURCE / OFFLINE TESTED.**

- Model-neutral default device name and Home Assistant entity prefix (`thermia_itec_`). Preserve existing names when upgrading.
- Both dashboards support all six configured model families and all three profiles, with model-aware and availability-filtered rows. Enhanced keeps its XTR visualization; other families use shared native cards and OEM source readings.
- Existing six tabs retained. No additional frontend dependencies. Never-pressed buttons are no longer hidden simply because their state is unknown.
- All 18 merged firmware configurations rechecked with updated name-default digests; both dashboards parsed and simulated against the catalog for all 18 model/profile combinations. No change to firmware engine, module contents, controller qualification or write authorization. Live dashboard validation remains open.

## 1.0.0 PUBLIC — experimental distribution

**SOURCE / OFFLINE TESTED — PREPARED / NOT RUN** for the public edition.

- Universal modular ESPHome configuration with six model selections and three firmware profiles: Passive, DCM Read Only and Write User.
- Stable firmware/model/profile metadata, optional Community Test Mode and calendar details where supported.
- Service profile and installer-write permission excluded; read-only Service refresh retained where qualified.
- Public recording-based session route only; unknown challenges refused.
- Private energy and calibration models excluded.
- Enhanced XTR and Vanilla dashboards with standard tabs and English installation documentation.
- All 18 model/profile combinations passed the restricted offline resolver. Public ESPHome target compilation, physical communication and live HA rendering remain open.

The private RC1 reference build was live on XTR M 3N / CM930 2.4.2 on 1 December 2026. CURRENT 4/4, Service readback 17/17 and controller-confirmed user and selected Service operations were observed. Those results are development-baseline evidence, not PUBLIC-edition validation. XT and other XTR variants are assumed; other model families remain experimental.

## 0.1.0-beta.1 — planned, not published as firmware

### dev012 — beta cleanup
**SOURCE / OFFLINE TESTED — PREPARED / NOT RUN.**

- Build-time model-specific entity visibility and duplicate-sensor defaults.
- Existing entity IDs and names retained for dashboard compatibility.
- Reduced repeated installation-selection status messages and restricted raw diagnostic output.
- Consistent beta candidate build identification.
- No intended changes to the previously verified session engine or native control permissions.

Not target-compiled or live-tested. Existing Home Assistant entity registry settings may override presentation defaults.

### dev011 — automatic session
**TARGET COMPILED / FLASHED / LIVE / LOCALLY VERIFIED** for the XTR M 3N / CM930 2.4.2 retained-session OTA recovery scope. **COMPLETE / POSITIVE**, 27 November 2026.

- Reuses the previously saved installation choice.
- Automatically restores the native session and synchronizes current configuration.
- Restores existing user-control readiness after controller-confirmed current data.
- Automatic alarm and hot-water configuration refresh observed.
- No semantic parameter write tested in this capture; no new controller cold-start or other-model native qualification established.

### dev010 — automatic profile
**COMPLETE / POSITIVE** for XTR installation confirmation and automatic retained-session recovery after ESP reboot.

This history documents private development milestones. It does not imply a public firmware release or compatibility beyond the stated evidence.
