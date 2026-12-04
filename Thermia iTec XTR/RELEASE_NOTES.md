# iTec XT/XTR local 1.0.0 — release notes

## Highlights
- Single ESPHome source package with XT and XTR model selection and four firmware profiles: Passive, DCM Read Only, Write User and Service. Passive is the default; native reads transmit protocol traffic. User settings require qualified write readiness and deliberate edits; on the verified XTR route readiness can be established automatically after synchronization. Service permission remains separate and off by default. Parameter changes require controller-origin verification.
- Consolidated native session/recovery, current configuration refresh, calendar and extended read-only Service refresh within the qualified model/controller scope.
- Local energy and performance diagnostics, optional advanced energy estimates and OEM table references. Estimated values are not measured energy; OEM table values do not represent measured part-load performance.
- Nine-view Home Assistant dashboard. Energy Detail uses seven native statistics graphs, Performance uses native history graphs and 24-hour trends are retained. The generic entity prefix can be adapted to the local HA registry. Other views still use documented custom card resources. The dashboard is optional and entity IDs must be mapped to the actual HA registry.
- Pending Writes is enabled by default in Write User/Service; it counts queued and active parameter work rather than confirmed writes. XT-only return/system supply temperatures are hidden from XTR; desired system supply and condenser readings remain. Read-only CM930 status sensors use diagnostic entity categories.

## Validation — 4 December 2026
Source ID: `28daefa86f11cb63d34d`. ESPHome: `2026.9.0`.

- TARGET COMPILED: 16 configuration cases and 8 target builds across both models and four profiles. The optional-feature variant was compiled for each model/profile.
- LOCALLY VERIFIED, bounded scope: XTR Service on iTec XTR M 3N / CM930 2.4.2. OTA recovery and current configuration 4/4; calendar 12/12, 396 words; Service read pages 17/17, 303 words; alarm and hot water parameter refresh; selected User and Service writes with exact controller readback; Pending Writes activity and return to zero. In the observed log interval: 1,938 CRC checks, zero discrepancies, zero RX drops, zero parser resyncs.
- Positive local performance feedback for the simplified Energy Detail dashboard design. Generic template needs installation-specific entity mapping; XT rendering and native operation are not locally validated.
- No cold controller startup test on the exact final source; no claim of universal model compatibility or validation of every installer control.

## Upgrade
Use the [installation guide](README.md) and pin `itec-xt-xtr-local-v1.0.0` (public firmware commit `1e05daad6761bb9f7734f1159df78d76c350c9ad`). The new release is a package, not a standalone YAML; preserve the complete `packages/` and `components/` trees. See the [archived standalone versions](archive/) for rollback and the [changelog](CHANGELOG.md) for historical changes. Preserve the existing device identity and registry. Old disabled entities may need to be enabled manually. Keep a known-good previous firmware and settings backup. Service is intended for expert users; permission defaults off. Do not use any protected or recorded authentication material as a substitute for authorization.
