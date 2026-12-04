## iTec XT/XTR local 1.0.0 — 2026-12-04

This release represents a major architectural and functional evolution of the Thermia integration, superseding the previous standalone Passive 1.1, DCM Read Only 1.0, Write User 1.1 and Service 1.0 firmware versions.

Rather than maintaining separate firmware implementations, the integration now uses a shared modular C++ architecture, model-specific configuration, selectable firmware profiles, integrated energy estimation and a comprehensive Home Assistant dashboard.

### Unified firmware architecture

- Replaced the large standalone ESPHome YAML implementations with a shared modular C++ firmware core.
- Separated protocol decoding, model identification, native session management, register caching, parameter transactions, energy calculation and Home Assistant publication into dedicated components.
- Introduced compile-time firmware profile selection.
- Consolidated shared functionality across the Passive, DCM Read Only and Write User profiles.
- Retained a separate expert-level Service profile with additional permission requirements.
- Centralized model-specific register mappings, page geometry and controller qualification.
- Preserved the existing single UART/RX/TX/DE ownership and controller-confirmed transaction safeguards.
- Added firmware version, model, profile and source identification diagnostics.

### iTec XT and XTR model support

- Added dedicated firmware configurations for both iTec XT and iTec XTR.
- Extended model identification and model-specific telemetry presentation.
- Included XT 10, 14 and 16 kW single-phase and three-phase controller profiles.
- Added model-aware selection of hydraulic measurements, controller settings and outdoor-unit telemetry.
- Prevented unsupported model-specific measurements from appearing as ordinary entities on the wrong model.
- Separated model selection from observed controller qualification.

XT configurations have passed target compilation. Native operation on XT has not yet been locally verified.

### Expanded Passive monitoring

- Migrated Passive monitoring to the shared C++ receive-only implementation.
- Added observed compressor starts, running time, duty cycle and average operating frequency.
- Added observation coverage, compressor off-time statistics and defrost duration statistics.
- Added circulation pump command monitoring and measured-versus-target supply temperature deviation.
- Added unified operating-state and operating-activity presentation.
- Expanded CM930, installation and outdoor-unit telemetry.
- Retained passive alarm decoding, controller clock observation and source-specific freshness handling.

Passive remains receive-only and does not transmit on the RS485 bus.

### Expanded DCM Read Only functionality

- Migrated DCM Read Only to the shared native communication architecture.
- Expanded read-only controller configuration and Service parameter monitoring.
- Added performance statistics and applicable energy monitoring.
- Improved model-aware controller data presentation and source qualification.
- Consolidated calendar, alarm, clock and parameter refresh handling with the active firmware architecture.
- Added compile-time restrictions against semantic parameter changes.

DCM Read Only requires native protocol communication but does not intentionally modify heat pump settings.

### Native communication and recovery

- Consolidated controller recognition, session establishment, synchronization, refresh and recovery into shared native lifecycle components.
- Centralized register freshness and session-specific transaction metadata.
- Retained automatic recovery after ESP restart and established controller restart handling.
- Preserved qualified automatic refresh of current parameters, calendar data, alarms and extended Service parameters.
- Retained controller-confirmed User parameter changes and separate Service permissions.
- Preserved existing CRC validation, response admission, collision protection, bounded transactions and ABORT controls.
- Disabled retired experimental transport exceptions and private protocol tracing.

Previously established native startup and recovery functionality is retained; not every recovery route has been independently revalidated on this exact release.

### Energy monitoring — new

Introduced integrated energy estimation for the supported active XTR profiles.

- Estimated instantaneous electrical power.
- Estimated water flow.
- Signed thermal power estimation.
- Estimated delivered heating and hot-water energy.
- Estimated extracted cooling and defrost energy.
- Persistent cumulative energy counters.
- Daily, monthly and yearly energy statistics.
- Observation-time and data-coverage tracking.
- Separate electrical consumption estimates for heating, hot water, cooling, defrost, standby and unclassified operation.
- Periodic storage checkpoints and restoration of supported cumulative statistics.

