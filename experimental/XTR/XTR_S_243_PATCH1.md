# XTR S 1N / CM930 2.4.3 — Core 1.9.35-s1 community patch

Status: PREPARED / NOT RUN. SOURCE only; ESPHome target build and community LIVE validation pending.
Base: d564322bfb4eebf3c99dc0746b0a58b54d1868de (public Core 1.9.35 pinned by Thermia_XTR.yaml).
Scope: B0y87 screenshots, 12 December 2026. No native session, UART ownership, physical TX, controller setting, alarm bitmap or permission change. Stable release, main and Eco are untouched.

## Install / rollback

Keep the existing local ESPHome device YAML, identity, network, pins, profile and owner-local secrets. Change its thermia_git_commit to this patch's exact Git commit (or the branch name experimental/xtr-s-243-patch1 temporarily; exact commit is preferred). Set these substitutions in that same device YAML:

```yaml
  show_energy_advanced: true
  xtr_s_243_heating_fallback: true
  xtr_s_243_current_multiplier: 1.0
```

If the **OEM INFO outdoor unit compressor current** and HA current, at the same instant, show a consistent exact factor of two, change multiplier to 2.0 and compile/OTA. Do not compare inverter/comp current against whole-unit mains current. The multiplier is only applied after fresh observed identity 243/21, not the selected profile. Default 1.0 leaves the original conversion unchanged. Raw invalid values remain outside the existing validity bound.

Use ESPHome 2026.9.0. Firmware Build should report Core 1.9.35-s1 / xtr-s243-patch1. No NVS erase. Rollback: restore thermia_git_commit to d564322bfb4eebf3c99dc0746b0a58b54d1868de, remove the two patch substitutions and compile/OTA. Existing ABORT remains available. No new physical TX or setting experiment.

## Changes and acceptance

Heating fallback is opt-in and limited to observed XTR S 1N / 2.4.3. It requires the existing fresh valid production inputs, running compressor, exclusive heating context, fresh direct fan and positive condenser delta >=0.5 K, and direct defrost inactive. It relaxes only the two command-level booleans for telemetry, not for control. Direct defrost takes priority within the scoped observation. If heating context itself disappears, this fallback deliberately does not guess. Confirm one natural defrost followed by at least 10 minutes of heating; compare Heating Active, Operating State, frequency, fan, condenser delta, direct contexts and command 0007/0008. No induced defrost necessary. On unexpected classification disable fallback or roll back.

Alarm diagnostics now explain the reference map restriction. Raw alarms on this model are not newly decoded. No unsupported bitmapping is enabled.

Energy: enable show_energy_advanced, then set Configuration | Alternate XTR Energy | Product ID = 21 and calibrate Current Coefficient (W/A), Base Power (W), Heating Flow at 75 Percent (L/min), and other mode flow anchors as applicable. Existing zero/unknown assumptions deliberately do not create estimates; the diagnostic now distinguishes a missing product match, coefficient or stale current. Electrical estimate = base + coefficient * compressor amps. Use real electrical watts and OEM compressor current to fit; use known flow, not an arbitrary number. Changing calibration can reset the existing estimated accumulation per baseline behavior. show_energy_metered exposes external-sample entities, not automatic meter readings. Estimated COP additionally requires qualified mode, fresh delta and flow. No made-up defaults or measured COP claims.

Report OEM and HA current comparison and whether Heating stays active across the natural cycle. If not, report the relevant direct state/context/command values and delta. The physical heat pump safeguards are unchanged.
