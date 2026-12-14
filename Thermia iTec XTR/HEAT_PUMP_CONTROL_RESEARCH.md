# Thermia iTec XT/XTR — heat pump control research and digital twin

**Research snapshot: 14 December 2026 | Digital Twin V0.9 | Heating Optimization V0.1**

## 1. Purpose and scope

This report consolidates the empirical reconstruction of the Thermia iTec heat pump's internal control behaviour. The reference installation is an iTec XTR M 3N with Total Compact indoor unit (CM930 2.4.2). The project's local ESPHome integration supplies telemetry through Home Assistant and the internal communication bus.

The objective is a heat-pump-only digital twin and, ultimately, a read-only Home Assistant suggestion engine that explains behaviour and compares settings for fewer unnecessary starts, stable modulation and temperature tracking. Outdoor and room temperatures are external inputs, not predicted variables. There is no building model, electrical power estimate, flow estimate, delivered-energy calculation or COP model.

This document is independent of the production ESPHome firmware. It does not authorize or implement parameter writes, physical bus transmission, protection bypasses or changes to the equipment. All equations below are empirical research models, not recovered OEM regulator source code. ODU means outdoor unit.

### Evidence and confidence

- **OBSERVED:** directly recorded local behaviour, subject to telemetry resolution and coverage.
- **STRONGLY SUPPORTED:** a model or relationship supported by local observations and quantitative tests, not necessarily the exact internal implementation.
- **CANDIDATE / HYPOTHESIS:** an empirical approximation or alternative interpretation.
- **OPEN:** insufficient evidence to identify or validate the behaviour.

Distinguish a replay using measured inputs from an autonomous simulation initialized once. A one-step frequency forecast is not an autonomous forecast. Most telemetry was aligned on a five-second as-of grid; repeated samples are not independent measurements. Development and later test periods are chronologically separated where stated, but much of the same history was reused across research versions. These are not independent multi-installation validation results. MAE means mean absolute error, not a maximum error or confidence interval. Temperatures in differences are in kelvin (K); temperatures themselves are in °C.

## 2. Evidence inventory and research milestones

| Study | Coverage / principal result |
|---|---|
| Heating curve | 2,600 selected observations; 2,376 exact |
| Normal heating stop analysis | 349 complete cycles; 347 regular cycles |
| Autonomous heating validation | 277 cycles (143 development, 134 later test) |
| ODU frequency replay | 5,185 selected regulation moments in V0.5 |
| ODU target V0.6 | 102 periods, 18,282 grid points, 502 half-degree steps |
| Multiple heating cycles V0.7 | 20 non-overlapping two-hour blocks; two additional four-hour blocks |
| DHW V0.1 | 77 complete active periods |
| DHW V0.2 | 47 cycles with target traces; 11,463 grid points |
| DHW V0.3 | 24 normal Eco starts from standby (17 development, seven test) |
| DHW transition | 15 continuous-compressor takeovers; ten detailed Eco transitions |
| Defrost V0.1 | 89 deduplicated status intervals |
| Defrost V0.9 | 78 heating-source cycles (52 development, 26 test) |
| Heating Optimization V0.1 | 2,160 runs: 27 combinations × 20 initial states × four model variants |

These sample sets overlap and must not be added together as a total number of independent cycles. The native stop-capture analysis deduplicated 7,351 unique frames; it is supporting evidence for one detailed local operating sequence, not a universal proof.

## 3. Heating curve and room compensation

**STRONGLY SUPPORTED empirical model.** Let C be the nominal curve value, O the corrected outdoor temperature, S the desired room temperature, R the measured room temperature, F the room factor, and Tmin/Tmax the configured water temperature bounds. Apply outdoor calibration to raw temperature only when the input is explicitly uncorrected; do not correct an already corrected OEM reading twice.

The reconstructed base curve and room compensation are:

```text
B = clamp(floor(C - (C - 20) * O / 20), Tmin, Tmax)
room_offset = F * (S - 20) + trunc(F * (S - R))

w_plus5  = clip(min(O/5, (12-O)/7), 0, 1)
w_zero   = clip(1 - abs(O)/5, 0, 1)
w_minus5 = clip(1 - abs(O+5)/5, 0, 1)
local_offset = trunc(c_plus5*w_plus5 + c_zero*w_zero + c_minus5*w_minus5)

system_target = clamp(B + room_offset + local_offset, Tmin, Tmax)
```

