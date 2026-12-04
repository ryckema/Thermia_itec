# Universal 1.1.0 Experimental — validation

**SOURCE / STRUCTURAL CHECKS — PREPARED / NOT RUN.** The 1.0.0 validation below is historical and does not qualify this new distribution.

- All 18 ESPHome modules were checked against existing header paths (738 references); only their path prefixes were changed. Model profiles, native UART/DE owners, authentication route, user-write permissions and base YAML modules remain unchanged.
- The replacement ordered page lookup was compared with the original linear lookup for all 65,536 possible 16-bit addresses; all indices match, including the final alarm page. This is a source-level algorithm check, not a target build.
- The five read-only hour-counter descriptors were copied from the published XT/XTR local 1.0 source and appended to the passive and native decoder tables without reordering earlier indices. Existing qualification and cache freshness remain authoritative. New sensors are disabled by default.
- Both dashboards retain six views and receive an availability-filtered OEM hours card and distribution metadata. Existing dashboard content is otherwise unchanged.
- The restricted verifier now reverse-normalizes the ESPHome header paths before checking original module hashes and base digests; checks new overlays separately. Run `python3 validation/verify_public.py` from this source directory with PyYAML installed. The full resolver has not been rerun in the update environment; neither ESPHome configuration validation nor target compilation, live communication, or live HA rendering has been performed for 1.1.0.
- Rollback: use the previous complete distribution at commit `e1c2b3e01026207d199c7056ab7a7c0e7fd59247` with the original local installation instructions. Do not mix headers or packages between revisions.

## Historical 1.0.0 validation

SOURCE / OFFLINE TESTED. All 18 model/profile selections were reconstructed and checked against the public manifest, including dangling references after removal and 36 normal/test-control visibility cases. Passive has no TX pin. Service profile selection is absent and C++ profile 3 is rejected. Host C++ build policy tests passed for profiles 0, 1, 2 (including read-only wire-boundary checks); the actual XTR owner host harness passed for profile 2 after adapting its host-only umbrella include to omit the removed private energy header. ATEC installer test targets are denied. Both dashboard YAMLs parsed; Enhanced JS/Jinja syntax passed, Vanilla uses built-in cards only. The previously published exact recording route was checked against the public Write User 1.1 source.

Not performed: actual ESPHome schema validation/target compilation, flash, physical public native communication or writes, and HA live dashboard rendering. Internal RC1 results are baseline evidence, not public-edition validation. This is not an independent security or licensing audit.

## Model-neutral dashboard update

Default identity only changed to `thermia-itec` / `Thermia iTec`; all 18 canonical merged digests regenerated and `verify_public.py` passes (18/18). Source IDs, firmware modules and C++ engine unchanged. Dashboard YAML parse and Enhanced 24 JS / 61 Jinja template syntax checks passed. Both dashboards checked using simulated catalog availability for the 18 combinations (36 dashboard cases). All six tabs contain cards or a profile notice; Vanilla and the non-XTR Enhanced sections had no empty conditional entity groups in these default-availability scenarios. Existing staged user-setting test controls are exposed only in Write User with Community Test Mode enabled. This is not a live Home Assistant test.