The basic XTR energy model is included in active profiles. Additional advanced analysis can be enabled through `show_energy_advanced`.

Energy values are estimates, not certified electricity or heat-meter measurements.

### Efficiency and OEM performance analysis — new

- Estimated instantaneous heating and hot-water COP.
- Energy-weighted net COP and paired electrical/thermal observation statistics.
- Estimated cooling EER.
- OEM reference thermal power, electrical power and COP.
- Comparison between estimated operating efficiency and manufacturer reference performance.
- Configurable electrical power coefficients and assumed water-flow parameters.
- Estimated performance maps grouped by outdoor temperature, condenser outlet temperature and compressor frequency.
- Theoretical Carnot efficiency reference.

OEM reference calculations use manufacturer table interpolation without claiming measured instantaneous part-load performance.

### Refrigeration and advanced performance diagnostics — new

Added optional XTR diagnostic calculations including:

- R290 saturation temperature under absolute and gauge pressure assumptions.
- Estimated condensing temperature.
- Condenser approach temperature.
- Discharge gas temperature relative to saturation temperature.
- Condensing-to-outdoor-air temperature lift.
- Compressor current relative to operating frequency.
- Compressor frequency-hours.
- Water outlet-to-outdoor temperature lift.

These calculated diagnostics are engineering estimates and depend on source quality and the selected assumptions.

### Electricity price and cost monitoring — new

- Added an ESPHome API action for supplying electricity tariff information.
- Added current tariff and estimated electrical cost rate.
- Added estimated daily, monthly, yearly and cumulative electricity costs.
- Added tariff coverage diagnostics.
- Added advisory tariff-band information.

Price information must be supplied externally. The firmware does not automatically retrieve electricity market prices or automatically change heat pump settings based on price.

### Calendar and controller clock

Retained the functionality developed in the preceding Write User and Service releases within the shared architecture:

- Shared 32-slot calendar editor.
- Weekly and date-range scheduling.
- Native Home Assistant date and time controls.
- Qualified calendar refresh and controller-confirmed changes.
- Controller clock display and manual synchronization.
- Independent RTC refresh.
- Optional automatic clock synchronization, disabled by default.

### Home Assistant improvements

- Introduced more consistent functional entity categories and naming.
- Added model and firmware-profile diagnostics.
- Added configurable visibility for duplicate entities, advanced diagnostics and optional hydraulic measurements.
- Improved separation of normal operating values, OEM source values and experimental diagnostics.
- Corrected diagnostic categories for read-only CM930 status entities.
- Corrected XTR visibility of XT-only return and system supply temperatures.
- Improved the Pending Writes diagnostic to include queued and active User and Service parameter work.
- Retained separate transaction status for calendar and clock operations.

Existing Home Assistant entity IDs may require migration when upgrading from the standalone firmware versions.

### Home Assistant dashboard — new

Introduced a comprehensive nine-view dashboard:

1. Overview
2. Controls
3. Service
4. Schedule
5. Energy
6. Energy Detail
7. Performance
8. Alarms
9. Diagnostics

The dashboard combines live operational monitoring, heat pump settings, calendar management, energy statistics and technical diagnostics.

Energy Detail uses native Home Assistant statistics graphs. Performance uses native history graphs, retaining 24-hour operating trends. The simplified graph architecture reduces reliance on resource-intensive custom charts.

The dashboard is optional and requires adaptation to the actual Home Assistant entity IDs.

### Simplified installation and maintenance

- Introduced a single downloadable `Thermia.yaml` configuration.
- ESPHome automatically retrieves the required YAML packages and C++ components from GitHub.
- Pinned firmware dependencies to release tag `itec-xt-xtr-local-v1.0.0`.
- Grouped implementation files under the `firmware/` directory on the main branch.
- Added a unified installation and migration guide.
- Preserved previous standalone releases in the archive.
- Retained the original release tag and source identity.

### Validation

**Firmware:** 1.0.0  
**Source ID:** `28daefa86f11cb63d34d`  
**ESPHome:** 2026.9.0