Here trunc rounds toward zero, floor rounds down, and the c terms are the three local curve corrections. The formula reproduced 2,376/2,600 observations exactly (91.4%), MAE 0.086 K, and 177/211 unique combinations exactly. This is retrospective accuracy within the observed configurations. Low outdoor temperatures and additional controller variants remain open.

A later optimization dataset of twenty initial states showed a substantially larger absolute curve discrepancy (1.3 K MAE). Consequently the optimization engine anchors sensitivity to the observed target and applies only the difference between candidate and baseline curve calculations. Do not extrapolate the original 91.4% score to every installation or configuration.

## 4. Heat demand, start and stop

### 4.1 Heat-demand PI and compressor request

Use the displayed heating-demand sign convention:

```text
e = T_supply - T_system_target
PID = 5 * e + I
dI/dt ≈ 1.05 * e    (t in minutes)
request when PID <= configured Heating START
```

Negative values indicate heating demand. The standby trajectory test used 266 constant-target periods (114 development, 152 test); MAE was approximately 1.86 PID points. Initialization uses an observed PID and temperature, not future data. The coefficient is estimated primarily from standby; using it during running is an extrapolation.

Of 273 evaluable request transitions, 263 were within 15 s of threshold crossing. Compressor start followed the request after a median 58.3 s; 267/274 start events were within 20 s of the candidate prediction. Minimum off time is not identified; the shortest observed interval was approximately 4 min 45 s.

### 4.2 Startup regimes

Observed on 348/349 cycles: a 40 Hz plateau reached about 40 s after compressor start and held for roughly 40–45 s. A high initial ODU target around 75°C is also observed. In the simplified engine, the initial ramp, normal modulation entry at about 110 s, and Heating Queued OFF at about 90 s are approximations, not exact OEM sequencing.

A major demand-integral reset was observed in 247/274 starts; 27 retained their previous value. The post-plateau frequency direction classified the observed regimes very well retrospectively (down: 242 reset, one retain; up: four reset, 26 retain). This does **not** establish a predictive classifier available before startup. The simulator retains reset as its default and exposes retain as a sensitivity scenario.

### 4.3 Normal heating stop

Among 349 complete cycles, 283 were short (median 22 min 50 s), 64 long (median 31 min 20 s) and two early exceptions. The 347 regular cycles had a final five-minute window at or below 35 Hz. In 61/64 long cycles, stop occurred 300–360 s after the last frequency above 35 Hz. A renewed excursion above 35 Hz interrupted that low-frequency window in observed examples.

The retrospective stop candidate combines two gates:

```text
time since Heating Queued OFF >= 1250 s
AND uninterrupted frequency <= 35 Hz for >= 300 s
predicted observed stop = first eligibility + about 35 s
```

With measured frequency and queue status, the refined V0.2 replay predicted 131/134 later cycles within 60 s; MAE 10.7 s for the 132 evaluable predictions, two missing. This is a conditional replay, not an autonomous forecast. The 35 s term is an empirical timing adjustment, not an identified internal delay.

**Implementation caveat:** the V0.4–V0.7 autonomous heating engine uses both gates shifted to Queued OFF +1285 s and 335 s continuously at or below 35 Hz. This is not mathematically equivalent to a latched eligibility event followed by 35 s. It is retained for consistent comparison of versions, not claimed as OEM logic.

Configured Heating STOP values (+50/+70/+75 in relevant observations) were not reached in 282 selected normal cycles. The setting's separate termination route is therefore unvalidated. Comparing configured startup times of five and six minutes did not distinguish the empirical minimum-run gate. Neither parameter is given an invented effect in the optimizer.

## 5. Outdoor unit control

### 5.1 ODU target controller

The normal heating ODU target is distinct from the system supply target. Local observations indicate half-degree corrections linked to the difference between system target and actual supply. For example, 244/267 selected changes followed the sign of that temperature error. During stable zero error no half-degree corrections were seen over about 6 h 25 min. A simple fixed integrated-error threshold is insufficient to explain all observed changes.

