# Universal 1.1.0 Experimental — Community testing and feedback

Use the pinned PUBLIC [Thermia.yaml](Thermia.yaml) and validate/compile with ESPHome 2026.9.0 before flashing. Test only this experimental public distribution, not a private or Service build. Start with your actual heat pump model and `firmware_profile: "passive"`. Optionally set `show_test_controls: true` for diagnostics. Keep the original wiring and authorized DCM configuration intact for RX-only monitoring.

## Test sequence

1. **Passive and identity:** Observe valid frames, CRC errors, parser resyncs and RX drops for about ten minutes. Compare available temperatures and operating status with the controller panel. Report configured and observed model, controller firmware, qualification and unavailable sources.
2. **DCM Read Only:** After satisfactory passive communication, and only with a qualified, authorized exclusive DCM owner, use `dcm_read_only` to check session, current settings, calendar and runtime refresh. If approval is unavailable or identity is not qualified, stop active testing and report the blocker. Do not override authentication.
3. **Write User:** Only after successful native qualification, use an existing supported control or bounded test interface, as applicable. Record the original value. A first deliberate test may be one degree of heating curve adjustment inside the OEM range. Wait for authoritative controller confirmation and verify the panel; restore the original value and verify again. Do not automatically retry failures. ABORT on failure and restore on the controller if necessary. No Service or installer-level write tests.
4. **Normal operation:** After qualification, observe normal operation and an ESP restart. Do not force defrost/alarm, restart the heat pump to produce test data or erase NVS.

Passive-only results are valuable. Unknown challenges or unqualified controllers are valid blocked results. A transport ACK is not semantic acceptance.

## Report template

- Universal Distribution, firmware build and version, pinned package commit:
- ESPHome configuration validation / target compilation result (include exact error on failure):
- Selected model and profile:
- Heat pump model, power/phase variant and controller firmware (panel):
- Observed model, qualification and controller product identity (omit serial numbers):
- Hardware and ESPHome version:
- Passive readout / panel comparison:
- RX integrity, CRC differences, drops and resyncs:
- Native session / CURRENT coverage:
- Calendar readout:
- Optional OEM operating-hour values and panel comparison (if available):
- User setting tested, original / requested / controller-confirmed / restored:
- Normal runtime and ESP recovery:
- Errors, blocked or untested items:
- ABORT / rollback outcome, if applicable:

Report both successful and unsuccessful results in [GitHub Discussions](https://github.com/ryckema/Thermia_itec/discussions). Do not include raw authentication packets, credentials, serial numbers or sensitive protocol captures. See [README.md](README.md) for installation and limitations.