- 16 configuration validation cases passed.
- Eight target builds passed across XT, XTR and all four firmware profiles.
- Successful independent compilation of the XTR Passive configuration using only the public GitHub package wrapper and local secrets.
- Successful local XTR Service OTA installation on iTec XTR M 3N / CM930 2.4.2.
- CURRENT synchronization: 4/4.
- Calendar synchronization: 12/12 pages, 396 words.
- Extended Service synchronization: 17/17 pages, 303 words.
- Successful alarm and hot-water parameter refresh.
- Selected controller-confirmed User and Service parameter changes.
- Pending Writes activity followed by return to zero.
- Zero CRC discrepancies, RX drops and parser resynchronizations in the observed 1,938-check validation interval.

### Known limitations

- XT native operation has not yet been locally verified.
- A cold controller restart was not independently repeated on the exact final release source.
- Energy, COP, EER and refrigeration calculations remain estimates.
- Advanced energy functionality is restricted to the supported XTR model scope.
- Dashboard entity mapping is installation-specific.
- Compatibility with every controller revision and every installer-level setting is not claimed.

See the installation guide for configuration, upgrades, supported functionality and rollback instructions.

# Write version
## Write User 1.1 — 2026-11-27

**Firmware:** [`thermia_itec_xtr_write_user_1.1.yaml`](archive/thermia_itec_xtr_write_user_1.1.yaml)

Major feature, reliability and usability update following Write User 1.03 and 1.04. Based on the locally validated Service 1.0 architecture, with installer-level parameter writes removed and the existing User controls retained. Single standalone ESPHome YAML, published as the exact FINAL firmware derived from the locally tested RC06.

### Performance monitoring

Added 11 performance monitoring entities, providing:

- Observed compressor starts today.
- Observed compressor running time today.
- Compressor duty cycle today.
- Mean running compressor frequency today.
- Total observation time today.
- Current compressor off time.
- Last completed compressor off time.
- Direct defrost cycle count since boot.
- Last completed defrost duration.
- Mean completed defrost duration since boot.
- Supply temperature deviation based on paired OEM measured and target temperatures.

Daily statistics follow the local calendar date and exclude unobserved periods. They are calculated from available observations and are not persistent lifetime counters.

### Circulation pump and defrost monitoring

- Added circulation pump command percentage, with separate primary and secondary source diagnostics.
- Added direct outdoor-unit defrost detection, with qualified OEM data as fallback.
- Added source selection and freshness diagnostics.
- Improved defrost cycle and duration tracking.
- Revised the interpretation and presentation of native defrost-related counters. Unconfirmed counter semantics remain explicitly labelled as candidates.
- Pump command percentage is not presented as measured flow or actual pump speed.

### Central operating state

Added a unified `Operation | Operating State` entity for Home Assistant dashboards.

Supported states include Heating, Hot Water, Cooling, Starting, Defrosting, Standby, Alarm and qualified running or compressor-off states.

- Separates actual production from controller operating context.
- Provides an independent operating activity entity without the alarm overlay.
- Includes operating-state source and data-quality diagnostics.
- Reports unknown or incomplete states instead of inferring unsupported activity.
- Does not assume that standby means all auxiliary equipment is switched off.

### Extended read-only Service monitoring

- Extended native Service synchronization to 17 configuration pages and 303 words.
- Added 49 read-only Service register views.
- Expanded automatic parameter refresh through the existing native communication engine.
- Added additional heating, hot-water, cooling, auxiliary-heater, Optimum, sensor-calibration and installation parameters.
- Added outdoor-unit flow detection, four-way valve status, confirmed setpoint and frequency-limitation observations.
- Added Service source, refresh and synchronization diagnostics.
- Unverified register interpretations remain labelled as candidates.
- Installer-level setting changes are not supported by Write User.

### Calendar management

- Extended the shared 32-slot calendar editor.
- Added native Home Assistant start and end time fields.
- Added start and end date fields and weekly/date-range schedule selection.
- Added creation and clearing of calendar records.
- Improved calendar transaction handling, input validation and controller readback.
- Preserved the existing native TX owner and bounded transaction safeguards.
- Clarified EVU or power-limitation calendar labels.

