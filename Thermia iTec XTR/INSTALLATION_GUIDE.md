# Thermia iTec XT / XTR – ESPHome Installation Guide

This step-by-step guide explains how to connect your Thermia iTec XT or XTR heat pump to Home Assistant using an ESP32 with an RS485 interface and ESPHome.

The integration runs entirely locally and does not require a Thermia Online account or cloud connection. This guide covers the public Passive, DCM Read Only and Write User profiles. For release details, advanced configuration and compatibility, see the [package documentation](README.md).

The reference installation uses an iTec XTR M 3N with Total Compact indoor unit and CM930 2.4.2 controller. XT has been target-compiled but not locally verified. Compatibility with every model or controller version is not guaranteed.

## 1. Requirements

Before getting started, you will need:

- A [Waveshare ESP32-S3-RS485-CAN](https://www.waveshare.com/esp32-s3-rs485-can.htm) board (the reference hardware)
- An RJ45 male to 8-pin screw-terminal breakout adapter, or a suitable stripped Ethernet cable
- Two short wires for the RS485 connection
- A USB-C data cable and USB power supply
- A multimeter
- A working Home Assistant installation
- A 2.4 GHz Wi-Fi network

The reference board has an integrated RS485 interface; no separate RS485-to-USB converter is required. A breakout adapter makes it easier to verify the wiring.

## 2. Install ESPHome

Install ESPHome Device Builder. This allows you to configure, compile and install the firmware on your ESP32, as well as perform future firmware updates.

The validated firmware release uses ESPHome **2026.9.0**. Installation instructions:

https://esphome.io/install/

Once ESPHome is installed, connect your ESP32 to your computer using a USB-C data cable.

Do not connect the ESP32 to the heat pump yet.

## 3. Download the firmware configuration

Download [Thermia.yaml](Thermia.yaml) from GitHub (click **Download raw file**), or use the [direct download](https://raw.githubusercontent.com/ryckema/Thermia_itec/main/Thermia%20iTec%20XTR/Thermia.yaml).

Open ESPHome Device Builder and select:

**Create Device → Advanced Setup → From File**

Select the downloaded `Thermia.yaml` file.

The required firmware components will automatically be downloaded from GitHub when compiling the firmware. Only this wrapper YAML needs to be downloaded manually; keep its pinned package reference unchanged for the documented release.

## 4. Configure the firmware

Open the device configuration by clicking **Edit** in ESPHome.

### Heat pump model

Select the correct model for your installation.

For the Thermia iTec XTR:

```yaml
heatpump_model: "xtr"
```

For the Thermia iTec XT:

```yaml
heatpump_model: "xt"
```

### Firmware profile

The following profiles are available for general use:

| Profile | Description |
|---|---|
| `passive` | Passively monitors existing heat pump communication without transmitting data. |
| `dcm_read_only` | Enables qualified native communication and access to additional parameters without intentionally modifying settings. |
| `write_user` | Enables supported user settings after write readiness has been established; changing settings requires deliberate user edits. |

For the initial installation, keep:

```yaml
firmware_profile: "passive"
```

You can change the profile later once the connection has been verified. Leave Community Test Mode disabled.

### Hardware configuration

The default GPIO configuration is intended for the Waveshare ESP32-S3-RS485-CAN board:

```yaml
uart_tx_pin: GPIO17
uart_rx_pin: GPIO18
rs485_de_pin: GPIO21
```

If you are using different hardware, verify the board configuration and GPIO assignments before installing the firmware.

## 5. Configure ESPHome Secrets

In the top-right corner of ESPHome Device Builder, click **Secrets**.

This is where we store Wi-Fi credentials and security keys separately from the firmware configuration.

Add the following entries if they are not already present:

```yaml
wifi_ssid: "YOUR_WIFI_NAME"
wifi_password: "YOUR_WIFI_PASSWORD"
thermia_fallback_password: "YourSecurePassword"
thermia_api_encryption_key: "YOUR_GENERATED_KEY"
```

Replace the example values with your own information.

- **wifi_ssid:** The name of your 2.4 GHz Wi-Fi network.
- **wifi_password:** Your Wi-Fi password.
- **thermia_fallback_password:** The password for the temporary Wi-Fi hotspot created by the ESP32 if it cannot connect to your network. Choose a password containing at least 8 characters.
- **thermia_api_encryption_key:** The encryption key used to secure communication between ESPHome and Home Assistant (a base64-encoded 32-byte key).

You can generate an API encryption key here:

https://esphome.io/components/api/

Look for the **Encryption** section and copy the generated key into your secrets.

Save both the secrets and the device configuration. Do not share your credentials or encryption key.

## 6. Install the firmware

Make sure your ESP32 is connected to your computer using USB-C, with the heat pump bus disconnected.

Validate the configuration and compile the firmware in ESPHome. Click:

**Install → Plug into this computer**

Select the USB port to which your ESP32 is connected and follow the installation instructions. Use a browser that supports USB serial installation, such as Chrome or Edge.

The first installation may take several minutes because ESPHome needs to download the required components and compile the firmware.

After installation, the ESP32 will automatically attempt to connect to your Wi-Fi network.

If everything is working correctly, the device should appear as **Online** in ESPHome.

Once connected to Wi-Fi, future firmware updates can be installed wirelessly using OTA (Over-the-Air) updates.

## 7. Add the ESP32 to Home Assistant

In Home Assistant, navigate to:

**Settings → Devices & Services**

Home Assistant should automatically discover the new ESPHome device.

Click **Configure** or **Add** and follow the instructions.

If Home Assistant requests an encryption key, enter the same key you configured under `thermia_api_encryption_key` in ESPHome Secrets.

### Manual configuration

If the device is not automatically discovered:

1. Click **Add Integration**.
2. Search for **ESPHome**.
3. Enter `thermia-itec-xtr.local` (if using the default device name) or the IP address of your ESP32.
4. Use port `6053`.
5. Enter the encryption key when requested.

All available sensors and other entities should now appear in Home Assistant.

Since the ESP32 is not yet connected to the heat pump, many sensors will not display any values. This is normal.

## 8. Identify the RS485 connections

Before connecting the ESP32 to the heat pump, identify the correct RS485 signal wires using a multimeter.

Connect the communication cable to the heat pump, but do not connect it to the ESP32 yet.

On the reference installation, the eight pins have approximately the following voltages:

| RJ45 pin | Expected signal | Example DC voltage relative to GND |
|---|---|---|
| 1 + 2 | RS485 A | Approximately 4 V |
| 3 + 4 | RS485 B | Approximately 3 V |
| 5 + 6 | Ground / reference | GND |
| 7 + 8 | Power supply | Approximately +12 V |

With the heat pump powered and using the breakout adapter, set the multimeter to DC voltage (a range of at least 20 V). Place the black probe on pin 5 (expected GND), verify approximately +12 V at pin 7, then measure pins 1 and 3 separately relative to pin 5.

The main purpose of these measurements is to verify the connector orientation and ensure that the pin numbering is not reversed. Data-pin voltages depend on bus activity and biasing; these example readings are not guaranteed and do not conclusively determine RS485 A/B polarity.

Avoid short circuits between pins while measuring. If your measurements contradict this layout, verify the connector and pinout before proceeding.

## 9. Connect the ESP32 to the heat pump

Once you have confirmed that the pinout matches the reference installation, switch off both the heat pump and the ESP32 before connecting the wires.

Connect the RS485 interface as follows:

| ESP32 RS485 interface | Thermia communication cable |
|---|---|
| A | Pin 1 |
| B | Pin 3 |

These connections must be made to the RS485 interface, not directly to the ESP32 GPIO pins.

Leave the other RJ45 pins unconnected on the reference Waveshare setup. **Do not connect the 12 V supply from the communication cable to the ESP32.**

Power the ESP32 separately using USB-C.

For other RS485 interfaces, check their grounding, isolation and termination requirements. Keep the existing room sensor and normal authorized bus topology.

## 10. Verify passive communication

Switch on the ESP32 and the heat pump.

Once both devices are running, data should start appearing in Home Assistant.

At this stage, the ESP32 is passively listening to the existing communication between the heat pump components.

Depending on your heat pump model and operating state, available data may include:

- Outdoor temperature
- Compressor frequency
- Compressor current
- Condenser inlet and outlet temperatures
- Supply temperature
- Desired supply temperature
- Heat demand
- Circulation pump information
- Domestic hot water temperature
- Operating status
- Defrost status

Not all sensors will necessarily display values immediately.

If no data appears, check the RS485 wiring, GPIO configuration and ESPHome logs before continuing.

## 11. Enable native communication (optional)

Once passive communication has been verified, you can test native communication to access additional data.

Open the firmware configuration in ESPHome and change:

```yaml
firmware_profile: "passive"
```

to:

```yaml
firmware_profile: "dcm_read_only"
```

Alternatively, if you want to use supported user controls later, select `firmware_profile: "write_user"`.

Save the configuration and install the updated firmware using a wireless update.

Do not make parameter changes during initial commissioning. Do not connect a second competing active DCM peer.

### Starting the communication session

Native communication requires a compatible controller and a successfully established communication session. Allow recognition and synchronization to complete and check the native session and data quality diagnostics. If appropriate, use **Configuration | Start or Recover Native Session** once and inspect the resulting status.

On the reference installation, a heat pump restart has also been used to establish a session:

1. Leave the ESP32 connected and powered on.
2. Restart the heat pump using its normal shutdown and startup procedure.
3. Allow the heat pump controller to finish starting up.
4. Check Home Assistant and the ESPHome logs.

On the reference installation, some values on the heat pump display temporarily show zero during startup. After approximately one minute, the values are displayed again.

Once the session has been successfully established and synchronization has completed, additional data and supported settings should become available in Home Assistant.

The exact behaviour may vary depending on the heat pump model and controller firmware. Retained-session recovery after OTA is locally verified on the documented XTR installation; cold controller startup was not repeated for this exact release.

If the session fails or a communication alarm appears, stop the test, record the alarm and ESPHome logs, use **Configuration | ABORT Native Session** if available, disconnect the ESP32 with the equipment powered off, and restore the original configuration.

Do not repeatedly restart the heat pump to force a communication session or bypass controller protections.

## 12. Enable user controls (optional)

The `write_user` profile allows supported user settings to be modified directly from Home Assistant once the installation and write functions have been validated.

Check **Diagnostic | Write Readiness** before editing any setting. Readiness may be established automatically on a qualified XTR route; this does not change a setting. If readiness is disabled and the source is ready, use **Configuration | Enable Write User (Validated Controls)**.

Always verify that a modified setting is correctly reflected on the heat pump controller. A transport ACK alone does not confirm a changed setting. Use **Configuration | Disable Write User** if anything behaves unexpectedly.

If you only want to monitor your heat pump, you can continue using the `passive` or `dcm_read_only` profile.

For more information, see [commissioning and native readiness](README.md#commissioning-and-native-readiness) and [operation, abort and rollback](README.md#operation-abort-and-rollback).

## 13. Energy monitoring

The integration also provides energy and performance monitoring.

Depending on the selected model and available data, this may include:

- Estimated electrical power
- Estimated thermal power
- Estimated energy consumption
- Estimated heat production
- Estimated COP
- Compressor operating hours
- Heating and domestic hot water statistics

Some of these values are calculated estimates rather than direct measurements. Their accuracy depends on the heat pump model, available sensor data and hydraulic configuration. Advanced Energy is optional, disabled by default and intended for the qualified XTR scope; see the [package documentation](README.md#home-assistant-dashboard) for limitations.

For accurate electrical energy consumption, an external energy meter is recommended.

## 14. Home Assistant dashboard

You can create your own Home Assistant dashboard using the available entities or use the [dashboard template](dashboard/iTec_XT_XTR_local.yaml) provided in this repository.

When importing a dashboard template, make sure the entity IDs correspond to those of your own ESPHome device.

See the [dashboard installation and entity mapping instructions](README.md#home-assistant-dashboard) for the required frontend resources and configuration.

## Troubleshooting

If you experience any problems, please provide:

- Your exact Thermia heat pump model and capacity
- The controller firmware version
- The ESP32 and RS485 hardware you are using
- The selected firmware profile
- Relevant ESPHome logs
- Screenshots or photos of the issue

Do not share your Wi-Fi passwords or encryption keys.

The integration is actively being developed, and feedback from different heat pump models and installations is particularly valuable.

## Upgrading an existing installation

Preserve your device name, friendly name, local secrets, API key, verified GPIO wiring and existing NVS. Back up the current YAML and known-good firmware before upgrading. See [upgrade instructions](README.md#upgrade-from-previous-releases) and [archived releases](archive/) for rollback options.
