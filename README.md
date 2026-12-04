# Thermia iTec XT/XTR — ESPHome & Home Assistant

Local monitoring and control of Thermia iTec XT/XTR heat pumps using ESP32, ESPHome and Home Assistant.

This project provides a local, cloud-independent integration for Thermia iTec XT/XTR heat pumps by communicating directly with the heat pump's internal RS485 bus.

The integration is developed and tested on a Thermia iTec XTR M with Total Compact indoor unit, using an ESP32-S3 with an RS485 interface. For ATEC, see the separate [Thermia ATEC project](https://github.com/fclauson/Thermia-ATEC-ESP-emulator-of-DCOM).


## Features

### iTec XT/XTR local 1.0.0 — current release

One ESPHome package, with selectable model and profile, local telemetry, controller-confirmed control where supported, and a nine-view Home Assistant dashboard.

**[Download Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml)** · **[Installation and configuration](Thermia%20iTec%20XTR/README.md)** · **[Dashboard YAML](Thermia%20iTec%20XTR/dashboard/iTec_XT_XTR_local.yaml)** · **[Release notes](Thermia%20iTec%20XTR/RELEASE_NOTES.md)** · **[Changelog](Thermia%20iTec%20XTR/CHANGELOG.md)**

Download [Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml) into ESPHome. This is the only project YAML you need to copy manually: ESPHome fetches the pinned package, nested YAML includes and C++ headers from GitHub. See the [installation guide](Thermia%20iTec%20XTR/README.md#recommended-pinned-git-package). Release tag: `itec-xt-xtr-local-v1.0.0`; source ID: `28daefa86f11cb63d34d`. No separate cloud account or HA custom integration is required for the native ESPHome connection.

| Profile | Purpose |
|---|---|
| `passive` (default) | Receive-only observation, without transmitting to the controller |
| `dcm_read_only` | Qualified native synchronization and reads; transmits protocol traffic without intentional parameter changes |
| `write_user` | Supported user-level settings and calendar control; qualified write readiness and deliberate edits required |
| `service` | Expert installer-level functions, separately enabled and subject to model, session, source and range guards |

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

The iTec Eco beta provides a Home Assistant room thermostat (`climate`), indoor-temperature input, bidirectional room-setpoint requests and a one-shot domestic hot-water **top-up** control. The profiles also expose relevant controller settings and diagnostics. Two standalone YAML options are available:

- **[Standard room sensor profile](Write%20(Beta)/iTec%20Eco/thermia_itec_eco_waveshare_room_sensor_v01.yaml):** `0x0A` room-sensor emulation with temperature, setpoint and top-up functions.
- **[Extended `0x0F` ACK profile](Write%20(Beta)/iTec%20Eco/thermia_itec_eco_waveshare_room_sensor_0f_ack_v01.yaml):** the same room-sensor features plus optional `0x0F` Online/DCM transport acknowledgements and `0x0708` idle replies. These acknowledgements do **not** imply a complete Thermia Online authentication or cloud session.

The emulation is designed to fail closed: the standard room-sensor response switch starts **OFF**, stale room-temperature input stops responses via a watchdog, and detection of a physical room sensor on the same bus blocks emulated replies. The extended profile adds a guard for an existing `0x0F` peer. The YAML source identifies iTec Eco 5 and Eco 8 as tested targets; **other Eco and XTR configurations are not automatically interchangeable**.

For configuration, supported entities, hardware connections, safeguards and attribution, consult the [**iTec Eco README**](Write%20(Beta)/iTec%20Eco/README.md). The hardware and installation steps below primarily describe the **iTec XTR M** setup.

## Hardware requirements

You only need a few inexpensive components to get started.

### What you'll need

| Component | Description |
|---|---|
| ESP32 board | [Waveshare ESP32-S3-RS485-CAN](https://www.waveshare.com/esp32-s3-rs485-can.htm) |
| RJ45 breakout | RJ45 male to 8-pin screw-terminal adapter |
| Wires | Two short wires for RS485 A and B |
| Power supply | USB cable and compatible USB charger |
| Multimeter | Recommended for verifying the electrical connections |

The **Waveshare ESP32-S3-RS485-CAN** is the board used for this project. It combines an ESP32-S3 microcontroller, Wi-Fi connectivity and an integrated RS485 interface.

No separate RS485-to-USB converter or additional microcontroller is required.

You can use a stripped Ethernet/UTP cable instead of an RJ45 breakout adapter, but I recommend the breakout adapter. It makes the wiring cleaner and easier to verify or change.

### Wiring

The following connections are used for the Thermia iTec XTR M:

| Thermia RJ45 pin | Signal | Waveshare connection |
|---|---|---|
| Pin 1 | RS485 A (+) | A |
| Pin 3 | RS485 B (−) | B |

Only these two communication wires are required for this setup.

The ESP32 is powered separately through USB.

**Important:** The RJ45 connector also carries power. Do not connect the heat pump's power supply pins directly to the Waveshare RS485 terminals.

I strongly recommend using a multimeter to verify the electrical connections before connecting the Waveshare.

## Installation guide

### Step 1 — Prepare your hardware

You will need:

- Waveshare ESP32-S3-RS485-CAN
- RJ45 male to 8-pin breakout adapter
- Two short wires
- USB cable and USB power supply
- Multimeter (recommended)

For initial setup, leave the Waveshare disconnected from the heat pump.

### Step 2 — Install ESPHome

The validated release uses ESPHome **2026.9.0**. ESPHome is used to compile and upload the firmware to the Waveshare ESP32.

You can use ESPHome through Home Assistant or a standalone ESPHome installation.

Visit [esphome.io](https://esphome.io/) for installation instructions.

If you're already running Home Assistant, using the ESPHome Device Builder is generally the easiest option.

### Step 3 — Download the firmware

Download [Thermia.yaml](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml) or copy its contents into your ESPHome device configuration. ESPHome downloads the complete source package automatically; no manual copying of packages or components is needed. See the [iTec XT/XTR local 1.0 installation guide](Thermia%20iTec%20XTR/README.md). The [archived releases](Thermia%20iTec%20XTR/archive/) remain available for rollback.

### Step 4 — Configure ESPHome

Follow the [installation guide](Thermia%20iTec%20XTR/README.md) to configure Thermia.yaml, select model/profile and configure the required local secrets: `wifi_ssid`, `wifi_password`, `thermia_api_encryption_key`, `thermia_fallback_password`. Preserve the existing device identity, secrets, GPIO wiring and NVS when upgrading. Start passive when commissioning a different installation. Validate the configuration and compile before flashing. Do not publish your credentials.

### Step 5 — Flash the ESP32

Connect the Waveshare ESP32-S3-RS485-CAN to your computer using a USB data cable.

In ESPHome:

1. Select the device and open its configuration.
2. Compile the firmware.
3. Choose the USB installation method.
4. Flash the firmware to the ESP32.
5. Verify that the device connects to Wi-Fi.

The first upload is typically performed over USB. Subsequent updates can be installed through ESPHome OTA.

### Step 6 — Verify the Thermia RJ45 pinout and connect the gateway

Before connecting the Waveshare board to your Thermia heat pump, I strongly recommend checking the electrical pinout of the Thermia RJ45 communication port using a multimeter.

**Expected RJ45 pinout**

| RJ45 pins | Expected function |
|---|---|
| 1 + 2 | RS485 A |
| 3 + 4 | RS485 B |
| 5 + 6 | Ground / reference (GND) |
| 7 + 8 | +12 V supply |

**How to check with a multimeter**

1. Leave the Waveshare disconnected and keep the Thermia powered so the port voltages can be measured.
2. Set your multimeter to **DC voltage (V⎓)**, with a range of at least 20 V.
3. Using the RJ45 breakout adapter, place the black probe on pin 5 (expected GND).
4. Measure pin 7 with the red probe. You should expect approximately **+12 V DC**.
5. Measure pins 1 and 3 separately relative to pin 5. These are expected to carry RS485 data signals, generally measuring **around 4 V DC**.
6. Optionally measure between pins 1 and 3 to check for a differential RS485 voltage.

RS485 voltage readings depend on bus activity and biasing, so there is no single guaranteed voltage to expect on the data pins. A multimeter can help identify the power and reference connections, but cannot conclusively determine the RS485 A/B polarity.

**Do not connect the Waveshare if your measurements contradict the expected pinout.** Avoid accidentally bridging adjacent RJ45 terminals with the multimeter probes.

Once verified, connect:

- Thermia RJ45 pin 1 → Waveshare RS485 A
- Thermia RJ45 pin 3 → Waveshare RS485 B

Leave all other RJ45 pins unconnected to the Waveshare and power it separately using USB.

The ESP32 should now begin receiving communication from the heat pump.

### Step 7 — Add the device to Home Assistant

With the Waveshare connected to your Wi-Fi network, Home Assistant should be able to discover it through the ESPHome integration.

If automatic discovery doesn't work:

1. Open **Settings → Devices & services** in Home Assistant.
2. Add the ESPHome integration.
3. Enter the device's IP address or hostname.
4. Complete the connection using the configured API encryption key.

Once connected, the available Thermia sensors should appear as Home Assistant entities.

The exact number of sensors depends on the firmware variant and the data available on the bus.

## Starting DCM session

Active profiles transmit protocol traffic and require native session qualification before reads or writes. Keep the normal authorized bus topology and do not use a second competing active DCM peer. Verify native session, current configuration freshness, and write readiness before editing a setting. On the qualified XTR route, Write User readiness may be established automatically after synchronization; this does not change a setting. Service permission is separate and starts off. Retained-session recovery after OTA is locally verified on the documented XTR installation. The controller must confirm settings; a transport ACK alone is not proof of a parameter change.

Use the existing Start or Recover Native Session action when appropriate, and ABORT Native Session or ABORT Service Write if behavior is unexpected. ABORT does not undo already accepted settings. See the [installation guide](Thermia%20iTec%20XTR/README.md) for operation, guards and rollback. Cold controller startup was not repeated for this exact release; do not repeatedly restart the controller or bypass protections.

## Supported hardware

### Heat pump

| Component | Tested configuration |
|---|---|
| Manufacturer | Thermia |
| Outdoor unit | iTec XTR M 3N |
| Indoor unit | Total Compact |
| Controller generation | Pre-Genesis / CM930 2.4.2 |
| Communication | Internal RS485 bus |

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

**Development platform:** Thermia iTec XTR M / Total Compact  
**Integration:** ESP32-S3 · ESPHome · Home Assistant  
**Repository:** [ryckema/Thermia_itec](https://github.com/ryckema/Thermia_itec)