With error defined here in the opposite direction to the heating-demand PI, the two leaky PI candidates are:

```text
e = T_system_target - T_supply
dI/dt = Ki*e - lambda*I        (minutes)
T_ODU_target = T_system_target + Q_0.5(Kp*e + I)
```

Q rounds to the nearest 0.5 K.

| Parameter | Baseline | V0.6 event-timing candidate |
|---|---:|---:|
| Kp | 0.110 | 0.300 |
| Ki per minute | 0.156 | 0.200 |
| lambda per minute | 0.0438 | 0.0200 |
| Integral time constant | 22.8 min | 50 min |

V0.6 used 50 development periods (217 steps) from 28 Nov–1 Dec and 52 later periods (285 steps) from 10–11 Dec. On later data:

| Metric | Baseline | Event timing |
|---|---:|---:|
| Correct-direction events matched within ±30 s | 120/285 | 190/285 |
| Predicted events | 207 | 321 |
| Event F1 | 48.8% | 62.7% |
| 60 s target-change MAE | 0.174 K | 0.140 K |
| Absolute target MAE | 0.229 K | 0.302 K |
| Downstream one-step frequency MAE (614 moments) | 1.974 Hz | 1.818 Hz |

Using the recorded ODU target instead reduces that frequency MAE to 0.977 Hz. The timing candidate improves event recovery at the expense of level accuracy and excess events. It remains optional because it did not improve the complete autonomous heating replay.

### 5.2 ODU frequency modulation

The normal regulation interval is approximately 60 s: 91.8% of 7,720 observed intervals fall between 55 and 65 s; 18 native intervals average 59.996 s.

Define E = ODU target - condenser outlet, and dE = change in E since the previous regulation moment. A fitted discrete correction table is:

| dE (K) | Frequency increment (Hz) |
|---|---:|
| <= -0.85 | -10 |
| (-0.85, -0.55] | -9 |
| (-0.55, -0.35] | -5 |
| (-0.35, -0.15] | -2 |
| (-0.15, +0.25] | +1 |
| (+0.25, +0.45] | +4 |
| > +0.45 | +6 |

With measured target, outlet and previous frequency, later event replay gave MAE 0.937 Hz, 282/287 correct directions, 265/287 within 2 Hz; native 18-event replay MAE 0.889 Hz. These are one-step results on selected events, not recursive forecasts.

A smoother incremental model is used by default in the autonomous simulator:

```text
f_next = f + round(8.274 * dE + 0.141 * E)
```

The smoother model is inferior in measured-input one-step replay but better in recursive simulations. Its simulated 15–50 Hz numerical guard is a modelling-domain restriction, **not an OEM compressor limit**. Real DHW frequencies can be substantially higher.

A short thermal-response study found an outlet change of about 0.088 K/Hz (R² 0.909; native approximately 0.100 K/Hz); 152 large selected changes all had the expected sign. About 60% of the response occurred by 20 s, 85% by 30 s, and 95% by 40 s. This feedback can help explain alternating large frequency corrections at an unchanged target, but does not constitute a formal stability analysis.

## 6. Thermal heating and standby models

### 6.1 Normal heating

A first-order empirical hydraulic model, with seconds as the time unit and f in Hz:

```text
dTin/dt = (R + 0.9962 + 0.2843*f - Tin) / 1691.76
dSpread/dt = (0.04196 + 0.10163*f - Spread) / 85.71
Tout = Tin + Spread
dTs/dt = (Tout(t-20) - 0.0965 - Ts) / 26.18
```

Tin and Tout are condenser inlet/outlet; Ts is system supply; R is an external measured room temperature used as an empirical reference, not a building model. With actual frequency input, later MAE was 0.382 K inlet, 0.455 K outlet and 0.497 K supply. The native example gave 0.380/0.394/0.403 K respectively.

An optional target-dependent return variant uses time constant 900 s and equilibrium R + 4.32993614 + 0.13694805*f + 0.43926487*(target-31). It reduced measured-input inlet MAE to 0.351 K but did not solve long-cycle error. A faster spread component improved measured-input replay and worsened autonomous simulation; it was rejected as default.

