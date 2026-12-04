#pragma once
// Compile-time configuration check only. No runtime or protocol logic.
#ifndef THERMIA_HA_MODEL_SELECTED
#error "Thermia: missing model selection build flag. Use the complete supplied YAML and package."
#elif THERMIA_HA_MODEL_SELECTED != 1
#error "Thermia: select your heat pump in substitutions (set at least one show_* model flag to true)."
#endif

#ifndef THERMIA_COMPOSED_MODEL_MASK
#error "Use iTec XT/XTR local 1.0."
#endif
#if !defined(THERMIA_MODEL_MASK) || THERMIA_MODEL_MASK != THERMIA_COMPOSED_MODEL_MASK
#error "iTec XT/XTR local: model flags must match the selected profile."
#endif

#if THERMIA_MODEL_MASK != 8 && THERMIA_MODEL_MASK != 16
#error "iTec XT/XTR local supports only one selected model: xt or xtr."
#endif
