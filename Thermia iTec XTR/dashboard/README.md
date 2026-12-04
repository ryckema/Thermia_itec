# Thermia iTec XT/XTR — Home Assistant dashboards

Two alternatives for the local Thermia iTec integration. Both use the entities exposed by the compatible ESPHome firmware; neither dashboard communicates directly with the heat pump or installs firmware.

## Choose a dashboard

| Dashboard | Description | Extra frontend dependencies |
| --- | --- | --- |
| [Vanilla](iTec_XT_XTR_local_vanilla.yaml) | Native Home Assistant cards, compact tiles, temperature trends, history graphs and profile-aware controls. Recommended for a straightforward installation. | None |
| [Enhanced](iTec_XT_XTR_local.yaml) | Richer visual layout, animated system overview, advanced graphs and dynamic entity lists. | Five HACS frontend packages (see below) |

Both include Overview, Controls, Service, Schedule, Energy, Energy detail, Performance, Alarms and Diagnostics. Visibility depends on the available firmware profile and entities. The vanilla alternative uses native representations rather than reproducing every enhanced visualisation exactly.

## Requirements

- Home Assistant with a recent frontend supporting Sections views, heading cards, tile features, card visibility conditions and native history/statistics cards. An exact minimum Home Assistant version has not been established.
- The compatible local Thermia ESPHome firmware, already connected to Home Assistant through the ESPHome integration.
- The matching firmware entities must be present. The dashboards are intended for the Core 1.0 generation and use the firmware metadata and profile-aware entity layout; older firmware may not expose all required entities.
- Enable the relevant disabled-by-default diagnostic, energy or schedule entities if you want to use those sections and your firmware provides them.
- Home Assistant Recorder/history for historical graphs, and eligible statistics-enabled sensors for statistics graphs.

No additional ESPHome firmware, Home Assistant helpers, external electricity meters or cloud account are installed by these dashboard YAML files. Some measurements depend on what the firmware and installation actually expose.

### Enhanced dashboard: HACS frontend packages

Install [HACS](https://www.hacs.xyz/) if necessary, then install the following frontend repositories via HACS:

| Package | Used for |
| --- | --- |
| [Mushroom](https://github.com/piitaya/lovelace-mushroom) | Status chips, template cards and input controls |
| [Button Card](https://github.com/custom-cards/button-card) | Composite cards and custom visualisations |
| [ApexCharts Card](https://github.com/RomRider/apexcharts-card) | Advanced charts |
| [Auto Entities](https://github.com/thomasloven/lovelace-auto-entities) | Dynamic entity lists |
| [Card Mod](https://github.com/thomasloven/lovelace-card-mod) | Custom styling |

These are frontend extensions, not Supervisor add-ons. Confirm the resources are loaded in Home Assistant and refresh the browser after installation. No separate theme is required.

### Vanilla dashboard

No HACS, custom cards, custom JavaScript, Card Mod or additional helpers are required. The dashboard uses Home Assistant's built-in cards and Markdown/Jinja templating. If you already have HACS installed, you do not need to uninstall it.

## Installation

1. Choose one of the YAML files above. Open it on GitHub and select **Raw** or **Download raw file**.
2. In Home Assistant, go to **Settings → Devices & services → ESPHome** and open your Thermia device. Check the actual entity IDs, not just the friendly name.
3. Open the downloaded YAML in a text editor. Replace **every** occurrence of `thermia_itec_xtr_` with your own device's entity prefix, including the trailing underscore. Leave the domain (e.g. `sensor.` or `binary_sensor.`) and the rest of each entity ID unchanged. If your entity IDs were individually renamed, adjust those separately.
4. Go to **Settings → Dashboards → Add dashboard** and create a new dashboard from scratch. Open it, enter edit mode, open the three-dot menu and select **Raw configuration editor**.
5. Replace the entire dashboard configuration with the edited YAML and save. This is a complete dashboard, not a single card configuration. Keeping the existing dashboard separately makes it easy to compare and roll back.
6. Verify that the Overview shows the correct firmware profile, live values and bus status before using any controls.

For example, if your actual metadata entity is `sensor.my_heat_pump_diagnostic_firmware_profile`, replace `thermia_itec_xtr_` with `my_heat_pump_` throughout the YAML.

## Firmware profiles and controls

The firmware profile is detected using four metadata entities:

- `sensor.thermia_itec_xtr_diagnostic_firmware_profile`
- `sensor.thermia_itec_xtr_diagnostic_heat_pump_model`
- `sensor.thermia_itec_xtr_diagnostic_firmware_version`
- `sensor.thermia_itec_xtr_diagnostic_firmware_build`

The expected profiles are `passive`, `dcm_read_only`, `write_user` and `service`. The current profile-specific layout is qualified for the `xtr` model. XT presentation has not been locally validated.

The dashboard does not enable writes or change firmware safeguards by itself. Only use controls supported by your installed firmware and explicitly enabled for your installation. Existing confirmation dialogs and firmware-side write permissions remain relevant. A dashboard visibility condition is not an access-control boundary. Do not remove profile or freshness checks to expose unsupported controls.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| Firmware metadata unavailable / unsupported | Check the actual entity prefix and the four metadata sensor values. The vanilla dashboard reports matching firmware entities when it cannot identify its expected device. |
| Most values are unavailable | Check that the selected ESPHome device is online, the bus is healthy and entity IDs match. Do not assume missing/stale values represent zero or an alarm-free state. |
| Entity not found | Check for renamed or disabled entities, and whether the current firmware/profile provides the requested feature. |
| Custom element doesn't exist | Enhanced version only: check all five HACS frontend packages and their resources, then refresh the browser. |
| Empty history or energy graphs | Check Recorder, eligible statistics sensors and available history; newly added entities may need time to accumulate data. |
| Controls or service sections hidden | Check the firmware model/profile and the existing enablement and session conditions. Not every profile supports every control. |

To locate the firmware metadata and determine the prefix, paste this in **Developer tools → Template**:

```jinja
{% for s in states.sensor %}
  {% if s.entity_id.endswith(('_diagnostic_firmware_profile', '_diagnostic_heat_pump_model', '_diagnostic_firmware_version', '_diagnostic_firmware_build')) %}
{{ s.entity_id }} = {{ s.state }}
  {% endif %}
{% endfor %}
```

If several Thermia devices appear, select the correct device before replacing the prefix. The dashboard does not automatically redirect controls to another detected device.

## Validation status

- Enhanced: existing XTR dashboard; XT presentation is not locally validated.
- Vanilla v1.3: derived from the existing dashboard. YAML and Markdown/Jinja syntax were checked offline, all nine views retained, and the original explicit button actions and confirmations preserved. The earlier vanilla v1.2 was displayed on an XTR with Core 1.0.0 / Service; the revised v1.3 visual layout and other profiles have not yet been confirmed live. XT compatibility is not claimed.
- Native charts, schedule presentation and performance tables differ visually from the enhanced version. Individual entity availability and the dynamically derived comfort-setting entity IDs should be checked against the installed firmware.

For firmware installation and supported hardware, refer to the [project documentation](../../README.md).