The four legacy hour/minute controls have been replaced by native time entities. Existing dashboards and automations referencing those controls may require updates.

### Native controller clock

Includes the native clock functionality introduced in 1.04:

- Live heat-pump clock display.
- Home Assistant time and controller clock-difference diagnostics.
- Manual clock synchronization.
- Optional automatic daily synchronization.
- Automatic correction only when the time difference exceeds 60 seconds.
- Controller-confirmed readback and bounded correction attempts.
- Independent RTC refresh, even when extended Service parameter refresh is disabled.

Automatic clock correction remains disabled by default.

### Alarm monitoring and fault reporting

- Added an independent passive receive cache for current alarms, alarm history and outdoor-unit fault information.
- Alarm presentation no longer requires a fully established local DCM session when valid controller-origin frames are received.
- Added the outdoor compressor-down indication to the active alarm summary.
- Added outdoor-unit and communication-kit fault presentation.
- Extended alarm-history presentation to ten records where supported by the detected record layout.
- Separated passive alarm availability from active alarm-refresh status.
- Fixed active alarm-refresh completion so that a received page is not considered complete until its physical acknowledgement has been sent.
- Missing, stale or invalid alarm sources remain unknown rather than being reported as alarm-free.

Historical event identifiers are not automatically interpreted as Thermia UI error codes.

Passive reception does not guarantee that the controller exports every alarm page without an active DCM peer.

### Native communication and recovery

- Improved retained-session recovery and INFO synchronization.
- Added bounded INFO synchronization continuation through the existing native communication engine, enabled in the released configuration.
- Improved recovery after ESP restart and incomplete synchronization.
- Improved serialization of native reads, refreshes and user-setting transactions.
- Preserved the existing single UART/RX/TX/DE owner, CRC checks, frame validation, session freshness, collision safeguards and ABORT functionality.
- Retained controller-confirmed User parameter writes.

The additional INFO clear-response recovery branch has not yet been directly observed in a live capture.

### Data quality and Home Assistant improvements

- Improved source-specific freshness handling and invalid-value presentation.
- Improved synchronization of measured and target supply temperatures.
- Separated direct measurements, OEM-reported values and candidate mappings.
- Improved English labels, units, icons and diagnostic categorization.
- Corrected the OEM outdoor-temperature label to Outdoor Average.
- Reduced overlapping and redundant default-visible entities.
- Expanded optional technical diagnostics without unnecessarily cluttering normal Home Assistant dashboards.

### Internal architecture and cleanup

- Rebased Write User on the shared Service 1.0 firmware architecture.
- Removed the dedicated installer-level Service setting-write engine from Write User.
- Retained the read-only Service register views and 17 supported User-write descriptors.
- Removed obsolete state, redundant internal code and unused diagnostic paths.
- Preserved the established native transaction owner and controller readback requirements.
- No private authentication material, dynamic handshake implementation or experimental energy, COP, refrigerant or flow models are included.

### Upgrade and compatibility notes

- The locally validated platform is the Thermia iTec XTR M 3N / Total Compact with CM930 software 2.4.2 and ESP32-S3.
- Several native session and write gates in 1.1 explicitly require CM930 2.4.2. The broader 2.4.0–2.4.3 access policy of Write User 1.03 should not be assumed to carry over.
- Preserve the existing device name and hardware configuration when upgrading.
- Review dashboards and automations referencing renamed or replaced entities.
- Home Assistant may retain previous entity visibility settings.
- Automatic parameter writes and automatic clock correction remain disabled by default.
- Installer-level parameter writes require the separate Service firmware.

### Local validation

The release candidates and final firmware were tested on the local XTR M installation. The following observations are from the release validation sequence and do not imply that every feature was independently retested in the exact FINAL build.

- Native session recovery and CURRENT synchronization: 4/4.
- INFO synchronization: 5/5 on RC06.
- Calendar synchronization: 12/12 pages.
- Service synchronization: 17/17 pages, 303 words.
- Successful active alarm refresh and acknowledgement.
- Passive alarm-related publication before full native session qualification.
- Controller-confirmed heating curve changes from 38 to 39 and back to 38 on RC05.
- Successful cold start confirmed by the owner on RC05.
- Zero CRC disagreements in the observed validation windows.

