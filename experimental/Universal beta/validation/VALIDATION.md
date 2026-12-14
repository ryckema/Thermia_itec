## 2026-12-14 — Universal 1.2.0 XTR modernization (SOURCE candidate)

**SOURCE / PREPARED / NOT RUN for integrated target compile or LIVE.** The current Universal entry YAML selects a vendored public Core 1.9.35-derived XTR implementation in `xtr_core/` for **XTR** across Passive, DCM Read Only, Write User and Service. For iTec, Eco, Split, XT and ATEC the original packages, model selector and owner remain untouched. Only one selected profile, UART/DE owner and native RX parser is instantiated per build. The modern route adds XTR Service, OEM native onboarding, alarm/status/energy and optional Thermal AI overlays. No private 1.10.x firmware or secrets have been published.

The XTR native provider is conditional: all four owner-local numeric key substitutions supplied → existing Core 1.9.35 calculated approval; none supplied → the previously published exact 29-byte challenge/21-byte response replay; any incomplete keyset → both methods disabled. The original controller qualification, source-bound session and ABORT protections are retained. Automatic RX-only on failure is existing behavior, **not** a new repeat/fallback TX policy. A transport ACK alone does not prove semantic acceptance.

**Validation:** source identity of unchanged XTR 1.9.35 package and component Git trees was reproduced before porting. Modern XTR normalized root source ID computed from actual staged Git package/component trees: `18d43faf715decf94d02`. Source graph/directory, model scope, profile references and key fallback assertions are supplied in `validation/verify_public.py`. The previous **18/18 TARGET COMPILED** evidence refers to Universal 1.1.0 ONLY; no new XTR Service or modern XTR target compilation, flashing or live acceptance is claimed. Rollback to exact prior Universal branch commit `ed4ffed8b52512a23e65452420082274d416b87a` or the previously locally verified private XTR firmware.

## 2026-12-14 — XTR native authentication selection (Universal 1.1.1 auth candidate)

**SOURCE / PREPARED / NOT RUN for target and live.** XTR DCM Read Only and Write User profiles now have a keyed response when all four owner-local numeric DCM substitutions are supplied; without keys they retain the exact already-public 29-byte challenge/21-byte response path. Partial keys reject the challenge without fallback. Unrecognized challenge and unconfirmed native session remain RX/listen with existing STOP/ABORT and physical TX guards; no static replay on failed keyed login. The four missing substitutions default to 0u; no `!secret` is referenced unless the owner explicitly adds all four to their own wrapper YAML. One existing UART owner and retained model profiles; no additional TX scheduler, write grant or controller edit.

The 18/18 target-compilation results below concern **the prior 1.1.0 source only**. The updated validator reconstructs those historical canonical digests separately from the changed XTR modules and adds source-level dual-auth checks. **A complete current ESPHome compile and a bounded XTR live qualification remain required.** No new-controller TX is authorized by this source preparation. Rollback: original main 1.1.0 before applying this candidate branch.

# Universal 1.1.0 Experimental — validation

**SOURCE / OFFLINE TESTED / TARGET COMPILED (18/18).** The 1.0.0 validation below is historical; the following 1.1.0 CI evidence is separate.

## 2026-12-04 — actual ESPHome configuration validation

- Initial CI: [run 47322534746](https://github.com/ryckema/Thermia_itec/actions/runs/47322534746), restricted verifier 18/18 PASS; actual XTR Passive configuration failed because an empty `globals` component became an invalid entry during remote package merge.
- Fix: remove the empty globals module and its six Passive references. Preserve the historical digest reconstruction separately from the real ESPHome configuration.
- Fixed source `3a5f6145eac7cf3594624503fb1889cbd50636ac`: [run 47322789661](https://github.com/ryckema/Thermia_itec/actions/runs/47322789661), restricted verifier 18/18 PASS and actual pinned Git-package `esphome config` XTR Passive PASS. Target compilation completed successfully: RAM 120,019 / 341,760 bytes (35.1%), flash 821,922 / 8,126,464 bytes (10.1%). **TARGET COMPILED for XTR Passive only.** No flashing or physical bus operation.

- The other 17 target builds were initiated on the validation branch against the same source pin: [CI matrix](https://github.com/ryckema/Thermia_itec/actions/runs/47323567529). All 17 jobs completed successfully: actual ESPHome configuration validation and ESP32-S3 target compilation PASS for each job. Together with XTR Passive, this closes the build-validation milestone **COMPLETE / POSITIVE (18/18)**. No physical tests were run.

## Initial structural checks

- All 18 ESPHome modules were checked against existing header paths (738 references); only their path prefixes were changed. Model profiles, native UART/DE owners, authentication route, user-write permissions and base YAML modules remain unchanged.
- The replacement ordered page lookup was compared with the original linear lookup for all 65,536 possible 16-bit addresses; all indices match, including the final alarm page. This is a source-level algorithm check, not a target build.
- The five read-only hour-counter descriptors were copied from the published XT/XTR local 1.0 source and appended to the passive and native decoder tables without reordering earlier indices. Existing qualification and cache freshness remain authoritative. New sensors are disabled by default.
- Both dashboards retain six views and receive an availability-filtered OEM hours card and distribution metadata. Existing dashboard content is otherwise unchanged.
- The restricted verifier now reverse-normalizes the ESPHome header paths before checking original module hashes and base digests; checks new overlays separately. Run `python3 validation/verify_public.py` from this source directory with PyYAML installed. The initial update did not rerun the resolver; see the new CI results above. All 18 target builds are established above; live communication and live HA rendering are not yet established.
- Rollback: use the previous complete distribution at commit `e1c2b3e01026207d199c7056ab7a7c0e7fd59247` with the original local installation instructions. Do not mix headers or packages between revisions.

## Historical 1.0.0 validation

SOURCE / OFFLINE TESTED. All 18 model/profile selections were reconstructed and checked against the public manifest, including dangling references after removal and 36 normal/test-control visibility cases. Passive has no TX pin. Service profile selection is absent and C++ profile 3 is rejected. Host C++ build policy tests passed for profiles 0, 1, 2 (including read-only wire-boundary checks); the actual XTR owner host harness passed for profile 2 after adapting its host-only umbrella include to omit the removed private energy header. ATEC installer test targets are denied. Both dashboard YAMLs parsed; Enhanced JS/Jinja syntax passed, Vanilla uses built-in cards only. The previously published exact recording route was checked against the public Write User 1.1 source.

Not performed: actual ESPHome schema validation/target compilation, flash, physical public native communication or writes, and HA live dashboard rendering. Internal RC1 results are baseline evidence, not public-edition validation. This is not an independent security or licensing audit.

## Model-neutral dashboard update

Default identity only changed to `thermia-itec` / `Thermia iTec`; all 18 canonical merged digests regenerated and `verify_public.py` passes (18/18). Source IDs, firmware modules and C++ engine unchanged. Dashboard YAML parse and Enhanced 24 JS / 61 Jinja template syntax checks passed. Both dashboards checked using simulated catalog availability for the 18 combinations (36 dashboard cases). All six tabs contain cards or a profile notice; Vanilla and the non-XTR Enhanced sections had no empty conditional entity groups in these default-availability scenarios. Existing staged user-setting test controls are exposed only in Write User with Community Test Mode enabled. This is not a live Home Assistant test.
