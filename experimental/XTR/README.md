# Core 2.0 XT/XTR

Experimental local **Thermia iTec XT and XTR** firmware (ESPHome 2026.9.0, ESP32-S3 RS485 9600 8E1), sourced from the last locally successful Core 2.0 GPT gpt01 baseline `8d0ba1c43ef56bb0c4f6f96397c4ae25ef47a2bf` dated 10 December 2026.

**Source location:** `experimental/XTR/`. This is a separate release candidate. It does NOT replace the existing XT/XTR 1.0 production release or change the protected repository root README or `Write (Beta)/iTec Eco`.

## What works, what is a target?

- **LOCALLY VERIFIED:** iTec **XTR M 3N / CM930 2.4.2**, selected as `XTR M 3N 2.4.2 (automatic)`, with controller cold restart, FC16/FC03 native sync, 31/31 settings fresh, 12/12 calendar pages, authoritative HA controller-origin feedback, continued runtime, correct S92 owner and zero CRC/parser anomalies. Original local gpt01 log on 10 December 2026.
- **SOURCE / not locally verified:** iTec **XTR S/M/L/XL** (all 1N/3N models in the compiled registry, CM930 2.4.2/2.4.3) and iTec **XT 10/14/16kW 1N/3N** (CM930 2.4.0–2.4.3). The same native DCM provider, session, 31-page sync, caches, telemetry and HA machinery is built for these variants, but exact handshake response validity and controller support must be confirmed on each target.
- **NOT ASSERTED:** unrestricted acceptance of an arbitrary FC23 reply. A transport ACK is not semantic acceptance, and the historical recorded fixed challenge-response may not match other hardware or controller starts. Unknown requests produce NO TX. No automatic broadening of the original response.
- ESPHome profiles: `passive`, `dcm_read_only`, `write_user`, `service`. Read-only does not write controller parameters. User/Service writes are controlled by existing qualified controller receipt/readback, ABORT, range, and explicit HA enablement. Unvalidated device writes should not be enabled without a bounded local validation.

## Installation

Download `Thermia.yaml` from this folder into your ESPHome configuration directory, retain your actual GPIO pins, ESPHome secrets and existing device identity. The wrapper points to a stable version-specific branch `release/core20-xtxtr-beta01`, not a moving main branch. Alternatively use `experimental/XTR/thermia_core.yaml` as a local checkout only if `components/` and `packages/` remain alongside it.

Change only these substitutions in your local wrapper as appropriate:

```yaml
heatpump_model: "xtr"  # or "xt"
firmware_profile: "passive"  # native: "dcm_read_only", "write_user", "service"
```

For the locally qualified XTR M profile, use `firmware_profile: service`, `thermia_xtr_public_cold_test: true`, choose `XTR M 3N 2.4.2 (automatic)` in Home Assistant and perform the normal one-time controller cold entry as previously validated. Other XT/XTR models appear as exact model + CM930 firmware choices in **Configuration | CM930 Native Installation**; user-initiated selection does not bypass the CRC, session witness, bus-idle, owner, peer, collision, ABORT or controller-readback guards. Keep the existing room sensor and controller protections in their standard wiring.

## Public provider and the four private words

No proprietary four-word handshake key is included in this repository, in the git history of this release, or in build artifacts. The original C++ provider algorithm lives in `components/thermia_itec/local_approval_provider.h` but the four numbers remain **PRIVATE**. The public provider fragment `packages/shared/native/xtr_public_cold_body.yaml` uses only the historically recorded exact challenge-data and reply, and never generates a reply for unknown challenge-data.

Where an installation owner legitimately possesses its own correct four-word key, the existing provider accepts **optional local** ESPHome substitutions in the wrapper (do not commit these or their values to GitHub):

```yaml
thermia_native_dcm_keys_enabled: true
thermia_native_dcm_key_0: !secret thermia_native_dcm_key_0
thermia_native_dcm_key_1: !secret thermia_native_dcm_key_1
thermia_native_dcm_key_2: !secret thermia_native_dcm_key_2
thermia_native_dcm_key_3: !secret thermia_native_dcm_key_3
```

The `!secret` values are locally supplied C++ `uint32_t` literals and are compiled on the user's own ESPHome host. If keys are unset, the fallback is strict exact-match only. Never copy secrets, dynamic-key values or raw private captures to public logs/issues. Key possession does not override the existing OEM native-session controls.

## Expected live observations

1. Confirm `Diagnostic | Firmware Build` contains `2.0.0-xtxtr-beta01` and source ID `ab375a5b960c5fc2eeb6`.
2. Passive: fresh telemetry, `Diagnostic | RX Integrity` CRC_DIFF=0, no TX. Native profiles: select exact model and CM930 version, start a user-initiated bounded cold-start test with original topology.
3. Native qualification requires genuine controller receipts: sequential settings synchronization up to `31/31 FRESH`, calendar `12/12`, controller-reported identity and `OPERATION_LOCAL / cold` or model-equivalent `NATIVE_TRANSPORT`. Transmitted packets or an ACK alone do not prove this.
4. Unknown challenges, mismatched model/firmware, peer presence, stale state, CRC failure or ABORT remain no-TX.

**ABORT:** press `Configuration | ABORT Native Session` when available, or select `Disabled (RX only)`; do not repeatedly restart/retry if the target has different challenge data, and stop on controller alarms or collision symptoms. **Rollback:** revert to the last locally verified private baseline `8d0ba1c43ef56bb0c4f6f96397c4ae25ef47a2bf` using the previous wrapper, `firmware_profile: service`, `thermia_xtr_public_cold_test: true`. Do not erase NVS. For other models revert to your original locally working firmware.

## Evidence status and change scope

- Original gpt01 XTR M: **FLASHED / LIVE / LOCALLY VERIFIED** (reference only).
- This public XT/XTR variant: **SOURCE**, static integrity and provider CRC checks; full ESPHome TARGET COMPILE and hardware FLASHED/LIVE **not yet**.
- This is not a new authorization architecture. One UART, the existing S92 physical sender, V5 RX parser, OEM FC03/FC16 and original session source/peer/interlock guards remain.
- The four private words and the private provider fragment `xtr_approval_body.yaml` are explicitly excluded. Original firmware secrets and protected non-public notes are not copied.

Copyright/licensing: see `LICENSE.Universal.txt`; only publish material the contributor is entitled to distribute.
