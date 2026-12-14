#pragma once
// Compile-time configuration check only. No runtime or protocol logic.
#ifndef THERMIA_HA_MODEL_SELECTED
#error "Thermia: missing model selection build flag. Use the complete supplied YAML and package."
#elif THERMIA_HA_MODEL_SELECTED != 1
#error "Thermia: select your heat pump in substitutions (set at least one show_* model flag to true)."
#endif

#ifndef THERMIA_COMPOSED_MODEL_MASK
#error "Thermia: use the composed Core 0.5 YAML."
#endif
#if !defined(THERMIA_MODEL_MASK) || THERMIA_MODEL_MASK != THERMIA_COMPOSED_MODEL_MASK
#error "Thermia: model flags changed; re-run compose_profiles.py before compiling."
#endif