### 6.2 Standby cooling of the water circuit

Let T0 be the initial supply temperature and R the external room reference. A two-exponential model (t in minutes):

```text
u = max(0, t - 0.69527792)
T = R + (T0-R) * (0.26966773*exp(-3.91771944*u)
                 + 0.73033227*exp(-0.03118401*u))
```

The simpler default for predicting the next start is T = R + (T0-R)*exp(-0.08845138*t). The two-exponential fit had lower temperature MAE (0.377 versus 0.841 K), but the simple model gave better start timing in the corresponding standby test (about 47 versus 53 s MAE). The integrated simulator uses the predicted stop-state temperature and PID, so its next-start errors are larger.

## 7. Autonomous normal-heating performance

Initialize the simulator once at compressor start using observed temperatures, prior outlet history, initial frequency and demand; hold external room and target fixed. No later temperature or frequency is injected.

| Metric, 134 later test cycles | Baseline | V0.6 event-timing |
|---|---:|---:|
| Supply MAE | 0.433 K | 0.428 K |
| Frequency MAE | 3.58 Hz | 3.70 Hz |
| Stop-time MAE | 108.2 s | 113.9 s |
| Stops within ±60 s | 74.6% | 73.1% |
| Long-cycle stop MAE | 562.1 s | 536.8 s |

The earlier V0.1 next-start replay on 107 eligible later cycles gave MAE 147.85 s and 100/107 within five minutes. A fixed historical duration was competitive in stop forecasting. Long cycles remain the dominant weakness. A high-frequency excursion that is missed by the model can shift the predicted stop by several minutes. Retain the baseline default rather than choose by repeatedly reused test data.

### 7.1 Multiple consecutive cycles (V0.7)

The state is passed from heating into standby cooling and then into the next predicted start, using an approximate temperature bridge fitted from 39 prior consecutive training pairs. No measurements are injected after initialization. Twenty non-overlapping later two-hour blocks had 61 observed restarts (excluding the initial observed start).

| Variant | Predicted restarts | Exact block counts | Ordinal matched-start MAE |
|---|---:|---:|---:|
| Baseline/reset | 67 | 14/20 | 275.4 s |
| Event timing/reset | 62 | 17/20 | 266.5 s |
| Double-exponential standby/reset | 64 | 15/20 | 291.8 s |
| Baseline/retain | 79 | 3/20 | 761.4 s |
| Fixed interval of 35 min | 60 | 17/20 | 393.0 s |

All event-timing blocks were within one restart. The fixed interval is competitive on aggregate counts; the twin better tracks individual times, with unmatched events reported separately. Two four-hour blocks (overlapping some two-hour blocks) had 13 observed restarts versus 14 for the baseline and event-timing candidates. No qualifying six-hour or 24-hour block was available. A day-long run is possible as a scenario, not a validated daily prediction.

## 8. Domestic hot water (DHW)

### 8.1 Sensors and demand

The controller reports a main sensor, upper sensor and weighted tank temperature. A candidate weighted integer model is:

```text
Tw = floor(w*Tmain + (1-w)*Tupper)
```

For Eco, the recorded 30% weight reproduced 52/60 unique combinations exactly (86.7%). Applying the same weight to 27 Away combinations reproduced all 27, but does not prove that the controller uses the same setting. Comfort weight was not sufficiently validated.

Ten selected Eco starts with a 47°C start setting had main sensor <=47°C in all ten, while weighted temperature was <=47°C in only one. A main-sensor threshold is therefore a strong **candidate** start condition, not proven sufficient; non-start periods and other priorities remain to be tested.

Of 77 DHW active periods, 38 were recorded Eco, nine Comfort and 30 unknown. Median active duration was 20 min 20 s.

### 8.2 DHW ODU target and frequency

The V0.2 analysis found a temperature-following target in 47 cycles, distinct from the normal heating PI:

```text
T_ODU_target ≈ Tout + 2.0 K   during initial phase
T_ODU_target ≈ Tout + 3.5 K  after approximately 95 s
```