Remaining research includes historical alarm identifiers, fully session-free alarm-page availability, the additional INFO recovery branch and compatibility with other CM930 controller profiles.

Superseded firmware versions remain available through Git history.

## Write User 1.04 — 2026-11-24

**Firmware (historical):** [`thermia_itec_xtr_write_user_1.04.yaml`](https://github.com/ryckema/Thermia_itec/blob/ffbbd711a7df428ba54380c0c9cfdfeb0d031e23/Thermia%20iTec%20XTR/thermia_itec_xtr_write_user_1.04.yaml)

### RTC independence update (2026-11-24)

- Native RTC reads remain scheduled even when Extended Automatic Parameter Refresh is OFF. Automatic Time Sync alone controls automatic correction, with its existing 60-second tolerance, daily attempt limit, same-session ownership, exact readback, ABORT and single TX owner retained. Disabling Service refresh cancels only its unsent parameter requests; the RTC request and correction are not cancelled. An incomplete RTC read is held until a new qualified session or explicit Time Sync OFF/ON.
- Improved recognition of valid short/long FC16 page geometries (`0492/9 or 11`, `051E/9 or 10`) and retained-session qualification. Existing public known-challenge cold start, single native TX owner, CRC/parser, epoch/freshness guards, ABORT and established user controls are retained.
- Persistent automatic extended read-only refresh, enabled by default, without the RC trial expiry. The locally qualified XTR M 3N / CM930 2.4.2 profile retrieves 17 configuration pages / 278 words, with independently scheduled native RTC reads. Requests use the existing native owner. Other CM930 2.4.0–2.4.3 profiles retain their previous access range; expanded reads are not field-qualified there.
- Periodic alarm read becomes due at 240 seconds rather than waiting until the 300-second cache expiry.
- Native clock display, Home Assistant time and clock-difference diagnostics. 
- Clock sync: added `Configuration | Automatic Time Sync` switch, persistent OFF by default. Explicit opt-in enables comparison on activation and daily thereafter; only drift above 60 seconds can trigger one correction attempt per 24 hours, with native readback and no automatic retry on failure. 
- Native weekly calendar start/end time fields connected to the established FAMILY03 write route; old hour/minute controls remain. No new date-range/create/delete write semantics claimed.
- Additional read-only numeric Service parameters and English names/status texts. Advanced Optimum, calibration and installation diagnostics are disabled by default where appropriate; uncertain mappings retain candidate labels. The 24 existing raw register diagnostics remain available but disabled by default; 14 new page dumps are internal. Normal user controls and their names are unchanged. Existing Home Assistant registry settings may override default visibility; renamed read-only entities may need dashboard updates.
- No new service-level writes, private dynamic handshake or proprietary authentication material included.


The superseded 1.03 YAML is removed from the current tree; the original remains in [Git history](https://github.com/ryckema/Thermia_itec/blob/7048dc7d8086c077c96214ad626ed03953d8e233/Thermia%20iTec%20XTR/thermia_itec_xtr_write_user_1.03.yaml) for rollback.

## Write User 1.03 — 2026-11-22

**Firmware (historical):** [`thermia_itec_xtr_write_user_1.03.yaml`](https://github.com/ryckema/Thermia_itec/blob/7048dc7d8086c077c96214ad626ed03953d8e233/Thermia%20iTec%20XTR/thermia_itec_xtr_write_user_1.03.yaml)

- Built from the public Write User 1.02 source through FAMILY02/FAMILY03, preserving the existing S92 sole UART/RX/TX/DE owner, V5 CRC parser, native FC16/FC03, session epoch and freshness guards, controller-confirmed user writes, ABORT and rollback behavior.
- **CM930 software 2.4.0, 2.4.1, 2.4.2 and 2.4.3:** allow the existing native session/refresh/write-gate paths for this controller family. **Only local XTR M 3N / CM930 2.4.2 is live-confirmed**; the other versions are enabled by user decision, not separately field-validated. An unmatched recorded authentication challenge remains a compatibility limit.
- **Automatic native session recovery:** no Home Assistant enable toggle required after ESP reboot; retained W2R33 and native M3/CURRENT recovery reuse existing bounded S92 owner paths, with existing bus/epoch/ABORT checks.
- **Calendar F1 Apply repaired:** reconnect the common calendar editor to existing guarded W2R56 → OEMW23 → S92; bounded explicit edits require fresh source and controller FC16 acceptance, followed by exact native F1 readback. No separate TX writer.
- Removed two unreferenced RAM variables; retained dependent internal legacy/test functions and established protections.
- **XT model identification (2026-11-22):** decode OEM CM930 `0x0539` product codes 15–20 as iTec XT 10/14/16, 1N/3N, in both Home Assistant identity and controller-profile diagnostics; keep XTR M 22/23 restricted to 2.4.2+ profile maps. Display-only change: handshake, session engine, register access and physical TX unchanged. **SOURCE / not separately target compiled or XT LIVE-tested**.

**LIVE evidence — 2026-11-22, local XTR M 3N, CM930 2.4.2:** ESP OTA reboot followed by retained native session rejoin, M6=5 and controller-confirmed CURRENT 4/4; Write User automatically ENABLED. On one explicit calendar apply, slot 4 stop minute **38→30** at register `0x0584` and weekday mask **0x71→0x31** at `0x0589` each received genuine `CONTROLLER_ACCEPTED` with one physical attempt. Final F1 readback reported `BATCH_DONE f1Exact=1 pages=2 count=2`, slot 4 **20:23–20:30**, Monday/Friday/Saturday. RX CRC discrepancy **0**, parser resync **0**, observed through the captured window. **COMPLETE / POSITIVE** for that bounded calendar edit and resumed operation; not proof of every calendar operation or of other CM930 versions.

**Validation:** ESPHome 2026.9.0 running on the user ESP32-S3 and LIVE log as above. No independent fresh build was executed here. The superseded `1.02` source file was removed from the current repository tree on 2026-11-22; its history remains available through Git commits. Superseded versions remain available in Git history rather than accumulating in the current firmware directory.

## Write User 1.02 — 2026-11-17
- Controller 0x02 loss >=5s with living room-sensor 0x0A: automatic one-episode transition into the EXISTING S92 cold-start state machine.
- Automatic recovery rearm moved from FC16+0708 transport ACK to same-epoch M6=5, native accepted ownership and CURRENT 4/4.

# Passive Version
## Passive 1.1 — 2026-11-17

**Firmware:** [`thermia_itec_xtr_passive_1.1.yaml`](archive/thermia_itec_xtr_passive_1.1.yaml)

This release combines the alarm decoding, data-freshness improvements, Home Assistant presentation fixes and memory optimizations into **one RX-only version**.

### Added

- **30 OEM-profile-backed active-alarm predicates:** 29 from the current-alarm registers `0x085F–0x0861` and one outdoor-unit flag from `0x082F`. Conditional alarm predicates use their relevant configuration fields.
- Individual Home Assistant alarm entities, an aggregate current-alarm summary and alarm-source availability diagnostics.
- Passive decoding of controller-origin `0x0884/60` alarm-history pages. Supports legacy 10 × 6-word and newer 8 × 7-word layouts when the received record content permits; raw record identifiers are **not** equated with current-alarm bits or UI E-codes.
- Passive decoding of the controller clock from `0x06EA/7`, when received.
- Source-specific telemetry freshness and Home Assistant data-quality/source status indicators. Expired live controller, outside-unit and other source-based measurements become unavailable instead of silently showing stale values.
- Explicit distinction between restored/cached heating settings and fresh controller observations.
- ESP32-S3 memory diagnostics: minimum free heap, largest contiguous free heap block, heap fragmentation and free PSRAM, alongside existing free heap.
- Freshness-checked raw heat-demand register `0x0848` as a diagnostic, without assigning unverified PID/integral semantics, units or a controller setpoint interpretation.

### Fixed and improved

- Removed five duplicated `disabled_by_default` YAML keys, correcting strict YAML parsing.
- Reduced receive-parser temporary allocations by reusing the frame buffer and using a fixed-size frame-length table.
- Corrected defrost labels: `0x087B` is the counter, `0x087C` is minutes since the previous defrost, and `0x087D` is the previous duration in minutes. Invalid values remain unavailable.
- Finished English translations of internal operating-mode values and cleaned up Home Assistant diagnostic visibility.
- Preserved existing Home Assistant IDs, the validated RX parser/CRC checks, bus health/watchdog and **no-TX** UART architecture.

### Availability and verification

- Current-alarm `0x085F/5` frames have been observed on the local XTR bus when a DCM/Online communication peer was active. A passive ESP does not request those pages; stale or never-seen alarm sources stay unavailable. **No data is not the same as no active alarm.**
- The OEM definitions are source-backed; real-fault behaviour for all 30 predicates has not been tested on the local XTR.
- **SOURCE / OFFLINE TESTED:** strict YAML structure/duplicate-key checks, alarm-formula comparison and receive-parser equivalence on captured bus data (2,476 valid frames decoded identically).
- These offline checks are **not** a full ESPHome target compile or an independent LIVE firmware test. No physical TX, active reads, alarm acknowledgements or parameter writes were added.

## Passive 1.0 — original public baseline

- Initial public XTR receive-only ESPHome YAML with one RS485 receiver, Modbus RTU-like CRC checking, passive temperature and operating telemetry, selected heating-settings cache and Home Assistant integration.
- Serves as the baseline for the consolidated Passive 1.1 release. Original release date is not asserted here.

# Service version

## Service 1.0 — maintenance update 2026-11-27

**Firmware:** [Service-PUBLIC-1.0.yaml](archive/Service/Service-PUBLIC-1.0.yaml)

Version 1.0 and the existing filename are retained. The locally tested RC01 incorporates the shared Write User 1.1 alarm and recovery fixes into the existing Service baseline.

- Independent freshness-qualified passive cache for current alarms, alarm history and outdoor fault data, without requiring local session qualification or adding passive TX.
- Active alarm refresh completes only after the existing native owner physically acknowledges the matching controller page.
- Current alarm summary includes the independently received outdoor compressor-down indication; missing or stale data remains unknown.
- Bounded INFO continuation is included but disabled by default; its additional clear-response branch remains untested.
- All existing Service controls, 36 historically validated fields, permissions, User controls, calendar and clock defaults remain unchanged.

**LIVE / COMPLETE / POSITIVE (RC01, local XTR M 3N, CM930 2.4.2, ESPHome 2026.9.0):** retained-session OTA recovery, INFO 5/5, CURRENT 4/4, 17/17 Service pages / 303 fresh words, successful alarm refresh with ACK_SENT=1 and fresh passive alarm presentation. Zero CRC disagreements in 1,324 sampled checks, zero RX drops and parser resyncs. No new installer writes or cold controller restart were tested in this capture. Final published YAML differs from RC01 only in two build-identification strings.

Previous 1.0 source remains available in [Git history](https://github.com/ryckema/Thermia_itec/blob/0468c33ddb5299df28d5bba02428debaafc85d75/Thermia%20iTec%20XTR/Service/Service-PUBLIC-1.0.yaml).

## Archived standalone iTec XTR firmware variants

- [DCM Read Only 1.0](archive/thermia_itec_xtr_DCM_readonly_1.0.yaml) — native DCM read-only integration. Unlike Passive, it can transmit protocol traffic but does not change controller parameters.
- [Write User 1.1](archive/thermia_itec_xtr_write_user_1.1.yaml) — previous standalone native user-setting-control variant, superseded by local 1.0.0; earlier releases remain in Git history.
- [Service 1.0](archive/Service/) — separate expert-only installer-level firmware; read its own README before use. The shared 1.1 alarm fixes are included in the 2026-11-27 maintenance update; see the Service entry above.

**Scope:** This public changelog contains no proprietary handshake algorithms, keys, authenticated captures or controller secrets.
