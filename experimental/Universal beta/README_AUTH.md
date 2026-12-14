# Thermia Universal 1.4.0 — shared native provider / Core 1.9.35

**SOURCE / PREPARED / NOT RUN** for current target compilation and live qualification. Candidate branch only. Six model families share the same native UART/lifecycle implementation and one centrally selected provider interface; this does not establish protocol compatibility on untested controllers.

| Model | Passive | DCM Read Only | Write User | Service |
| --- | --- | --- | --- | --- |
| iTec / Eco / Split / XT | RX only | Common provider, existing bounded experiment | Common adapter, new native approval remains unqualified | Same |
| XTR | RX only | Existing native provider | Same native provider | Same native provider |
| ATEC | RX only | Common interface, provider unavailable | Same | Same |

## What changed

The active root `xtr_core/thermia_core.yaml` selects the shared native provider package. The 18 active model/profile files no longer define their own approval callback. All six Passive files, model/parameter headers, the existing UART engine and physical guards are unchanged from 1.3.0. Model-specific decoding, settings geometry and functional permissions remain in their model/profile modules.

The common CM930 adapter uses the existing owner-local provider interface. Provider availability is not semantic write authorization. XTR's existing behavior is preserved. iTec/Eco/Split/XT retain the existing bounded Read Only qualification scope; their Write User/Service profiles share the adapter but are not newly admitted to unvalidated physical TX. ATEC uses the same callback contract with an unavailable provider until its own OEM route is evidenced. No new authorization architecture, credential store or authentication material is introduced.

## Installation

Use ESPHome 2026.9.0. Keep existing device identity, Wi-Fi/API/OTA secrets, RX/TX/DE wiring, NVS and room sensor. Start in Passive. Select one model and one profile.

```yaml
substitutions:
  device_name: "thermia-itec"
  friendly_name: "Thermia"
  heatpump_model: "xtr"  # itec | eco | split | xt | xtr | atec
  firmware_profile: "passive"  # passive | dcm_read_only | write_user | service
  uart_tx_pin: GPIO17
  uart_rx_pin: GPIO18
  rs485_de_pin: GPIO21

packages:
  thermia:
    url: https://github.com/ryckema/Thermia_itec
    ref: experimental/universal-2-auth
    file: "experimental/Universal beta/thermia.yaml"
    refresh: never
```

Pin the exact candidate commit for repeatable builds. This wrapper is an example, not a replacement for existing working local substitutions. Legitimate owner-local DCM substitutions remain local to the device; do not upload credentials or protected traces. The existing XTR path and fail-closed behavior are unchanged. No model may assume another controller's authentication data is accepted.

## Validation and rollback

Run `python3 validation/verify_public.py` from this folder with PyYAML and Jinja2. The verifier retains historical 1.1.0 checks and checks the new source identity, 24 source graphs and shared provider selection/eligibility. It is not ESPHome configuration validation or physical authentication.

Use the 24-case ESPHome 2026.9.0 build matrix before flashing. The current source ID is `dbccb53189d84b125628`. Historical 18/18 target builds are not 1.4.0 evidence.

For an unvalidated controller family, first qualify Passive; physical native TX only within the existing bounded owner-initiated experiment. Keep authoritative controller feedback, ABORT, collision/CRC/DE guards and read-only fallback. No automatic expansion of parameter writes. Roll back to 1.3.0 commit `ae26726a85ef7563bf586bd7afa52044b04cac99` or the previously locally verified XTR build, retaining NVS.

**REAL BLOCKER:** ATEC OEM provider and non-XTR native controller acceptance remain unproven; there is no blocker to compiling all 24 source configurations. No change to public root README or the separate Eco Write Beta.