The normal-phase +3.5 K relationship occurred in 90.8% of selected observations. On eight later standalone cycles (1,985 samples), the 95 s candidate achieved MAE 0.025 K using measured outlet, compared with 0.138 K for always +3.5 K. It outperformed 24 and 30 Hz transition thresholds. This concerns published HA target/feedback; a native DHW command capture is still missing.

Typical standalone DHW: initial 40 Hz plateau, 24–30 Hz stabilization, then predominantly positive frequency steps, commonly +5 Hz per minute, reaching about 70–80 Hz. Of 285 selected positive corrections, 211 were +5 Hz; 235 occurred 55–65 s after the preceding grouped change. A simple descriptive frequency profile from four minutes onwards is:

```text
f(t) = min(70, 24 + 5*max(0,(t-395)/60))    (t in seconds)
```

Later MAE 3.69 Hz. The 70 Hz cap is fitted for selected cycles, not a real limit (90 Hz was observed elsewhere). The normal heating low-frequency stop rule does not apply to DHW.

### 8.3 Eco completion

In 34 selected normal Eco cycles with a new transition to displayed weighted temperature 51°C, the candidate DHW OFF time is that crossing plus 90 s. The later 15-cycle test gave MAE 17 s, 12/15 within 30 s and 15/15 within 60 s. This is a conditional prediction, not proof of a 90 s internal timer or a 51°C OEM threshold. Commissioning documentation describes a 52°C Eco stop; internal precision, filtering, and publication delays may explain the apparent discrepancy. Cycles already at 51°C and possible timeout cycles are exceptions.

### 8.4 Autonomous tank and condenser temperatures (V0.3)

Twenty-four normal Eco starts from standby were selected (17 development, seven later test). An empirical condenser curve is fitted from the initial water temperatures; each tank sensor then follows:

```text
T(t) = B + (T0-B)*exp(-t/tau) + k*integral(max(Tout-D,0) dt)
```

Time is minutes. The integral is a temperature exposure term, not energy.

| Coefficient | Main sensor | Upper sensor |
|---|---:|---:|
| B (°C) | 45.851 | 49.942 |
| tau (min) | 2.531 | 10.294 |
| D (°C) | 49.997 | 53.356 |
| k | 0.06011 | 0.09571 |

Both tank sensors respond relatively late in a typical DHW cycle, with an initial main-sensor dip. The fitted condenser profiles use y=b+(y0-b)*exp(-t/tau)+s1*t+s2*max(t-6,0). For inlet the parameters are b=46.69433, tau=19.57191, s1=0.109367, s2=0.372667; for outlet b=55, tau=10.42856, s1=-0.388953, s2=0.957424. Outlet b reached the fit search bound and is descriptive, not a physical equilibrium.

Later autonomous MAE: inlet 0.330 K, outlet 0.562 K, main 0.411 K, upper 0.198 K, combined weighted 0.267 K. Only six of the 24 cycles explicitly recorded the 30% Eco weight, so the remaining 18 assume it. No unobserved draw can be excluded. The frequency trajectory is parallel to, not a causal driver of, this thermal model.

Autonomous stop MAE using both tank sensors was 59.3 s; a direct weighted model gave 56.4 s and a constant development-median duration 55.7 s. Therefore retain the thermal model for state prediction but **no claim of improved duration forecast over a simple baseline**. Comfort/Away operation, hot-water draws, top-up and legionella behaviour remain open.

## 9. Mode transitions and common state (V0.8)

Fifteen DHW periods started during active heating with continuous compressor operation throughout DHW; 14 resumed heating within 120 s. Compressor state must be independent of operating mode. Ten detailed Eco transitions (five development, five later test) show:

- Displayed heating PID stays constant from DHW+120 s until DHW OFF in all ten. First changed PID after DHW OFF is at 105–150 s (median 120 s). Two additional less completely characterized events gave 155 s. This supports holding the displayed demand, not proof that the hidden integral is unchanged.
- ODU target returns to its pre-DHW value in nine of ten (one differs by 1 K). No new 40 Hz startup sequence should be inserted into a continuous compressor run.
- Frequency at +120 s decreases by 12 Hz in seven, 9 Hz in one and is unchanged in two.
- The outlet cools abruptly after approximately 30 s. A short recovery approximation is B=ODU_target_pre-DHW-5.3516, Tout(t)=B+(Tout0-B)*exp(-max(0,t-33.15)/16.345), seconds. Five later cycles gave outlet trajectory MAE 1.66 K, frequency at +120 s MAE 3 Hz and PID-resume timing MAE 16 s.

