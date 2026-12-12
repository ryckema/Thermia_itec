# XTR S 1N / CM930 2.4.3 — Core 1.9.35-s2 community patch

Status: PREPARED / NOT RUN. SOURCE only; ESPHome target build and community LIVE validation pending.
Base: d564322bfb4eebf3c99dc0746b0a58b54d1868de (public Core 1.9.35 pinned by Thermia_XTR.yaml).
Scope: B0y87 screenshots, 12 December 2026. No native session, UART ownership, physical TX, controller setting, alarm bit definitions or permission change. The existing common XTR alarm map is now admitted for all recognized XTR products. Stable release, main and Eco are untouched.

## Install / rollback

Keep the existing local ESPHome device YAML, identity, network, pins, profile and owner-local secrets. Change its thermia_git_commit to this patch's exact Git commit (or the branch name experimental/xtr-s-243-patch1 temporarily; exact commit is preferred). Set these substitutions in that same device YAML:

```yaml
  show_energy_advanced: true
  xtr_s_243_heating_fallback: true
```

Remove the obsolete `xtr_s_243_current_multiplier` substitution if upgrading from s1. Compressor current scaling is automatic from the observed controller product, using the existing OEM phase rule: 1N codes 21/22/24/26 use raw × 0.2 A; 3N codes 23/25/27 use raw × 0.1 A, in both 2.4.2 and 2.4.3. The direct native sensor, passive sensor and OEM register decoder share the same model rule. Native XTR current stays unknown until fresh identity is received; no user multiplier or HA helper. Compare against OEM compressor current, not whole-unit mains current. Existing range checks and sentinel rejection stay in place.

Use ESPHome 2026.9.0. Firmware Build should report Core 1.9.35-s2 / xtr-s243-patch2. No NVS erase. Rollback: restore thermia_git_commit to d564322bfb4eebf3c99dc0746b0a58b54d1868de, remove the patch substitution and compile/OTA. Existing ABORT remains available. No new physical TX or setting experiment.

## Changes and acceptance

Heating fallback is opt-in and limited to observed XTR S 1N / 2.4.3. It requires the existing fresh valid production inputs, running compressor, exclusive heating context, fresh direct fan and positive condenser delta >=0.5 K, and direct defrost inactive. It relaxes only the two command-level booleans for telemetry, not for control. Direct defrost takes priority within the scoped observation. If heating context itself disappears, this fallback deliberately does not guess. Confirm one natural defrost followed by at least 10 minutes of heating; compare Heating Active, Operating State, frequency, fan, condenser delta, direct contexts and command 0007/0008. No induced defrost necessary. On unexpected classification disable fallback or roll back.

Alarm mapping is shared across all XTR products (owner-confirmed; the existing OEM modern iTec alarm registry also already shares the rule table). The alarm bitmap, optional installation gates, CRC/page freshness checks, sentinel rejection and unknown-bit handling are unchanged. Native legacy alarm entities and passive per-bit alarm entities now accept XTR 2.4.2/2.4.3 products 21–27. The source diagnostic prints observed firmware and product rather than the old M 3N reference. History still checks existing record geometry.

Energy: enable show_energy_advanced, then set Configuration | Alternate XTR Energy | Product ID = 21 and calibrate Current Coefficient (W/A), Base Power (W), Heating Flow at 75 Percent (L/min), and other mode flow anchors as applicable. Existing zero/unknown assumptions deliberately do not create estimates; the diagnostic now distinguishes a missing product match, coefficient or stale current. Electrical estimate = base + coefficient * compressor amps. Use real electrical watts and OEM compressor current to fit; use known flow, not an arbitrary number. If a 1N current coefficient was calibrated against the formerly halved reading, recalibrate it against the corrected amps. Do not silently reuse the old fit. Changing calibration can reset the existing estimated accumulation per baseline behavior. show_energy_metered exposes external-sample entities, not automatic meter readings. Estimated COP additionally requires qualified mode, fresh delta and flow. No made-up defaults or measured COP claims.

Report OEM and HA current comparison and whether Heating stays active across the natural cycle. If not, report the relevant direct state/context/command values and delta. The physical heat pump safeguards are unchanged.


## Patch 2 evidence / status

Owner confirmed a common XTR alarm map and phase-dependent compressor current. The pre-existing OEM decoder independently lists 1N XTR products 21, 22, 24 and 26 among doubled codes, and leaves 3N 23, 25 and 27 unchanged. No new alarm bits or protocol operations are introduced. Patch 1 is superseded by this source candidate; live heating fallback remains unverified. Experiment status: PREPARED / NOT RUN for patch 2.
