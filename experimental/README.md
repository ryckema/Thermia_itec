# Thermia Universal 1.1.0 — Experimental

**Distribution:** 1.1.0 Experimental / PUBLIC  
**Status:** SOURCE / OFFLINE TESTED (18/18); TARGET COMPILED (18/18) on ESPHome 2026.9.0. Physical validation of the Universal distribution remains pending.

Local monitoring and control of Thermia / Danfoss heat pumps using ESPHome and Home Assistant. This community project is not an official Thermia product.

**[Download Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/experimental/Thermia.yaml) · [Changelog](CHANGELOG.md) · [Dashboard installation](Universal%20beta/dashboard/README.md) · [Community feedback](BETA_FEEDBACK.md)**

> For the supported XT/XTR-specific release, see [iTec XT/XTR local 1.0.0](../Thermia%20iTec%20XTR/). Universal is a separate experimental distribution, not a promotion of the other model families to validated support.

## Firmware profiles

| Profile | Native DCM traffic | Controller setting writes |
| --- | --- | --- |
| Passive (`passive`) | No; RX only | No |
| DCM Read Only (`dcm_read_only`) | Qualified session and read requests | No |
| Write User (`write_user`) | Qualified session and read requests | Supported user settings and calendar, subject to controller qualification |

No Service profile or installer-level writes. Read-only installer parameters may be available. OEM telemetry and observed runtime statistics are included; the private energy/COP and calibration models are not.

## Compatibility

| Family / selection | Controller firmware mappings | Status |
| --- | --- | --- |
| iTec first generation (`itec`) | 1.1.1, 1.2.0, 1.2.2, 2.0.0, 2.1.0, 2.3.0, 2.3.2, 2.4.0–2.4.3 | Experimental |
| iTec Eco / E (`eco`) | 2.0.0, 2.1.0, 2.3.0, 2.3.2, 2.4.0–2.4.3 | Experimental |
| iTec Split (`split`) | 2.3.0, 2.3.2, 2.4.0–2.4.3 | Experimental |
| iTec XT (`xt`) | 2.4.0–2.4.3 | Assumed |
| iTec XTR M 3N (`xtr`) | 2.4.2 | Local development baseline |
| Other iTec XTR (`xtr`) | 2.4.2, 2.4.3 | Assumed |
| ATEC (`atec`) | 2.2.0, 2.2.1, 3.0.0, 3.0.2, 3.0.3, 3.1.0, 3.1.1 | Experimental |

These are controller mappings, not guarantees for all product/firmware combinations. Assumed compatibility does not grant write permission. The exact controller identity and native qualification remain authoritative. The reference XTR M 3N / CM930 2.4.2 was live tested with the internal RC1 build on 1 December 2026: native session, CURRENT 4/4, 17/17 fresh Service read pages and controller-confirmed user writes. Universal 1.1.0 differs from that build; all 18 configurations now compile, but the Universal distribution still needs its own live tests.

## Installation

### Recommended: pinned Git package

1. Back up your working ESPHome configuration, firmware and original controller settings. Use ESPHome 2026.9.0.
2. Download [Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/experimental/Thermia.yaml) into your ESPHome configuration directory, or copy its contents into your existing device YAML. This is the only project YAML to download manually. ESPHome retrieves the pinned source package, nested YAML and C++ headers from GitHub. The pinned package passed ESPHome configuration validation for XTR Passive; other profiles require their own configuration and build validation. Report any build error before flashing.
3. Edit the model and profile to match your installation. Start with `firmware_profile: "passive"`. Retain existing device identity, credentials and verified GPIO settings when upgrading. Default identity is `thermia-itec` / `Thermia iTec` (HA entity prefix `thermia_itec_`).
4. Configure your own local `secrets.yaml` with `wifi_ssid`, `wifi_password`, `thermia_api_encryption_key` and `thermia_fallback_password` where applicable. Never publish credentials.
5. Run `esphome config Thermia.yaml`, then `esphome compile Thermia.yaml`. For a first installation flash via USB with the RS485 connection disconnected and verify wiring before connecting. For an existing compatible device, use OTA with a rollback image retained. Add the device using the ESPHome integration in Home Assistant.