On five later cases, an inferred retained-integral hypothesis was closer (7.4 PID points MAE) than resetting to zero (25.6). This remains a hypothesis. Hydraulic three-way valve position was not directly observed; refrigerant valve status is not a substitute.

### 9.1 Minimum run timer after DHW

Two clean post-DHW stops occurred at 560 and 805 s, before a fresh 1250 s minimum timer could expire. Heating STOP threshold was not reached. Stops followed the last frequency above 35 Hz by 335 and 340 s. This strongly argues against an unconditional minimum-timer restart and supports reuse of the low-frequency window, with a limited sample.

If A is elapsed time from pre-DHW Heating Queued OFF and D is DHW duration, the two retention hypotheses give remaining minimum time max(0,1250-A-D) or max(0,1250-A). A full reset is a comparator. In the fully observed case (A=900 s, D=2110 s), both retained scenarios predict 800 s to stop against 805 s observed because the low-frequency gate dominates. Elapsed versus paused remains unresolved. Unknown timer origin is not replaced with zero.

### 9.2 Integration boundary

V0.8 combines heating, standalone Eco DHW and mode transitions in one offline engine. Applying the standby DHW model directly to a heating takeover was rejected: five later cases gave 6.33 K outlet MAE, 1.93 K main MAE, 1.13 K upper MAE and 330 s duration MAE (constant duration baseline 278 s).

A recovery bridge estimates the inlet at +120 s as pre-DHW inlet minus 2.3 K and supply as pre-DHW supply plus 4.0 K. Later MAE 0.54 K and 0.40 K respectively; outlet at this boundary remains less accurate (2.90 K). The takeover therefore uses explicit supplied duration/end state or an experimental scenario. The entire autonomous combined trajectory is not validated.

## 10. Defrost (V0.9, deliberately limited)

89 unique defrost status intervals (16 Nov–8 Dec), median 345 s, range 95–505 s; 80 heating-source, two tank-source, seven unknown. Observed: compressor stays above zero in all 89, central 40 Hz plateau in 3,709/3,712 samples, fan reaches zero in 82/82 available cases, reported four-way valve switches in 15/15, pump command reaches 100% in 20/20, PID remains unchanged in 87/89.

The median outlet minimum is 22°C and median per-cycle fall 14.6 K. A sequence of 27 closely spaced defrosts had 22 intervals with 35–38 min accumulated compressor running after the prior defrost ended. This suggests an eligibility time plus additional conditions, not a universal trigger. Evaporator-temperature evidence is missing.

A stable 40 Hz phase followed by frequency below 35 Hz is an end indicator: approximate observed status OFF +5 s for the direct/preferred status and +25 s for the controller heat-source flag. Later MAE 1.43 s (14/15 predictions available) and 6.91 s (34/34) respectively. The different status publication delays matter. This does not identify the physical termination criterion.

V0.9 adds an externally timed heating-source defrost interruption. 78 eligible cycles, 52 development, 26 test; source-specific median profiles are conditional on known duration.

| Test status source | Active inlet / outlet MAE (K) | Active frequency MAE (Hz) | Recovery inlet / outlet MAE (K) | Recovery frequency MAE (Hz) |
|---|---|---:|---|---:|
| Direct (5 cycles) | 0.96 / 1.49 | 3.92 | 2.56 / 2.20 | 6.92 |
| Controller flag (21 cycles) | 0.49 / 2.07 | 1.67 | 1.19 / 2.65 | 4.87 |

A complete explicit resume state at +120 s is required to continue heating. No autonomous defrost trigger, duration, recovery PID or stop timer is claimed. Defrost minimum-timer alternatives are unvalidated; the default unknown scenario does not predict a stop. Tank-source defrost is out of this simplified model's scope. Further detailed defrost reconstruction is deliberately low priority.

## 11. Active cooling and seasonal operation

Source: iTec XT/XTR commissioning documentation, Connect metadata and local published configuration. No active cooling/queued samples were found in the identified aliases of the available archives, despite a historical counter of 657 cooling hours.

