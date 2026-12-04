# iTec XT/XTR local 1.0.0

Local ESPHome integration for Thermia iTec XT and XTR with Home Assistant. No cloud account is required for local monitoring. Install only on equipment you own or are authorized to service.

**[Download Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml) · [Changelog](CHANGELOG.md) · [Dashboard YAML](dashboard/iTec_XT_XTR_local.yaml) · [Hardware and wiring](../README.md#hardware-requirements) · [Previous versions](archive/)**

| Release information | Value |
|---|---|
| ESPHome | 2026.9.0 |
| Source ID | `28daefa86f11cb63d34d` |
| Public release tag | `itec-xt-xtr-local-v1.0.0` |
| Public firmware commit | `1e05daad6761bb9f7734f1159df78d76c350c9ad` |
| Locally verified hardware | iTec XTR M 3N / CM930 2.4.2 / ESP32-S3 |
| XT | Target compiled; not locally verified |

## Choose a profile

| Profile | Purpose |
|---|---|
| `passive` (default) | Receive-only observation; data depends on traffic already present. |
| `dcm_read_only` | Qualified native synchronization and reads; sends protocol traffic but does not intentionally modify settings. |
| `write_user` | Supported normal user controls, controller readback, calendar and refresh. Qualified write readiness and deliberate edits required. |
| `service` | Expert installer-level functions, separately enabled and subject to model, session, source and parameter guards. Use Write User for ordinary household control. |

Select `heatpump_model: "xt"` or `"xtr"` to match the equipment. A configured profile is not proof of compatibility: the controller must qualify the native route. Start passive when commissioning a different installation. Do not enable Community Test Mode for ordinary operation. Never use another model's settings or override controller protections. Keep the existing authorized communication topology and wiring. Do not use a protected or recorded authentication response as a substitute for authorization.

| Capability | Passive | DCM Read Only | Write User | Service |
|---|---|---|---|---|
| Observe existing bus traffic | Yes | Yes | Yes | Yes |
| Qualified native reads / refresh | No | Yes | Yes | Yes |
| Supported user settings / calendar edits | No | No | Qualified scope | Qualified scope |
| Installer-level setting changes | No | No | No | Separate permission |

Availability depends on the selected model, controller identity, fresh data and qualified session. XT is selectable but not live-validated; do not select XTR merely to make a control appear on XT. Other iTec families and Genesis are outside this release's scope.

## Build and install

Use ESPHome 2026.9.0 ([requirements-build.txt](firmware/requirements-build.txt)). For the recommended Git-package installation, only `Thermia.yaml` needs to be downloaded manually. ESPHome retrieves the source tree; no separate copying of `packages/` or `components/` is required. Back up your currently working YAML, local secrets and firmware; record original controller settings before any change.

### Recommended: pinned Git package

Use the [tested Waveshare hardware and wiring instructions](../README.md#wiring). Verify the actual RJ45 pinout before connecting the gateway. Do not connect a second competing active DCM peer or remove the normal room sensor merely to obtain more data.

Download [Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml) into your ESPHome configuration directory, or copy its contents into your existing device YAML. This is the user-facing wrapper; it retrieves the pinned source package and dependencies. Internet access to GitHub is required for the initial fetch. Do not copy the internal `itec-xt-xtr-local.yaml` alone. On `main`, technical sources are grouped under [firmware/](firmware/); the pinned release tag retains the original entry path shown below. Do not change the pinned path to `firmware/` when using this tag. The same configuration is shown below. For an existing installation, retain your device name, friendly name, profile, GPIOs and credentials. For first commissioning, start passive.

```yaml
substitutions:
  device_name: "thermia-itec-xtr"
  friendly_name: "Thermia iTec XTR"
  heatpump_model: "xtr"
  firmware_profile: "passive"
  show_duplicate_entities: false
  show_advanced_diagnostics: false
  show_optional_hydraulics: false
  show_energy_advanced: false
  show_test_controls: false
  thermia_git_commit: "1e05daad6761bb9f7734f1159df78d76c350c9ad"
  uart_tx_pin: GPIO17
  uart_rx_pin: GPIO18
  rs485_de_pin: GPIO21

packages:
  thermia:
    url: https://github.com/ryckema/Thermia_itec
    ref: itec-xt-xtr-local-v1.0.0
    file: "Thermia iTec XTR/itec-xt-xtr-local.yaml"
    refresh: never
```

The version tag pins the package. `refresh: never` prevents routine refresh of the cached pinned checkout. The wrapper is maintained on `main`; the actual firmware reference stays pinned to the validated release. The full commit in `thermia_git_commit` records provenance; change it to the matching commit or leave it empty when changing the package ref. Do not override repository-owned version or source-ID substitutions.

### Alternative: local source checkout

For offline use, download the complete repository checkout and keep the entry YAML, `packages/` and `components/` together. The small entry YAML alone is not standalone firmware. For a checkout of `main`, use the same substitutions and replace the packages block with:

```yaml
packages:
  thermia: !include "Thermia iTec XTR/firmware/itec-xt-xtr-local.yaml"
```

For a checkout of the original `itec-xt-xtr-local-v1.0.0` tag, use `Thermia iTec XTR/itec-xt-xtr-local.yaml` instead (without `firmware/`). Adjust the relative include to the actual extracted directory. Set `thermia_git_commit` only if you know the exact checkout commit.

### Local secrets and first flash

Add these keys to your own ESPHome `secrets.yaml`:

| Key | Purpose |
|---|---|
| `wifi_ssid` | Wi-Fi network name |
| `wifi_password` | Wi-Fi password |
| `thermia_fallback_password` | Fallback AP password |
| `thermia_api_encryption_key` | ESPHome API encryption key |

Keep existing credentials and device identity when upgrading; do not publish secrets or erase NVS. A separate `thermia_ota_password` secret is not required by the supplied 1.0.0 packages.

Validate and compile in ESPHome Device Builder or with the pinned CLI:

```bash
esphome config device.yaml
esphome compile device.yaml
esphome run device.yaml
```

First flash via USB with the heat pump bus disconnected; verify Wi-Fi before connecting according to the hardware guide. Existing installations can update via OTA with the working topology and rollback image retained. In HA, add the ESPHome integration via Settings → Devices & services if not discovered automatically.

### Optional substitutions

| Option | Default | Effect |
|---|---|---|
| `show_duplicate_entities` | false | Eligible duplicate sources; does not add unsupported model sensors |
| `show_advanced_diagnostics` | false | Additional diagnostic entities |
| `show_optional_hydraulics` | false | Applicable optional hydraulic telemetry |
| `show_energy_advanced` | false | Advanced energy estimates in the supported XTR scope |
| `show_test_controls` | false | Community Test Mode; keep off for ordinary operation |

These flags do not grant transmission or setting-change permission.

## Commissioning and native readiness

In Passive, check fresh bus frames and sensible observed telemetry; a missing native session is expected. In an active profile, allow recognition and synchronization to complete. The retained-session XTR OTA recovery is automatic. Check:

- `Diagnostic | Firmware Build` for the expected source, model and profile.
- `Diagnostic | Controller Identity` and `Diagnostic | OEM Controller Profile` for a matching qualified controller.
- `Diagnostic | Native Session`, `Diagnostic | Data Quality` and `Diagnostic | Recovery Status` for current configuration freshness, not just transport qualification.
- `Diagnostic | Service Parameter Status` and `Diagnostic | CM930 Calendar Readout` for applicable read coverage (17/17 and 12/12 respectively on the verified XTR reference).
- `Diagnostic | Write Readiness` before editing a supported setting.

If appropriate, use `Configuration | Start or Recover Native Session` once; inspect the diagnostic states if it does not recover. Supported read actions include `Configuration | Refresh Current Parameters` and `Configuration | Refresh Alarms Now`. Do not bypass qualification or repeatedly restart the controller.

On the qualified XTR route, Write User readiness can become enabled automatically after synchronization. This does not transmit a parameter change. The normal controls require deliberate edits and controller-origin confirmation. Use `Configuration | Enable Write User (Validated Controls)` if readiness is disabled and the source is ready; `Configuration | Disable Write User` prevents automatic re-grant during that boot. Service permission is separate: `Configuration | Service | Enable Service Writes` starts off. Automatic clock correction defaults off. Do not treat a queued edit or transport ACK as a changed setting.

Supported User settings include heating curve and room target, cooling, hot water and operation mode, subject to qualification. For calendar changes, select the supported program, stage the intended edits and use `Calendar | Write Changes`; verify the resulting controller readback. Inspect `Diagnostic | Last Controller Result` and the controller-derived setting after an edit. Service is intended for expert users; record originals and valid ranges, then turn off Service permission after the task.

## Home Assistant dashboard

[Download the dashboard YAML](dashboard/iTec_XT_XTR_local.yaml). It is an optional nine-view template (Overview, Controls, Service, Schedule, Energy, Energy detail, Performance, Alarms and Diagnostics); no dashboard or custom frontend resource is required for the native ESPHome integration. Install Mushroom, Button Card, Auto Entities, ApexCharts Card and Card Mod (for example via HACS) for the full template. The native Energy Detail page does not itself need these resources. Energy Detail uses only native cards and seven statistics graphs. Performance uses native graphs; 24-hour trends are retained. The energy bar charts use changes of energy counters, not sums of cumulative readings. Energy Detail trends use five-minute statistics. HA must record the relevant measurement and total sensors; history may not yet be populated. See [HA statistics graph](https://www.home-assistant.io/dashboards/statistics-graph/).

Before importing, replace **every** `thermia_itec_xtr_` prefix in the dashboard with the actual entity prefix in your HA installation (including references inside templates). Keep exact domain names and verify entity IDs against the device registry; different installations may have extra suffixes or renamed entities. Create a separate test dashboard in HA, open Edit dashboard → Raw configuration editor, paste the complete adjusted YAML and save. Check the entity registry (Settings → Devices & services → Entities or Developer tools → States) for renamed entities and suffixes such as `_2`; device friendly name alone does not guarantee entity IDs. No personal external helpers or Smart Grid scripts are required. Keep your existing dashboard until the replacement works. XT has model-specific sections; the full dashboard is XTR-oriented and XT rendering has not been validated locally. Old HA entity-registry preferences can keep a previously disabled entity disabled: enable Pending Writes manually if required. The Pending Writes diagnostic counts queued/in-flight parameter work from the user and service lanes, not confirmed writes, and excludes separately tracked calendar/clock operations. Return Temperature and System Supply Temperature (CM930 source) are XT-only; XTR retains Desired System Supply Temperature and condenser measurements.

Advanced Energy is optional, disabled by default. Values are estimates based on assumed water flow and the current model, not metered energy. OEM references are table values, not measured part-load performance. Auxiliary electric power is excluded from the estimate. Daily and period totals depend on observed coverage. Cost estimates require a valid price input; this firmware does not automatically fetch a dynamic tariff. Unknown values are not zero. Missing or stale alarm data is not proof of alarm-free operation. Pump command is not measured pump speed or flow.

## Operation, abort and rollback

Passive is the default. Do not initiate unvalidated TX simply to obtain more values. Native reads and refresh require a qualified session; ordinary setting changes require qualified write readiness and deliberate edits. Readiness on the qualified XTR route may be automatic, but it does not write a setting. Check authoritative controller-origin readback; a transport ACK alone does not confirm the changed setting. Service permission is separate and starts disabled. Never change installer settings without knowing their purpose, original value and permitted range. Do not alter freeze protection, topology or other interlocks to work around an unavailable control.

Use the existing Disable Write User control and switch off Service write permission if a write fails or behavior is unexpected. Use `Configuration | Service | ABORT Service Write` or `Configuration | ABORT Native Session` where appropriate to stop outstanding work; accepted settings are not automatically reverted. Verify the actual controller value, restore only known original values through the normal authorized control, and revert to your known-good firmware if necessary. Do not repeatedly retry a failed or uncertain write. Keep the room sensor and controller protections in their normal topology.

## Upgrade from previous releases

The new package replaces the old standalone Passive 1.1, DCM Read Only 1.0, Write User 1.1 and Service 1.0 configurations. Choose the corresponding profile; do not combine the old standalone YAML and the new package or carry over obsolete internal substitutions. Preserve device identity, API key, Wi-Fi, wiring and rollback image. Existing pinned Git revisions remain accessible. If staying on an older release, use its new [archive/](archive/) path for unpinned links.

## Validation scope

The exact source `28daefa86f11cb63d34d` passed 16 ESPHome configurations and eight optional-feature target builds using ESPHome 2026.9.0 (XT and XTR, all four profiles). The XTR Service build was subsequently installed by OTA and observed live on an iTec XTR M 3N / CM930 2.4.2 on 4 December 2026. Retained-session recovery, CURRENT 4/4, calendar 12/12 (396 words), Service 17/17 (303 words), alarm refresh, automatic hot-water parameter refresh, selected User writes and one Service write with exact controller feedback were confirmed. Pending Writes reported nonzero activity and returned to zero. The logged interval ended with 1,938 CRC checks, zero CRC discrepancies, zero RX buffer drops and zero parser resyncs. The simplified native Energy Detail design performed smoothly in the developer's HA installation; the generic template still requires correct entity IDs and has not been live-tested on XT. These observations do not qualify every setting or controller version. XT has target/offline evidence only; a cold controller start was not repeated for this exact source. See the [changelog and release notes](CHANGELOG.md#itec-xtxtr-local-100--2026-12-04) and [firmware manifest](firmware/MANIFEST.json). The release tag preserves the originally published source and documentation; documentation maintenance on main may update document hashes without changing firmware source identity or the tag.

## License

See [LICENSE](firmware/LICENSE) for the retained MIT notice. This package does not provide a private approval provider, credentials, or authorization material.
