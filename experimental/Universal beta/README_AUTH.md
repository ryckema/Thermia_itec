# Thermia Universal 1.3.0 — shared Core 1.9.35 SOURCE candidate

**All six families now select the same modern Core 1.9.35-derived ESPHome engine** with a separate *compile-time* model identity and profile. This is a staged public development candidate, NOT a proof of universal physical compatibility. XTR remains the local reference; other families require representative model/controller captures and controller readback before routine native TX is qualified.

| Family | Build profiles | Native compatibility |
| --- | --- | --- |
| iTec first generation | Passive / DCM Read Only / Write User / Service | Model-specific source present; native session/write acceptance NOT live qualified |
| iTec Eco | Same four | Model-specific source present; Danfoss DHP-AQ differs from XTR; no implied emulation or routine TX |
| Split | Same four | Model-specific source present; native acceptance NOT live qualified |
| XT | Same four | Model-specific source present; XT model-header path and gates retained; no blanket XTR write admission |
| XTR | Same four | Core 1.9.35-derived public baseline; prior XTR owner live evidence is separate, not a 1.3.0 build qualification |
| ATEC | Same four | Model-specific decoder/geometry; native approval provider disabled by default |

A `service` build means the appropriate HA controls and model-specific guards are compiled, **not** that every model supports every XTR Service write. Verified User/Service/Calendar edits still need authoritative controller readback, proper source, session and actual write gates.

## Install into your local device

Use ESPHome 2026.9.0. Preserve your existing device identity, Wi-Fi/API/OTA secrets, RX/TX/DE pinout, NVS, room sensor and controller wiring. Select one model and one profile. **Default is Passive (RX-only).**

```yaml
substitutions:
  device_name: "thermia-itec"
  friendly_name: "Thermia"
  heatpump_model: "eco"     # itec | eco | split | xt | xtr | atec
  firmware_profile: "passive" # passive | dcm_read_only | write_user | service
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

This is an example wrapper, not a replacement for existing working local substitutions. Pin the final commit hash for reproducibility. Only **one selected model/profile** is compiled; there is one UART/RX/TX/DE owner.

## Authentication and RX-only fallback

For XTR, the existing recorded response is used only when the received 29-byte challenge matches byte for byte and **none** of the four owner-local DCM words are provided. Four valid numeric words select the existing calculated response; partial keysets do not fall back to replay. Unknown challenges or unaccepted sessions remain RX-only using the existing stop/ABORT lifecycle. No automatic brute-force or extra retries.

To select four owner-local DCM words, add these references to the `substitutions:` in **your own local wrapper**, then define the four secrets in your local `secrets.yaml`:

```yaml
  thermia_native_dcm_key_0: !secret thermia_native_dcm_key_0
  thermia_native_dcm_key_1: !secret thermia_native_dcm_key_1
  thermia_native_dcm_key_2: !secret thermia_native_dcm_key_2
  thermia_native_dcm_key_3: !secret thermia_native_dcm_key_3
```

ESPHome cannot detect unreferenced keys from `secrets.yaml`. Missing all four references is intentionally a valid static/RX source build; secrets are never uploaded to GitHub. Non-XTR iTec/Eco/Split/XT native DCM qualification remains disabled by default. It requires its own bounded explicit opt-in and four valid owner-local keys. ATEC's provider remains disabled. **Do not assume the XTR static response works on other models.**

## Source validation and activation

From the repository folder `experimental/Universal beta`, run `python3 validation/verify_public.py` (PyYAML required). This checks 18 *historical* legacy digests separately from the active 24 model/profile source graphs. It does NOT run the ESPHome schema checker or compile firmware.

Compile using `esphome config <your-local-device>.yaml` then `esphome compile <your-local-device>.yaml`. For first new-family qualification, compile Passive first, then DCM Read Only with TX still disabled in HA; perform physical TX only as a **bounded user-initiated experiment**, with controller readback and existing ABORT/rollback. Do not disconnect the room sensor.

**Status:** SOURCE / PREPARED / NOT RUN for current ESPHome target build, flashing and live operation. Historical 18/18 1.1.0 target compilation does not transfer to 1.3.0. Roll back to previous branch commit `c48092395ee52d036266c91a26f274900a32f8d3` or the previously locally verified XTR firmware without resetting NVS. On unknown controller or no validated session, remain RX-only.

This work changes only `experimental/Universal beta/`. Public repository README and `Write (Beta)/iTec Eco` are untouched.