| Setting | Documented default | Local published values |
|---|---:|---:|
| Desired cooling water temperature | 16°C | 18–19°C |
| Outdoor cooling threshold | 25°C | 24–26°C |
| Cooling START (menu convention) | -50 | -45 / -50 |
| Cooling STOP (menu convention) | +30 | +30 / +35 |
| Alternating demand time | 20 min | 20–21 min |
| Room high / low hysteresis | 1 / 1 K | approximately 1 K |
| Heating stop outdoor threshold | 17°C | 17–19°C |

The documentation contains conflicting PID sign conventions. The local service values support the listed menu convention but not the sign or coefficients of the internal cooling PID. The scenario accepts the menu-convention demand as an external input. It deliberately does not reuse heating PI coefficients or forecast cooling frequency, supply trajectory or compressor start.

When enabled, room cooling permission uses high/low thresholds relative to room setpoint (start above setpoint + high hysteresis; stop below setpoint - low hysteresis). The exact equality behaviour and outdoor hysteresis direction are scenario choices. Documented seasonal heating re-enable is 3 K below heating-stop threshold; time filtering remains unknown. Cooling V0.1 is an independent configuration/eligibility module with 24 arithmetic checks, not locally validated active cooling control.

## 12. Smart Grid

The XT installation guide (AWIXT01IG0102, section 6.16, p.55) documents four semantic modes:

| Parameter | Normal | EVU | Comfort | Boost |
|---|---|---|---|---|
| Room target offset | 0 | — | +2 K | +3 K |
| DHW start offset | 0 | blocked | +4 K | +6 K |
| DHW start cap | normal | — | 48°C | 48°C |
| DHW stop | normal | — | 55°C | 60°C |
| Entry top-up | no | no | no | yes |
| Heat production | normal | blocked | allowed | allowed |

The offsets are documented for XT, not verified on XTR. The two sources disagree on contact order: the XT guide identifies 00 Normal, 10 EVU, 01 Comfort, 11 Boost; the XTR distributor technical sheet (IVAR CS 2950/2024, section 3.2 p.25) reverses the single-contact states. Extracted text was available; the latter page image could not be verified. No physical contact mapping is assumed in the scenario module. Local archives contain EVU calendar information, not identified SG1/SG2 status traces.

If SG room target shifts propagate through ordinary room compensation, the heating target can change and the immediate demand change is approximately -5*dTtarget at unchanged integral and supply. This is a scenario, not a proven XTR path. A sample standby simulation (34°C supply, 31°C normal target, room factor 1, PID +5, START -65) predicted next start at 805/415/300 s for Normal/Comfort/Boost. DHW arbitration and integral resets were not simulated. Smart Grid V0.1 passed 15 offline arithmetic tests.

