# Universal 1.2.0 experimental — XTR Core 1.9.35 integration

The **XTR** model now selects its own complete public Core 1.9.35-derived implementation under `xtr_core/`: Passive, DCM Read Only, Write User **and Service**. The five other model families (iTec, Eco, Split, XT, ATEC) keep their original 1.1.0 profile/core paths. This is a staged migration, not yet a unified 1.10.x implementation: only one owner is compiled for the selected model, but shared source consolidation and broad regression testing are still open.

## Install from the experimental branch

Use ESPHome 2026.9.0. In your existing ESPHome device wrapper, preserve your original device name, Wi-Fi/API/OTA secrets, RX/TX/DE wiring, NVS and thermostat/room sensor. Select `heatpump_model: xtr` and one of `passive`, `dcm_read_only`, `write_user`, `service`. Default remains Passive. New/unvalidated physical TX requires a bounded owner-initiated test.

```yaml
substitutions:
  device_name: "thermia-itec-xtr"
  friendly_name: "Thermia iTec XTR"
  heatpump_model: "xtr"
  firmware_profile: "passive"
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

This wrapper is an example, not a second embedded firmware. **For a reproducible build, pin `ref` to the final commit hash** rather than a moving branch. Keep your original credentials and substitutions; the example is not intended to replace an already-working identity.

## Without DCM keys

No `thermia_native_dcm_key_*` entries or matching values in secrets.yaml are needed. In a native XTR profile, the existing **exact-match** historical public challenge-response route is retained; any unknown challenge is refused. Session acceptance, freshness and matching source remain required. If native authentication fails, existing ABORT / RX-only remains the operational fallback; no alternate packet or unbounded retry is added.

## With all four owner-local DCM keys

Add to **your own local device wrapper YAML** alongside your other substitutions:

```yaml
  thermia_native_dcm_key_0: !secret thermia_native_dcm_key_0
  thermia_native_dcm_key_1: !secret thermia_native_dcm_key_1
  thermia_native_dcm_key_2: !secret thermia_native_dcm_key_2
  thermia_native_dcm_key_3: !secret thermia_native_dcm_key_3
```

The four local secrets must contain valid nonzero C++ `uint32_t` numeric literals (for example `0x12345678u`; the example is not a real key). All four enable the existing XTR keyed provider. One, two or three supplied nonzero words select neither route; the static route is *not* used after an attempted keyed authentication. ESPHome cannot infer the presence of arbitrary keys in `secrets.yaml` unless they are referenced as substitutions in the wrapper.

## Validation and rollback

Source graph and scope checks are available with `python3 validation/verify_public.py` from the Universal beta directory. **Current ESPHome target compilation and live qualification have not been performed.** For first tests, compile XTR `dcm_read_only` with and without four local numeric keys, then XTR Service; confirm native session AND fresh controller readback, not just ACK. Keep the prior pinned working image and ABORT / RX-only. On failure roll back to `ed4ffed8b52512a23e65452420082274d416b87a` without erasing NVS.

`xtr_core/` is intentionally scoped to the XTR selector. The next development milestone is to qualify the modern core and then merge the shared session, parser and cache source for all six models without regression. No protected public README or Write (Beta)/iTec Eco path was changed.
