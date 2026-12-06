# Thermia iTec XT/XTR & iTec Eco — ESPHome & Home Assistant

Local monitoring and control of Thermia iTec XT/XTR and Thermia iTec Eco heat pumps using ESP32, ESPHome and Home Assistant.

This project provides a local, cloud-independent integration for Thermia iTec heat pumps by communicating directly with the heat pump's internal RS485 bus.

- **iTec XT/XTR:** Developed and tested on a Thermia iTec XTR M with Total Compact indoor unit, using an ESP32-S3 with an RS485 interface.
- **iTec Eco:** Separate Write (Beta) integration for the Danfoss DHP-AQ controller family, verified on Thermia iTec Eco 5, Eco 8 and **Thermia iTec ECO Total HQ** (see [iTec Eco — separate Write Beta](#itec-eco--separate-write-beta) and the [iTec Eco README](Write%20(Beta)/iTec%20Eco/README.md)).

For ATEC, see the separate [Thermia ATEC project](https://github.com/fclauson/Thermia-ATEC-ESP-emulator-of-DCOM).


## Features

### iTec XT/XTR local 1.0.0 — current release

One ESPHome package, with selectable model and profile, local telemetry, controller-confirmed control where supported, and a nine-view Home Assistant dashboard.

**[Download Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml)** · **[Step-by-step installation guide](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md)** · **[Technical documentation](Thermia%20iTec%20XTR/README.md)** · **[Dashboard YAML](Thermia%20iTec%20XTR/dashboard/iTec_XT_XTR_local.yaml)** · **[Changelog and release notes](Thermia%20iTec%20XTR/CHANGELOG.md)**

Download [Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml) into ESPHome. This is the only project YAML you need to copy manually: ESPHome fetches the pinned package, nested YAML includes and C++ headers from GitHub. See the [step-by-step installation guide](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md). Release tag: `itec-xt-xtr-local-v1.0.0`; source ID: `28daefa86f11cb63d34d`. No separate cloud account or HA custom integration is required for the native ESPHome connection.

| Profile | Purpose |
|---|---|
| `passive` (default) | Receive-only observation, without transmitting to the controller |
| `dcm_read_only` | Qualified native synchronization and reads; transmits protocol traffic without intentional parameter changes |
| `write_user` | Supported user-level settings and calendar control; qualified write readiness and deliberate edits required |


Select `heatpump_model: "xt"` or `"xtr"` to match your equipment. Use ESPHome 2026.9.0. Keep the packages and C++ components together. Optional Advanced Energy defaults off; its values are estimates rather than metered energy. The simplified Energy Detail dashboard uses native statistics graphs; Performance uses native history graphs. The full template also uses documented custom frontend resources and must be mapped to your HA entity IDs.

**Validation:** all 16 configuration cases and 8 target builds passed. XTR Service was locally verified on iTec XTR M 3N / CM930 2.4.2 (4 December 2026), including retained-session OTA recovery, current settings, calendar and extended Service refresh, alarm refresh and selected controller-confirmed writes. XT is target-compiled only; no claim of cold-start qualification on this exact build or compatibility with every controller variant.

Previous standalone Passive 1.1, DCM Read Only 1.0, Write User 1.1 and Service 1.0 files are preserved byte-for-byte in [archive/](Thermia%20iTec%20XTR/archive/). The original commit history remains available. Old unpinned file URLs need updating to their new archive paths; existing pinned commits remain valid.

### Monitoring

Supported telemetry in the underlying development includes:

- Outdoor and indoor temperatures
- Room temperature setpoint
- Heating supply and model-specific return temperatures
- Domestic hot water temperature
- Heating curve and related settings
- Compressor frequency and electrical current
- Fan speed
- Condenser temperatures
- Compressor discharge temperature
- High-pressure readings
- Expansion valve information
- Operating and controller status
- Communication and bus-health diagnostics

Some values depend on the heat pump configuration, available bus messages and firmware variant.

### Local integration

- Direct RS485 communication
- ESPHome-based firmware
- Native Home Assistant API integration
- No Thermia cloud account required
- Modbus RTU-like frame decoding with CRC validation
- Passive monitoring option without bus transmission
- Local caching of selected controller settings



## iTec Eco — separate Write Beta

The repository also contains a **separate, experimental ESPHome integration for the Thermia iTec Eco** (Danfoss DHP-AQ controller family): [**Write (Beta) / iTec Eco**](Write%20(Beta)/iTec%20Eco/). This is **not** the iTec XTR Write User 1.1 firmware: the Eco profiles emulate the local **`0x0A` room sensor**, rather than providing the XTR's native DCM Write User control path.

The iTec Eco beta provides a Home Assistant room thermostat (`climate`), indoor-temperature input, bidirectional room-setpoint requests and a one-shot domestic hot-water **top-up** control. The profiles also expose relevant controller settings and diagnostics, including two-pump telemetry (`A80F` condenser pump + `A810` heating circulation pump), `0.1 °C` condenser/refrigerant sensors, return water / ΔT, defrost detection (`0x1E:0015 & 0x04`), and flash persistence for `0x0F` settings pages. Three standalone YAML options are available:

- **[Standard room sensor profile](Write%20(Beta)/iTec%20Eco/thermia_itec_eco_waveshare_room_sensor_v01.yaml):** `0x0A` room-sensor emulation with temperature, setpoint and top-up functions.
- **[Extended `0x0F` ACK profile](Write%20(Beta)/iTec%20Eco/thermia_itec_eco_waveshare_room_sensor_0f_ack_v01.yaml):** the same room-sensor features plus optional `0x0F` Online/DCM transport acknowledgements and `0x0708` idle replies. These acknowledgements do **not** imply a complete Thermia Online authentication or cloud session.
- **[Bus logger profile](Write%20(Beta)/iTec%20Eco/thermia_itec_eco_waveshare_bus_logger_v01.yaml):** diagnostic variant of the extended `0x0F` ACK room-sensor profile with register-change and `0x1E` block logging enabled for reverse-engineering captures.

The emulation is designed to fail closed: the standard room-sensor response switch starts **OFF**, stale room-temperature input stops responses via a watchdog, and detection of a physical room sensor on the same bus blocks emulated replies. The extended profile adds a guard for an existing `0x0F` peer. The YAML source identifies **iTec Eco 5, Eco 8 and iTec ECO Total HQ** as tested targets; **other Eco and XTR configurations are not automatically interchangeable**.

For configuration, supported entities, hardware connections, safeguards and attribution, consult the [**iTec Eco README**](Write%20(Beta)/iTec%20Eco/README.md). The hardware and installation guide for XT/XTR describes the **iTec XTR M** reference setup.

## Hardware requirements

The reference gateway is the [Waveshare ESP32-S3-RS485-CAN](https://www.waveshare.com/esp32-s3-rs485-can.htm), powered separately via USB. See the [complete hardware list](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md#1-requirements).

### Wiring

Follow the [RJ45 pinout verification](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md#8-identify-the-rs485-connections) and [RS485 wiring instructions](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md#9-connect-the-esp32-to-the-heat-pump) for the reference installation. The RJ45 connector also carries 12 V; verify the pinout before connecting the gateway.

## Installation guide

**[Start here: step-by-step ESPHome installation guide](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md)**

The guide covers hardware, firmware download, model and profile selection, secrets, first USB flash, Home Assistant discovery, wiring, passive monitoring, optional native communication and user controls, energy monitoring and troubleshooting.

For pinned package details, alternative local builds, advanced substitutions, upgrades and validation scope, see the [technical documentation](Thermia%20iTec%20XTR/README.md).

## Starting DCM session

Follow the [optional native communication procedure](Thermia%20iTec%20XTR/INSTALLATION_GUIDE.md#11-enable-native-communication-optional) after verifying passive monitoring. For detailed diagnostics, qualified write readiness and rollback, refer to [commissioning and native readiness](Thermia%20iTec%20XTR/README.md#commissioning-and-native-readiness) and [operation, abort and rollback](Thermia%20iTec%20XTR/README.md#operation-abort-and-rollback).

## Supported hardware

### Heat pump

| Component | Tested XT/XTR configuration | Tested iTec Eco configuration |
|---|---|---|
| Manufacturer | Thermia | Thermia |
| Models | iTec XTR M 3N (Total Compact) | iTec Eco 5, Eco 8, iTec ECO Total HQ |
| Controller generation | Pre-Genesis / CM930 2.4.2 | Danfoss DHP-AQ controller family |
| Communication | Internal RS485 bus | Internal RS485 bus (`0x0A` + passive/`0x0F`) |

XT is selectable and target-compiled, but has not been locally verified. Other Thermia iTec XT/XTR models and older Danfoss-derived platforms may share parts of the protocol; compatibility has not been established for every model or controller firmware.

This project should not be assumed compatible with the newer Thermia Genesis platform.

## Home Assistant integration

The ESP32 connects to Home Assistant through the native ESPHome API.

Once correctly configured and running, the gateway can expose supported heat pump sensors and diagnostic information as Home Assistant entities.

The integration supports local dashboards, history, automations and validated user-level control on the tested XTR M using the appropriate profile, without relying on Thermia Online. See the [dashboard and entity-prefix instructions](Thermia%20iTec%20XTR/README.md#home-assistant-dashboard). The optional nine-view template requires installation-specific entity mapping. Energy Detail is entirely native; install the listed frontend resources for the other views.

The exact entity list depends on the chosen YAML configuration and the information available from the heat pump.

## Protocol research

The Thermia iTec XTR uses a proprietary communication architecture built around Modbus RTU-like messages.

Development has identified several communication addresses and their likely roles.

| Address | Observed role |
|---|---|
| `0x02` | Main controller state and communication |
| `0x06` | Expansion/accessory interface |
| `0x0A` | Room sensor communication |
| `0x0F` | Controller settings and state blocks |
| `0x1E` | Outdoor-unit communication and telemetry |

A substantial portion of the monitoring protocol has been mapped through real bus captures and controlled experiments.

The original Thermia Connect firmware is also being studied to understand native initialization, synchronization, polling, session management and recovery behaviour.

Not every observed register or message has a confirmed meaning.

## Safety and limitations

This is an independent reverse-engineering project, not an official Thermia product.

Communication with the internal bus can potentially interfere with normal heat pump operation if implemented incorrectly.

The project distinguishes passive monitoring, native protocol responses and controller parameter writes.

**iTec XT/XTR local 1.0** defaults to passive. The Write User profile enables supported deliberately initiated user settings within the qualified scope; Service is expert-only with separate permission. Automatic parameter writes and automatic clock sync remain disabled by default. A confirmed transport response alone does not prove the controller applied a new value. See the [release-specific safeguards](Thermia%20iTec%20XTR/README.md#operation-abort-and-rollback).

The integration is intended to preserve the heat pump's own controller logic, interlocks and safety mechanisms rather than bypass them.

Use at your own risk.

## Related projects and acknowledgements

Special thanks to [Piotr Romanowski](https://github.com/piotr-romanowski) for his independent [`thermia-bus-sniffer`](https://github.com/piotr-romanowski/thermia-bus-sniffer) project and valuable protocol research on related Thermia/Danfoss hardware.

A big thank you also goes to **everyone who contributed to this project by sharing logs, bus recordings, protocol captures, technical findings and feedback**. These contributions have been incredibly valuable in understanding the Thermia communication protocol, comparing behaviour across different heat pump models and moving the project forward.

### Related projects

- [Thermia ATEC — ESP Emulator of DCOM](https://github.com/fclauson/Thermia-ATEC-ESP-emulator-of-DCOM) by fclauson
- [Thermia Bus Sniffer](https://github.com/piotr-romanowski/thermia-bus-sniffer) by Piotr Romanowski
- [Thermia Home Assistant Integration](https://github.com/klejejs/ha-thermia-heat-pump-integration)
- [Thermia Online vs. Direct Modbus — Discussion #143](https://github.com/klejejs/ha-thermia-heat-pump-integration/discussions/143)

### Tools and platforms

- [ESPHome](https://esphome.io/)
- [Home Assistant](https://www.home-assistant.io/)

## Disclaimer

This project is not affiliated with, endorsed by or supported by Thermia, Danfoss or their related companies.

Thermia and Danfoss are trademarks of their respective owners.

---

**Development platforms:** Thermia iTec XTR M / Total Compact · Thermia iTec Eco (Eco 5, Eco 8, Total HQ)  
**Integration:** ESP32-S3 · ESPHome · Home Assistant  
**Repository:** [ryckema/Thermia_itec](https://github.com/ryckema/Thermia_itec)