Public references: [XT installation guide p.55](https://www.manualslib.com/manual/3395839/Thermia-Itec-Xt.html?page=55); [XTR technical sheet](https://www.tepelne-cerpadlo-thermia.sk/storage/tepelne-cerpadlo-thermia-itec-xtr-tech-list.pdf). Neither is evidence of locally verified contact behaviour.

## 13. Heating settings optimization V0.1

Twenty non-overlapping historical two-hour blocks (61 observed restarts), 27 settings combinations and four model variants: baseline/event-timing ODU target × reset/retain startup. START delta -10/0/+10, curve delta -1/0/+1, room factor delta -1/0/+1. Of 2,160 runs, 2,106 completed (4,212 simulated hours); 54 incomplete runs are excluded from the conservative candidate comparison. Only 18/27 combinations were complete across all 80 block/model cases.

Same-target START sensitivity, using reset scenarios:

| START delta | Baseline restarts | Event-timing restarts |
|---|---:|---:|
| -10 | 61 | 61 |
| 0 | 67 | 62 |
| +10 | 68 | 67 |

START -10 predicts longer standby, about 15–18 s longer completed cycles and 0.18–0.20 K greater average supply deficit. START +10 predicts more starts and about 0.18–0.21 K less deficit. In retain scenarios the apparent start reduction almost disappears (baseline 79/80 starts and START -10 still 79/80 across the two target models). Hence the magnitude of START sensitivity remains model-dependent.

With unchanged START and reset, curve -1/+1 changes the average target by -0.5/+0.5 K; predicted starts are 65/62 and 63/57 (baseline/event timing). Factor -1/+1 changes the mean target by -1.35/+1.40 K; starts are 60/61 and 58/54. A changed target is not equivalent heat delivery or improved room comfort. These are exploratory counterfactuals, anchored to the observed target, not setting recommendations.

The optimizer compares paired scenario deltas in starts, original-target absolute temperature error and frequency variation, minimizing the worst mean delta across four variants on a Pareto basis. Runtime and completed cycle duration are reported; incomplete trajectories are not counted as successes. Frequency variation is absolute frequency-change sum per running hour, excluding cycle boundaries. Target-changing comparisons are opt-in. No arbitrary weighted score or energy estimate.

**Result:** no alternative START setting dominates baseline on the conservative same-target objectives. Only baseline is on the conservative same-target Pareto front. The evidence supports a tool for identifying trade-offs, not an assertion that any setting is universally optimal. Heating STOP and startup time are outside the optimizer until their actual effects are known.

## 14. Summary, limitations and next work

| Area | Research state |
|---|---|
| Heating curve / demand PI / start | Strongly supported empirical reconstruction; configuration dependence |
| Stop logic | Strong conditional replay; autonomous long-cycle accuracy remains limited |
| ODU target / frequency | Useful candidate models; exact step timing and recursive behaviour open |
| Hydraulic heating / standby | Offline validated models within observed conditions |
| Multiple cycles | Two-hour replay demonstrated; daily prediction not validated |
| Standalone Eco DHW | Offline temperature model; duration baseline remains competitive |
| Heating/DHW transitions | Conditional integration; autonomous takeover and timers unresolved |
| Defrost | Simplified, duration-supplied interruption; further details deferred |
| Cooling and summer stop | Configuration/eligibility scenarios; active cooling telemetry missing |
| Smart Grid | Documented XT semantics, unverified XTR response and contact mapping |
| Auxiliary heating | Open |
| Setting optimization | Offline trade-off comparison, causal sensitivity not validated |
| Home Assistant Suggestion Engine | Proposed read-only application; development paused pending this research snapshot |

The most valuable next evidence is comparable normal-heating history with actual Heating START changes and unchanged target/configuration. Validate paired sensitivity on fresh blocks before recommending settings. Long cycles with recorded ODU targets and diverse equipment/controller variants would help establish external validity. Cooling and Smart Grid need relevant local traces; detailed defrost work remains deferred. No physical experiment or setting change is requested by this document.

The proposed HA application should reuse the existing model, evaluate observed versus predicted behaviour before presenting suggestions, expose uncertainty and trade-offs, and never silently apply changes. A suggestion should be based on valid comparable telemetry, not missing data or altered target alone. No HA integration is released or installed by this report.

### Research artifact index

The versioned offline research artifacts underlying this summary are retained in the research working set; they are named here for traceability, not asserted to be downloadable from this repository:

- Digital Twin V0.1; V0.2 stop predictor; V0.3 fast-response study; V0.4 return variant; V0.5 ODU replay; V0.6 target timing and closed-loop validation.
- Thermia_Digital_Twin_V0.7.zip, Thermia_Digital_Twin_V0.8.zip, Thermia_Digital_Twin_V0.9.zip.
- Thermia_DHW_V0.3.zip; DHW V0.1/V0.2 cycle, weighting, target and stop tables; Thermia_DHW_Transition_V0.1.zip and DHW resume timer V0.2.
- Thermia_Defrost_V0.1.zip, Thermia_Cooling_V0.1.zip, Thermia_Smart_Grid_V0.1.zip.
- Thermia_Heating_Optimization_V0.1.zip (scenario results, summary, Pareto comparison, reproducibility scripts).

This is a consolidated research report, not a fresh execution of every historical validation. Raw household history, private capture material, OEM firmware, protected handshake information and proprietary code are intentionally not published. Only aggregate findings and empirical mathematical candidates are included. The production integration and its model-specific qualification status are documented in the existing [project README](../README.md) and [XT/XTR technical documentation](README.md).
