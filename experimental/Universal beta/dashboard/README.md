# Universal 1.1.0 Experimental — dashboards

Choose **one** dashboard YAML. Both use standard top tabs: Overview, Write User, Schedule, Alarms, Performance and Diagnostics. They use the firmware profile metadata to adapt content; Home Assistant does not natively hide a view tab based on an entity state. No dashboard assembler, helper navigation cards or local automation scripts are required. No Service write or private energy view is included.

The existing filenames are retained for link compatibility. Both dashboards now include **OEM operating hours** on Performance and **Universal distribution** on Diagnostics. Enable the five optional OEM hour sensors in Home Assistant if you want to display them; unavailable rows are hidden. The original Core 1.0 profile metadata is intentionally retained alongside the new distribution label.

## Which dashboard?

| | Enhanced | Vanilla |
|---|---|---|
| File | `Thermia_Control_Center_1.0_PUBLIC_Enhanced.yaml` | `Thermia_Control_Center_1.0_PUBLIC_Vanilla.yaml` |
| Cards | HACS frontend resources + built-in cards | Built-in Home Assistant cards only |
| Hydraulic visualization | Animated XTR overview; native cards for other models | Standard entity cards and history graphs |
| Model scope | All six model selections; XTR visual layout, shared availability-filtered sections for other models | All six model selections; model/profile and availability-filtered |
| Profile scope | Passive, DCM Read Only, Write User | Same |

## Enhanced frontend requirements

Install these frontend resources using [HACS](https://hacs.xyz/) or their documented manual installation procedure. They are **frontend integrations/cards, not Home Assistant OS add-ons**. All five are required for the enhanced layout:

| Resource | Purpose | Installation |
|---|---|---|
| Mushroom | Chips, select and template cards | [Repository](https://github.com/piitaya/lovelace-mushroom) |
| Button Card | Hydraulic overview and custom tiles | [Repository](https://github.com/custom-cards/button-card) |
| Auto Entities | Available-entity lists | [Repository](https://github.com/thomasloven/lovelace-auto-entities) |
| ApexCharts Card | Trend charts | [Repository](https://github.com/RomRider/apexcharts-card) |
| Card Mod | Styling | [Repository](https://github.com/thomasloven/lovelace-card-mod) |

Vanilla requires none of these. It uses standard Sections, Entities, conditional rows, Markdown and history graph cards. No HACS installation is needed for Vanilla.

## Installation

1. Install the selected public firmware and add the ESPHome device to Home Assistant. Wait for the firmware metadata and runtime entities to appear.
2. In HA, go to Settings > Dashboards, create an empty dashboard and open it. Enter Edit dashboard > Raw configuration editor. Paste the entire chosen YAML file, replacing the empty dashboard configuration. Save. Do not paste the whole file into a single card editor.
3. The included entity IDs use the default prefix `thermia_itec_` (ESPHome `device_name: "thermia-itec"`, `friendly_name: "Thermia iTec"`). This prefix is the same for all six model selections. **Existing installations:** preserve your old device name and friendly name when upgrading; change the dashboard prefix to match your existing entity registry instead of renaming the device. If your HA registry uses another prefix, replace that prefix throughout the selected YAML with your actual device entity prefix before pasting. E.g. if Developer Tools > States shows `sensor.my_heat_pump_diagnostic_firmware_profile`, use `my_heat_pump_`. Existing registry IDs or collision suffixes may need individual remapping. The configured model metadata is not the same as the observed hardware identity.
4. Check Overview and Diagnostics first. If enhanced cards show a missing custom element, verify frontend resources and reload the browser. Enable optional diagnostic entities only as needed. Profile-specific tabs stay visible but unsupported cards are hidden or a notice is displayed. Firmware guards remain authoritative regardless of dashboard content.

Official HA references: [Dashboards](https://www.home-assistant.io/dashboards/), [Conditional card](https://www.home-assistant.io/dashboards/conditional/), [Entities card](https://www.home-assistant.io/dashboards/entities/).

The original 1.0.0 files were parsed offline and checked with simulated entity availability for all 18 model/profile combinations. All six tabs have content or a profile notice. Enhanced retains the XTR-specific visual sections; the other families use shared native cards with their model-specific OEM sources. Vanilla is built-in only. The six existing Community Test Mode user-setting controls are visible only with Write User and Community Test Mode enabled. Configuration guards remain authoritative. Live HA rendering and physical operation on other models have not been verified.

The 1.1.0 additions were structurally checked only; live rendering and a complete new simulation remain pending.
