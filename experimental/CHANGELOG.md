# CM930 Universal development history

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