The package is pinned to source commit [`3a5f6145eac7`](https://github.com/ryckema/Thermia_itec/commit/3a5f6145eac7cf3594624503fb1889cbd50636ac) with `refresh: never`. Do not change the pin or mix dependencies between revisions. The profile-level Firmware Version/Build diagnostics retain the original Core 1.0.0 base IDs; the new **Diagnostic | Universal Distribution** identifies 1.1.0. The pinned source commit identifies the complete distribution.

### Alternative: local source checkout

Download the complete pinned source tree and use [Universal beta/thermia.yaml](Universal%20beta/thermia.yaml), keeping its `packages/` and `components/` directories together. Do not copy the internal YAML alone. The older layout is retained for existing links.

### Build validation

The first ESPHome CI run exposed an invalid empty Passive `globals` component after package merging. It has been removed from all six Passive profiles. The updated restricted verifier passed all 18 combinations, and XTR Passive passed actual `esphome config` using the pinned Git package. [CI run](https://github.com/ryckema/Thermia_itec/actions/runs/47322789661). XTR Passive also passed ESP32-S3 target compilation (RAM 120,019 / 341,760 bytes; flash 821,922 / 8,126,464 bytes). The remaining 17 configurations also passed actual ESPHome configuration validation and target compilation in the [CI matrix](https://github.com/ryckema/Thermia_itec/actions/runs/47323567529). All 18 use the same pinned source commit `3a5f6145eac7cf3594624503fb1889cbd50636ac`. Physical operation and model qualification remain separate milestones.

## New read-only telemetry

Five optional OEM hour counters (cooling, auxiliary stages 1–3, external heater) are available through existing qualified cache reads in all three profiles. Enable the corresponding diagnostic entities in HA if desired. Their presence does not imply the hardware is fitted or a mapping is live-verified on every model. Missing or stale source data remains unavailable. Both dashboards include these values when available. No extra TX requests or write permissions are introduced.

Reference hardware: Waveshare ESP32-S3-RS485-CAN, separately powered by USB. Follow the [hardware and electrical guidance](../README.md#hardware). The reference XTR uses RJ45 pin 1 (RS485 A) and pin 3 (RS485 B); verify the pinout of your specific controller. The RJ45 also carries power; do not connect its power pins to RS485 terminals. Keep the existing room sensor connected.

### Native communication

The public release retains the previously published recording-based approval route, not a private dynamic provider. Unknown challenges are refused. Native cold start on other controllers may be unavailable. An active profile is not permission to transmit: retain controller qualification and exclusive authorized DCM ownership. Never run two active DCM owners in the same slot. Do not force a foreign model profile or circumvent authentication.

`show_test_controls: true` only exposes existing bounded test controls; it does not authorize transmissions. Start with passive testing and report the model identity first. A transport ACK alone does not confirm a changed setting.

## Dashboards

Choose one YAML in [`Universal beta/dashboard/`](Universal%20beta/dashboard/):

- **Enhanced:** animated XTR hydraulic overview and custom cards; shared model-aware native sections for other models. Requires Mushroom, Button Card, Auto Entities, ApexCharts Card and Card Mod frontend resources (HACS or manual installation).
- **Vanilla:** built-in Home Assistant cards only, no HACS.

Both use ordinary HA tabs and profile-dependent card visibility. See [dashboard/README.md](Universal%20beta/dashboard/README.md) for installation, resource links and entity-ID mapping. Neither includes private energy or installer-write views.

## Testing and feedback

Follow [BETA_FEEDBACK.md](BETA_FEEDBACK.md) for the test sequence and report template. Report success, failure and blocked items in [GitHub Discussions](https://github.com/ryckema/Thermia_itec/discussions). Do not publish raw authentication packets, sensitive captures, serial numbers or credentials.

If communication becomes abnormal or a write fails, stop new actions, use ABORT if available, verify the original setting locally and restore the previous known-good firmware or Passive configuration. The [previous Universal 1.0.0 source](https://github.com/ryckema/Thermia_itec/tree/e1c2b3e01026207d199c7056ab7a7c0e7fd59247/experimental) remains available for rollback. Do not erase controller/ESP storage merely to upgrade.

