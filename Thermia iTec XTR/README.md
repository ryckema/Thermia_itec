# iTec XT/XTR local 1.0

Local ESPHome integration for Thermia iTec XT and XTR with Home Assistant. No cloud account is required for local monitoring. Install only on equipment you own or are authorized to service.

## Choose a profile

| Profile | Purpose |
|---|---|
| `passive` (default) | Receive-only observation; data depends on traffic already present. |
| `dcm_read_only` | Qualified native synchronization and reads; sends protocol traffic but does not intentionally modify settings. |
| `write_user` | Supported normal user controls, controller readback, calendar and refresh. Explicitly enable validated user writes. |
| `service` | Expert installer-level functions, separately enabled and subject to model, session, source and parameter guards. Do not use for ordinary control. |

Select `heatpump_model: "xt"` or `"xtr"` to match the equipment. A configured profile is not proof of compatibility: the controller must qualify the native route. Start passive when commissioning a different installation. Do not enable Community Test Mode for ordinary operation. Never use another model's settings or override controller protections. Keep the existing authorized communication topology and wiring. Do not use a protected or recorded authentication response as a substitute for authorization.

## Build and install

Use ESPHome 2026.9.0 (`requirements-build.txt`). Keep `packages/` and `components/` with `itec-xt-xtr-local.yaml`. Back up your currently working YAML, local secrets and firmware; record original controller settings before any change.

For a local installation from the complete ZIP, extract the `iTec XT XTR local/` directory next to your ESPHome device YAML. Keep the directory structure intact. Use the wrapper below. If you place the source elsewhere, adjust the include path. For a repository checkout, use the actual directory `Thermia iTec XTR/` instead of `iTec XT XTR local/`. Alternatively use the pinned Git package below.

```yaml
substitutions:
  device_name: "thermia-itec-xtr"
  friendly_name: "Thermia iTec XTR"
  heatpump_model: "xtr"
  firmware_profile: "passive"
  show_advanced_diagnostics: false
  show_optional_hydraulics: false
  show_energy_advanced: false
  show_test_controls: false
  uart_tx_pin: GPIO17
  uart_rx_pin: GPIO18
  rs485_de_pin: GPIO21
packages:
  thermia: !include "iTec XT XTR local/itec-xt-xtr-local.yaml"
```

The GPIO defaults are for the existing Waveshare ESP32-S3 RS485 wiring; verify your hardware. Keep the existing `device_name`, `friendly_name`, local `secrets.yaml` and API encryption key on upgrade to preserve the HA entity registry and device identity. Do not erase NVS. Secrets required by the supplied packages: `wifi_ssid`, `wifi_password`, `thermia_fallback_password`, `thermia_api_encryption_key`. The package does not contain your credentials.

Run `esphome config device.yaml`, then `esphome compile device.yaml`. Flash only after choosing the correct profile and board/wiring, preserving a known-good rollback image. For an existing deployment, preserve the current settings and profile in your wrapper. The standalone ZIP requires no public Git ref. The local staging commit is not a public installation ref.

For an ESPHome Git package, use the same substitutions above and replace the `packages:` section with:

```yaml
packages:
  thermia:
    url: https://github.com/ryckema/Thermia_itec
    ref: itec-xt-xtr-local-v1.0.0
    file: "Thermia iTec XTR/itec-xt-xtr-local.yaml"
    refresh: never
```

This tag pins the public 1.0.0 source. The build source ID is independent of the public Git commit; use a full public commit SHA for `thermia_git_commit` if recording exact deployment provenance.

## Home Assistant dashboard

`dashboard/iTec_XT_XTR_local.yaml` is a nine-view template. Install the existing Mushroom, Button Card, Auto Entities, ApexCharts Card and Card Mod resources if needed for the non-native cards. Energy Detail uses only native cards and seven statistics graphs. Performance uses native graphs; 24-hour trends are retained. The energy bar charts use changes of energy counters, not sums of cumulative readings. Energy Detail trends use five-minute statistics. HA must record the relevant measurement and total sensors; history may not yet be populated. See [HA statistics graph](https://www.home-assistant.io/dashboards/statistics-graph/).

Before importing, replace **every** `thermia_itec_xtr_` prefix in the dashboard with the actual entity prefix in your HA installation (including references inside templates). Keep exact domain names and verify entity IDs against the device registry; different installations may have extra suffixes or renamed entities. Create a test dashboard in Raw Configuration Editor first. XT has model-specific sections; the full dashboard is XTR-oriented and XT rendering has not been validated locally. Old HA entity-registry preferences can keep a previously disabled entity disabled: enable Pending Writes manually if required. The Pending Writes diagnostic counts queued/in-flight parameter work from the user and service lanes, not confirmed writes, and excludes separately tracked calendar/clock operations. Return Temperature and System Supply Temperature (CM930 source) are XT-only; XTR retains Desired System Supply Temperature and condenser measurements.

Advanced Energy is optional, disabled by default. Values are estimates based on assumed water flow and the current model, not metered energy. OEM references are table values, not measured part-load performance. Auxiliary electric power is excluded from the estimate. Unknown values are not zero. Missing or stale alarm data is not proof of alarm-free operation. Pump command is not measured pump speed or flow.

## Operation, abort and rollback

Passive is the default. Do not initiate unvalidated TX simply to obtain more values. Native reads and refresh require a qualified session; ordinary writes require explicit user enablement. Check authoritative controller-origin readback; a transport ACK alone does not confirm the changed setting. Service permission is separate and starts disabled. Never change installer settings without knowing their purpose, original value and permitted range. Do not alter freeze protection, topology or other interlocks to work around an unavailable control.

Use the existing Disable Write User control and switch off Service write permission if a write fails or behavior is unexpected. Use ABORT Service Write or ABORT Native Session where appropriate to stop outstanding work; accepted settings are not automatically reverted. Verify the actual controller value, restore only known original values through the normal authorized control, and revert to your known-good firmware if necessary. Do not repeatedly retry a failed or uncertain write. Keep the room sensor and controller protections in their normal topology.

## Validation scope

The exact source `28daefa86f11cb63d34d` passed 16 ESPHome configurations and eight optional-feature target builds using ESPHome 2026.9.0 (XT and XTR, all four profiles). The XTR Service build was subsequently installed by OTA and observed live on an iTec XTR M 3N / CM930 2.4.2 on 4 December 2026. Retained-session recovery, CURRENT 4/4, calendar 12/12 (396 words), Service 17/17 (303 words), alarm refresh, automatic hot-water parameter refresh, selected User writes and one Service write with exact controller feedback were confirmed. Pending Writes reported nonzero activity and returned to zero. The logged interval ended with 1,938 CRC checks, zero CRC discrepancies, zero RX buffer drops and zero parser resyncs. The simplified native Energy Detail design performed smoothly in the developer's HA installation; the generic template still requires correct entity IDs and has not been live-tested on XT. These observations do not qualify every setting or controller version. XT has target/offline evidence only; a cold controller start was not repeated for this exact source. See [RELEASE_NOTES.md](RELEASE_NOTES.md) and [MANIFEST.json](MANIFEST.json).

## License

See [LICENSE](LICENSE) for the retained MIT notice. This package does not provide a private approval provider, credentials, or authorization material.
