# Universal 1.1.1 experimental — XTR native DCM selection

This change only affects the **XTR** native `dcm_read_only` and `write_user` profiles. The other five models and all Passive configurations retain their original source paths and UART/DE behavior. This is a SOURCE candidate; target compilation and live qualification have not been performed for the changed profiles.

## No keys (default)

No local secrets need to be defined. Keep your original device identity, Wi-Fi/API secrets, GPIOs and NVS. On the exact already-published 29-byte XTR challenge, the existing static 21-byte response is used. On any different challenge, no authentication response is sent and the native operation stops; the passive RX parser remains available. This is not a claim that the recorded challenge will match every XTR controller.

## Four legitimate owner-local DCM values

In **your own local ESPHome device wrapper YAML**, supply **all four** substitutions, not in the public Git repository:

```yaml
substitutions:
  thermia_native_dcm_key_0: !secret thermia_native_dcm_key_0
  thermia_native_dcm_key_1: !secret thermia_native_dcm_key_1
  thermia_native_dcm_key_2: !secret thermia_native_dcm_key_2
  thermia_native_dcm_key_3: !secret thermia_native_dcm_key_3
```

A value stored only in `secrets.yaml`, without the corresponding local wrapper reference above, is not automatically discoverable by ESPHome. All four nonzero numeric words select the dynamic response (existing public XTR helper); zero-filled defaults select the exact static route. One to three supplied nonzero words select neither route and yield no response. A keyed attempt never downgrades to recorded replay after rejection. A transport ACK does **not** prove controller acceptance.

## Test and rollback

Validate XTR Read Only first with ESPHome 2026.9.0; verify profile, CRC/parser counters, native session, fresh controller readback and original thermostat/room-sensor topology. This source is not live qualified. New physical TX is only for a bounded, user-initiated experiment with ABORT and a known-good pinned rollback. If the controller does not accept the session, use existing RX-only/ABORT; do not extend retries. Restore the original 1.1.0 pinned package on regression, without erasing NVS.

The historical 18/18 compile matrix in `validation/VALIDATION.md` does **not** cover this candidate. Validate `python3 validation/verify_public.py` from this folder, then target-compile the changed XTR native profiles before physical activation.
