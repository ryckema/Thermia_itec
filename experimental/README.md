# Thermia Universal C++ Core — Experimental

**Version:** 1.0.0 PUBLIC  
**Status:** SOURCE / OFFLINE TESTED — public target compilation and live validation pending.

Local monitoring and control of Thermia / Danfoss heat pumps using ESPHome and Home Assistant. This community project is not an official Thermia product.

> **Availability:** The [Core 1.0 PUBLIC source bundle](Universal%20beta/) is available in this repository. Public target compilation and live validation are still pending. For the existing validated XTR-specific release, see [Write User 1.1](../Thermia%20iTec%20XTR/thermia_itec_xtr_write_user_1.1.yaml).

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

These are controller mappings, not guarantees for all product/firmware combinations. Assumed compatibility does not grant write permission. The exact controller identity and native qualification remain authoritative. The reference XTR M 3N / CM930 2.4.2 was live tested with the internal RC1 build on 1 December 2026: native session, CURRENT 4/4, 17/17 fresh Service read pages and controller-confirmed user writes. PUBLIC differs from that build; it still needs its own compilation and live test.

## Installation

1. Back up your previous ESPHome configuration and heat pump settings. Use ESPHome 2026.9.0, the version used for the development baseline.
2. Copy [`thermia.yaml`](Universal%20beta/thermia.yaml), `packages/` and `components/` from `experimental/Universal beta/` together into your ESPHome configuration directory. Preserve the relative paths. Do not mix public and private edition components.
3. Edit `thermia.yaml`: select the actual model and start with `firmware_profile: "passive"`. The model-neutral defaults are `device_name: "thermia-itec"` and `friendly_name: "Thermia iTec"` (HA entity prefix `thermia_itec_`). Retain existing device identity and credentials when upgrading; remap the dashboard prefix if necessary. The supplied GPIO17/18/21 defaults are not universal board pin assignments.
4. Configure your own local `secrets.yaml` with `wifi_ssid`, `wifi_password`, `thermia_api_encryption_key` and `thermia_fallback_password` where applicable. Use a valid ESPHome API key; never publish credentials.
5. Validate with `esphome config thermia.yaml`, then compile with `esphome compile thermia.yaml`. For a first installation, flash via USB with the RS485 connection disconnected. Check wiring before connecting. For an existing compatible device, use OTA. Add the device using the ESPHome integration in Home Assistant.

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

If communication becomes abnormal or a write fails, stop new actions, use ABORT if available, verify the original setting locally and restore the previous known-good firmware or Passive configuration. Do not erase controller/ESP storage merely to upgrade.

## Development information

See [CHANGELOG.md](CHANGELOG.md). The optional [`validation/` directory](Universal%20beta/validation/) contains offline release metadata and checks, not ESPHome target validation. No private approval provider, OEM firmware archive or raw private captures are intended for distribution. A project license does not grant rights to redistribute third-party proprietary material.

The separate [iTec Eco room-sensor beta](../Write%20(Beta)/iTec%20Eco/) is unchanged.
