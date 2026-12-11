# Thermia Core 1.9.35 — XT/XTR experimental

Public ESPHome 2026.9.0 source based on Core 1.9.35. This is a SOURCE candidate, not a fully qualified stable release. The last locally verified operational private baseline is 1.9.33-dev on XTR M 3N / CM930 2.4.2. The public 1.9.35 build has not yet been target-compiled, flashed or live-qualified.

## Installation

- `Thermia.yaml`: generic XT/XTR starter, passive by default (RX only, no credentials required).
- `Thermia_XTR.yaml`: native XTR Service profile; supply all four existing legitimate owner-local DCM values in your own ESPHome `secrets.yaml`.
- Both wrappers pin firmware commit `d564322bfb4eebf3c99dc0746b0a58b54d1868de`. Preserve the existing device name, model family, physical GPIO wiring, Wi-Fi/API secrets and NVS on upgrade. Use the actual installed family (`heatpump_model: "xt"` or `"xtr"`).

The four local secret references are:

```yaml
  thermia_native_dcm_key_0: !secret thermia_native_dcm_key_0
  thermia_native_dcm_key_1: !secret thermia_native_dcm_key_1
  thermia_native_dcm_key_2: !secret thermia_native_dcm_key_2
  thermia_native_dcm_key_3: !secret thermia_native_dcm_key_3
```

These are substitutions in the local device YAML, not the values. Never commit your own secrets.yaml or raw private captures. The previously published provider header is unchanged. The obsolete static exact-response fallback and raw challenge/reply trace are not part of this release. Missing credentials fail the enabled provider build; choose Passive for RX-only without them. The old static/dynamic mode flags are no longer used. The existing non-XTR provider qualification scope is unchanged; XT native support is a candidate, not locally proven.

## Profiles and operation

| Profile | Native transport | Settings writes |
|---|---|---|
| passive | RX only | None |
| dcm_read_only | Existing qualified native responses and refresh | None |
| write_user | Existing qualified native transport | Existing qualified User scope |
| service | Existing qualified native transport | Existing qualified User and Service scope |

For native builds, the new **Configuration | Native Integration** selector has Automatic (DCM) and Disabled (RX only). The original exact-model selection and activation button remain optional manual fallback entities. The selected family is compile-time; exact controller identity is detected within the family. Existing persisted selection and ABORT protections remain in force. Connected is a transport status, not proof of fresh settings or write permission.

The source includes the 1.9.34 allocation optimizations, the 1.9.35 installation presentation and earlier native status, refresh, model-specific entities and write-result improvements. Thermal AI remains optional; the public challenge trace is metadata only. The original HA entity IDs are retained where applicable.

## Dashboard

The existing public YAML dashboard has the new Native Integration selector in the installation section; its historical filename is preserved. The standalone Universal Vanilla generator is retained as a separate optional tool.

## Qualification / rollback

Compile correction: use the ESPHome 2026.9.0 StringRef API in the native installation selector. Target rebuild pending.

Firmware Build must show Core 1.9.35, source ID `1d5f180e81486f6bdfb8`. Compile before flashing. Verify ordinary controller identity, transport, configuration freshness, calendar, bus integrity and settings readback. For new physical TX on an unvalidated controller, use only a bounded user-initiated test. Keep the existing room sensor and controller protections. On fault use existing ABORT / RX-only, and restore your previous known-working pinned firmware without erasing NVS.

Status: **SOURCE**, static tree/dependency and credential-boundary checks. No full ESPHome target build or live result is claimed for this release. XT and other XTR variants are not locally qualified by the reference XTR result.

Only this experimental/XTR folder is updated. See LICENSE.Universal.txt.
