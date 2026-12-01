#pragma once
namespace thermia_clean {
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
struct Bindings_boot_0 {
  T0& svc27_clock_auto_initialized;
  T1& svcclk_auto_sync_enable;
  T2& svcclk_daily_last_check_epoch;
  T3& thermia_settings_cache_valid;
  T4& thermia_heating_curve;
  T5& thermia_heating_curve_saved;
  T6& thermia_heating_min;
  T7& thermia_heating_min_saved;
  T8& thermia_heating_max;
  T9& thermia_heating_max_saved;
  T10& thermia_curve_plus5;
  T11& thermia_curve_plus5_saved;
  T12& thermia_curve_zero;
  T13& thermia_curve_zero_saved;
  T14& thermia_curve_minus5;
  T15& thermia_curve_minus5_saved;
  T16& thermia_heating_stop;
  T17& thermia_heating_stop_saved;
  T18& thermia_reduced_temperature;
  T19& thermia_reduced_temperature_saved;
  T20& thermia_room_factor;
  T21& thermia_room_factor_saved;
  T22& thermia_room_setpoint_mirror;
  T23& thermia_room_setpoint_mirror_saved;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
Bindings_boot_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&) -> Bindings_boot_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23>;

template <class T0, class T1, class T2, class T3, class T4>
struct Bindings_boot_1 {
  T0& runtime;
  T1& waveshare_rs485_direction;
  T2& thermia_write_active;
  T3& thermia_write_status;
  T4& svc16_auto_cold_status;
};
template <class T0, class T1, class T2, class T3, class T4>
Bindings_boot_1(T0&, T1&, T2&, T3&, T4&) -> Bindings_boot_1<T0, T1, T2, T3, T4>;

template <class T0>
struct Bindings_api_energy_electrical_sample_then_0 {
  T0& runtime;
};
template <class T0>
Bindings_api_energy_electrical_sample_then_0(T0&) -> Bindings_api_energy_electrical_sample_then_0<T0>;

template <class T0, class T1, class T2>
struct Bindings_svc58_topology_permission_turn_on_action_0 {
  T0& runtime;
  T1& svc36_stop_trial_enable;
  T2& svc58_topology_permission;
};
template <class T0, class T1, class T2>
Bindings_svc58_topology_permission_turn_on_action_0(T0&, T1&, T2&) -> Bindings_svc58_topology_permission_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc36_stop_trial_enable_turn_on_action_0 {
  T0& runtime;
  T1& svc36_stop_trial_enable;
  T2& svc13_trial_status;
  T3& svc46_queue_status;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc36_stop_trial_enable_turn_on_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc36_stop_trial_enable_turn_on_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc36_stop_trial_enable_turn_off_action_0 {
  T0& runtime;
  T1& svc58_topology_permission;
  T2& svc46_queue_status;
  T3& svc13_trial_status;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc36_stop_trial_enable_turn_off_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc36_stop_trial_enable_turn_off_action_0<T0, T1, T2, T3>;

template <class T0>
struct Bindings_svcclk_auto_sync_enable_turn_on_action_0 {
  T0& service_clock_auto_sync_status;
};
template <class T0>
Bindings_svcclk_auto_sync_enable_turn_on_action_0(T0&) -> Bindings_svcclk_auto_sync_enable_turn_on_action_0<T0>;

template <class T0, class T1, class T2>
struct Bindings_svcclk_auto_sync_enable_turn_off_action_0 {
  T0& runtime;
  T1& service_clock_sync_status;
  T2& service_clock_auto_sync_status;
};
template <class T0, class T1, class T2>
Bindings_svcclk_auto_sync_enable_turn_off_action_0(T0&, T1&, T2&) -> Bindings_svcclk_auto_sync_enable_turn_off_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_monday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_monday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_monday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_monday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_tuesday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_tuesday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_tuesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_tuesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_wednesday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_wednesday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_wednesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_wednesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_thursday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_thursday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_thursday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_thursday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_friday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_friday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_friday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_friday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_saturday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_saturday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_saturday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_saturday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_day_sunday_turn_on_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_day_sunday;
};
template <class T0, class T1, class T2>
Bindings_cal32_day_sunday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_cal32_day_sunday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_monday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_monday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_monday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_monday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_tuesday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_tuesday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_tuesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_tuesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_wednesday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_wednesday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_wednesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_wednesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_thursday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_thursday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_thursday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_thursday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_friday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_friday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_friday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_friday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_saturday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_saturday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_saturday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_saturday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_day_sunday_turn_on_action_0 {
  T0& runtime;
  T1& w2r87_f3_status;
  T2& w2r87_f3_day_sunday;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_day_sunday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_day_sunday_turn_on_action_0<T0, T1, T2>;

struct Bindings_Empty {};

template <class T0, class T1>
struct Bindings_c5ds_cal_auto_enabled_turn_off_action_0 {
  T0& runtime;
  T1& w104_paged_resync_status;
};
template <class T0, class T1>
Bindings_c5ds_cal_auto_enabled_turn_off_action_0(T0&, T1&) -> Bindings_c5ds_cal_auto_enabled_turn_off_action_0<T0, T1>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_monday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_monday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_monday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_monday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_tuesday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_tuesday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_tuesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_tuesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_wednesday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_wednesday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_wednesday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_wednesday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_thursday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_thursday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_thursday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_thursday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_friday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_friday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_friday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_friday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_saturday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_saturday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_saturday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_saturday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_sunday_turn_on_action_0 {
  T0& runtime;
  T1& exp394_cal_sunday;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_sunday_turn_on_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_sunday_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_svc4_0532_auto_enabled_turn_on_action_0 {
  T0& runtime;
  T1& svc4_0532_auto_enabled;
  T2& svc4_0532_status;
};
template <class T0, class T1, class T2>
Bindings_svc4_0532_auto_enabled_turn_on_action_0(T0&, T1&, T2&) -> Bindings_svc4_0532_auto_enabled_turn_on_action_0<T0, T1, T2>;

template <class T0, class T1>
struct Bindings_svc4_0532_auto_enabled_turn_off_action_0 {
  T0& runtime;
  T1& svc4_0532_status;
};
template <class T0, class T1>
Bindings_svc4_0532_auto_enabled_turn_off_action_0(T0&, T1&) -> Bindings_svc4_0532_auto_enabled_turn_off_action_0<T0, T1>;

template <class T0>
struct Bindings_exp378_sww_enabled_control_turn_on_action_0 {
  T0& oemw_prepare_descriptor_preview;
};
template <class T0>
Bindings_exp378_sww_enabled_control_turn_on_action_0(T0&) -> Bindings_exp378_sww_enabled_control_turn_on_action_0<T0>;

template <class T0>
struct Bindings_exp379_room_sensor_control_turn_on_action_0 {
  T0& exp379_room_sensor_control;
};
template <class T0>
Bindings_exp379_room_sensor_control_turn_on_action_0(T0&) -> Bindings_exp379_room_sensor_control_turn_on_action_0<T0>;

template <class T0, class T1>
struct Bindings_svc48_cool_room_read {
  T0& runtime;
  T1& thermia_bus_healthy;
};
template <class T0, class T1>
Bindings_svc48_cool_room_read(T0&, T1&) -> Bindings_svc48_cool_room_read<T0, T1>;

template <class T0>
struct Bindings_svc48_cool_room_turn_on_action_0 {
  T0& svc36_request;
};
template <class T0>
Bindings_svc48_cool_room_turn_on_action_0(T0&) -> Bindings_svc48_cool_room_turn_on_action_0<T0>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54, class T55, class T56, class T57, class T58, class T59, class T60, class T61, class T62, class T63, class T64, class T65, class T66, class T67, class T68, class T69, class T70, class T71, class T72, class T73, class T74, class T75, class T76, class T77, class T78, class T79, class T80, class T81, class T82, class T83, class T84, class T85, class T86, class T87, class T88, class T89, class T90, class T91, class T92, class T93, class T94, class T95, class T96, class T97, class T98, class T99, class T100, class T101, class T102, class T103, class T104, class T105, class T106, class T107, class T108, class T109, class T110, class T111, class T112, class T113, class T114, class T115, class T116, class T117, class T118, class T119, class T120, class T121, class T122, class T123, class T124, class T125, class T126, class T127, class T128, class T129, class T130, class T131, class T132, class T133, class T134, class T135, class T136, class T137, class T138, class T139, class T140, class T141, class T142, class T143, class T144, class T145, class T146, class T147, class T148, class T149, class T150, class T151, class T152, class T153, class T154, class T155, class T156, class T157, class T158, class T159, class T160, class T161, class T162, class T163, class T164, class T165, class T166, class T167, class T168, class T169, class T170, class T171, class T172, class T173, class T174, class T175, class T176, class T177, class T178, class T179, class T180, class T181, class T182, class T183, class T184, class T185, class T186, class T187, class T188, class T189, class T190, class T191, class T192, class T193, class T194, class T195, class T196, class T197, class T198, class T199, class T200>
struct Bindings_receive_uart {
  T0& runtime;
  T1& thermia_compressor_running;
  T2& thermia_heating_context;
  T3& thermia_dhw_context;
  T4& thermia_cooling_context;
  T5& thermia_outdoor_unit_command_0007;
  T6& thermia_outdoor_unit_command_0008;
  T7& thermia_heating_active;
  T8& thermia_dhw_active;
  T9& thermia_cooling_active;
  T10& oemw_descriptor_preview_status;
  T11& waveshare_rs485_direction;
  T12& w104_paged_resync_status;
  T13& thermia_write_active;
  T14& thermia_write_runtime_active_sensor;
  T15& main01_m6_transition;
  T16& thermia_write_status;
  T17& thermia_bus_healthy;
  T18& w2r59_write_user_enabled;
  T19& svc36_stop_trial_enable;
  T20& svc58_topology_permission;
  T21& thermia_uart;
  T22& thermia_write_last_event;
  T23& thermia_write_runtime_0708_reply_sensor;
  T24& thermia_write_stage_text;
  T25& svc16_auto_cold_status;
  T26& s92_manual_dcm_start;
  T27& service_ha_time;
  T28& service_clock_sync_status;
  T29& thermia_write_fc16_seen_sensor;
  T30& cal32_status;
  T31& exp452_status;
  T32& exp394_cal_start_minute_control;
  T33& exp394_cal_start_hour_control;
  T34& exp394_cal_stop_minute_control;
  T35& exp394_cal_stop_hour_control;
  T36& exp394_cal_monday;
  T37& exp394_cal_tuesday;
  T38& exp394_cal_wednesday;
  T39& exp394_cal_thursday;
  T40& exp394_cal_friday;
  T41& exp394_cal_saturday;
  T42& exp394_cal_sunday;
  T43& thermia_write_heating_curve_target_control;
  T44& thermia_write_heating_min_target_control;
  T45& thermia_write_heating_max_target_control;
  T46& thermia_write_curve_plus5_target_control;
  T47& thermia_write_curve_zero_target_control;
  T48& thermia_write_curve_minus5_target_control;
  T49& thermia_write_heating_stop_target_control;
  T50& thermia_write_reduced_temperature_target_control;
  T51& thermia_write_room_factor_target_control;
  T52& thermia_write_room_setpoint_target_control;
  T53& thermia_write_runtime_fc16_ack_sensor;
  T54& thermia_write_write_confirmed_sensor;
  T55& exp378_sww_enabled_control;
  T56& exp378_sww_mode_control;
  T57& exp378_current_mode;
  T58& exp378_opstart_ht_control;
  T59& exp378_verwarmingstijd_control;
  T60& exp378_status;
  T61& exp379_cooling_enabled_control;
  T62& exp379_cooling_temp_control;
  T63& exp379_cooling_active_control;
  T64& exp379_cooling_time_control;
  T65& exp379_room_sensor_control;
  T66& exp379_hyst_low_control;
  T67& exp379_hyst_high_control;
  T68& exp379_status;
  T69& exp380_operation_mode_control;
  T70& exp380_status;
  T71& svc13_trial_status;
  T72& svc58_log_interval;
  T73& svc58_pool;
  T74& svc58_shunt1;
  T75& svc58_shunt2;
  T76& svc58_buffer;
  T77& svc58_optimum;
  T78& svc58_zoning;
  T79& svc57_outdoor;
  T80& svc57_system_supply;
  T81& svc57_supply;
  T82& svc57_return;
  T83& svc57_dhw_lower;
  T84& svc57_dhw_upper;
  T85& svc57_eq_tank;
  T86& svc57_buffer;
  T87& svc55_max_step;
  T88& svc55_start;
  T89& svc55_max_current;
  T90& svc55_delay;
  T91& svc55_freeze;
  T92& svc54_compressor_stop;
  T93& svc54_dhw_priority;
  T94& svc52_start_flow;
  T95& svc52_idle_flow;
  T96& svc52_max_heat_flow;
  T97& svc52_min_heat_flow;
  T98& svc52_min_dhw_flow;
  T99& svc52_min_cool_flow;
  T100& svc52_min_pool_flow;
  T101& svc52_max_dhw_charge;
  T102& svc52_min_dhw_charge;
  T103& svc48_cool_start;
  T104& svc48_cool_stop;
  T105& svc48_cool_time;
  T106& svc48_cool_low;
  T107& svc48_cool_high;
  T108& svc48_cool_room;
  T109& svc44_heat_start;
  T110& svc44_heat_stop;
  T111& svc43_startup;
  T112& svc43_heating_time;
  T113& svc15_041d_start_setting;
  T114& svc38_time_trial;
  T115& svc38_interval_trial;
  T116& svc44_leg_duration;
  T117& svc44_leg_stop;
  T118& svc38_influence_trial;
  T119& svc38_eco_influence_trial;
  T120& svc36_stop_trial_setting;
  T121& svc6_hj_status;
  T122& exp419_status;
  T123& exp418_status;
  T124& exp420_status;
  T125& svc5_0410_auto_enabled;
  T126& svc5_0410_status;
  T127& svcclk_auto_sync_enable;
  T128& c5dh_periodic_current_enabled;
  T129& svc28_refresh_enable;
  T130& thermia_room_bus_outdoor_temperature;
  T131& thermia_dcm_status_afdc;
  T132& thermia_dcm_outdoor_temperature;
  T133& thermia_condenser_in;
  T134& thermia_condenser_out;
  T135& thermia_condenser_delta_t;
  T136& thermia_refrigerant_temperature_1;
  T137& thermia_discharge_gas_temperature;
  T138& thermia_refrigerant_temperature_2;
  T139& thermia_average_outdoor_temperature;
  T140& thermia_compressor_temperature;
  T141& thermia_high_pressure;
  T142& thermia_target_temperature;
  T143& thermia_compressor_frequency;
  T144& thermia_compressor_current;
  T145& thermia_fan_speed;
  T146& thermia_expansion_valve_steps;
  T147& thermia_compressor_starting;
  T148& thermia_outdoor_fan_running;
  T149& thermia_outdoor_unit_operating_state_raw;
  T150& thermia_outdoor_unit_status_flags;
  T151& thermia_outdoor_unit_enabled;
  T152& dev081_defrost_direct;
  T153& thermia_outdoor_unit_state;
  T154& thermia_operating_mode;
  T155& thermia_commanded_target_temperature;
  T156& thermia_mode_request_raw;
  T157& thermia_mode_request;
  T158& svc10_stop_native_snapshot;
  T159& svc10_stop_outdoor_snapshot;
  T160& w65_supply_real;
  T161& svc10_stop_thermal_snapshot;
  T162& svc10_stop_quality_snapshot;
  T163& thermia_heating_curve_saved;
  T164& thermia_heating_min_saved;
  T165& thermia_heating_max_saved;
  T166& thermia_curve_plus5_saved;
  T167& thermia_curve_zero_saved;
  T168& thermia_curve_minus5_saved;
  T169& thermia_heating_stop_saved;
  T170& thermia_reduced_temperature_saved;
  T171& thermia_room_factor_saved;
  T172& thermia_room_setpoint_mirror_saved;
  T173& thermia_settings_cache_valid;
  T174& thermia_heating_curve;
  T175& thermia_heating_min;
  T176& thermia_heating_max;
  T177& thermia_curve_plus5;
  T178& thermia_curve_zero;
  T179& thermia_curve_minus5;
  T180& thermia_heating_stop;
  T181& thermia_reduced_temperature;
  T182& thermia_room_factor;
  T183& thermia_room_setpoint_mirror;
  T184& thermia_room_boost_request;
  T185& thermia_controller_state_a80c;
  T186& thermia_controller_context;
  T187& thermia_controller_state_a80e;
  T188& thermia_a80c_flag_0x10;
  T189& thermia_a80c_flag_0x20;
  T190& thermia_a80e_flag_0x08;
  T191& thermia_a80e_flag_0x20;
  T192& thermia_demand_raw;
  T193& thermia_room_setpoint;
  T194& thermia_supply_temperature;
  T195& thermia_dhw_upper_temperature;
  T196& thermia_dhw_temperature;
  T197& thermia_outdoor_temperature;
  T198& thermia_dhw_delta_t;
  T199& thermia_sg_mode;
  T200& thermia_room_temperature;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54, class T55, class T56, class T57, class T58, class T59, class T60, class T61, class T62, class T63, class T64, class T65, class T66, class T67, class T68, class T69, class T70, class T71, class T72, class T73, class T74, class T75, class T76, class T77, class T78, class T79, class T80, class T81, class T82, class T83, class T84, class T85, class T86, class T87, class T88, class T89, class T90, class T91, class T92, class T93, class T94, class T95, class T96, class T97, class T98, class T99, class T100, class T101, class T102, class T103, class T104, class T105, class T106, class T107, class T108, class T109, class T110, class T111, class T112, class T113, class T114, class T115, class T116, class T117, class T118, class T119, class T120, class T121, class T122, class T123, class T124, class T125, class T126, class T127, class T128, class T129, class T130, class T131, class T132, class T133, class T134, class T135, class T136, class T137, class T138, class T139, class T140, class T141, class T142, class T143, class T144, class T145, class T146, class T147, class T148, class T149, class T150, class T151, class T152, class T153, class T154, class T155, class T156, class T157, class T158, class T159, class T160, class T161, class T162, class T163, class T164, class T165, class T166, class T167, class T168, class T169, class T170, class T171, class T172, class T173, class T174, class T175, class T176, class T177, class T178, class T179, class T180, class T181, class T182, class T183, class T184, class T185, class T186, class T187, class T188, class T189, class T190, class T191, class T192, class T193, class T194, class T195, class T196, class T197, class T198, class T199, class T200>
Bindings_receive_uart(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&, T45&, T46&, T47&, T48&, T49&, T50&, T51&, T52&, T53&, T54&, T55&, T56&, T57&, T58&, T59&, T60&, T61&, T62&, T63&, T64&, T65&, T66&, T67&, T68&, T69&, T70&, T71&, T72&, T73&, T74&, T75&, T76&, T77&, T78&, T79&, T80&, T81&, T82&, T83&, T84&, T85&, T86&, T87&, T88&, T89&, T90&, T91&, T92&, T93&, T94&, T95&, T96&, T97&, T98&, T99&, T100&, T101&, T102&, T103&, T104&, T105&, T106&, T107&, T108&, T109&, T110&, T111&, T112&, T113&, T114&, T115&, T116&, T117&, T118&, T119&, T120&, T121&, T122&, T123&, T124&, T125&, T126&, T127&, T128&, T129&, T130&, T131&, T132&, T133&, T134&, T135&, T136&, T137&, T138&, T139&, T140&, T141&, T142&, T143&, T144&, T145&, T146&, T147&, T148&, T149&, T150&, T151&, T152&, T153&, T154&, T155&, T156&, T157&, T158&, T159&, T160&, T161&, T162&, T163&, T164&, T165&, T166&, T167&, T168&, T169&, T170&, T171&, T172&, T173&, T174&, T175&, T176&, T177&, T178&, T179&, T180&, T181&, T182&, T183&, T184&, T185&, T186&, T187&, T188&, T189&, T190&, T191&, T192&, T193&, T194&, T195&, T196&, T197&, T198&, T199&, T200&) -> Bindings_receive_uart<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47, T48, T49, T50, T51, T52, T53, T54, T55, T56, T57, T58, T59, T60, T61, T62, T63, T64, T65, T66, T67, T68, T69, T70, T71, T72, T73, T74, T75, T76, T77, T78, T79, T80, T81, T82, T83, T84, T85, T86, T87, T88, T89, T90, T91, T92, T93, T94, T95, T96, T97, T98, T99, T100, T101, T102, T103, T104, T105, T106, T107, T108, T109, T110, T111, T112, T113, T114, T115, T116, T117, T118, T119, T120, T121, T122, T123, T124, T125, T126, T127, T128, T129, T130, T131, T132, T133, T134, T135, T136, T137, T138, T139, T140, T141, T142, T143, T144, T145, T146, T147, T148, T149, T150, T151, T152, T153, T154, T155, T156, T157, T158, T159, T160, T161, T162, T163, T164, T165, T166, T167, T168, T169, T170, T171, T172, T173, T174, T175, T176, T177, T178, T179, T180, T181, T182, T183, T184, T185, T186, T187, T188, T189, T190, T191, T192, T193, T194, T195, T196, T197, T198, T199, T200>;

template <class T0, class T1>
struct Bindings_e852_frequency_hours_today_read {
  T0& runtime;
  T1& service_ha_time;
};
template <class T0, class T1>
Bindings_e852_frequency_hours_today_read(T0&, T1&) -> Bindings_e852_frequency_hours_today_read<T0, T1>;

template <class T0, class T1>
struct Bindings_dev081_pump_a80f_read {
  T0& runtime;
  T1& thermia_demand_raw;
};
template <class T0, class T1>
Bindings_dev081_pump_a80f_read(T0&, T1&) -> Bindings_dev081_pump_a80f_read<T0, T1>;

template <class T0, class T1>
struct Bindings_dev082_compressor_sample_fresh_read {
  T0& runtime;
  T1& thermia_compressor_running;
};
template <class T0, class T1>
Bindings_dev082_compressor_sample_fresh_read(T0&, T1&) -> Bindings_dev082_compressor_sample_fresh_read<T0, T1>;

template <class T0, class T1>
struct Bindings_dev083_defrost_quality_read {
  T0& runtime;
  T1& dev082_defrost_sample_fresh;
};
template <class T0, class T1>
Bindings_dev083_defrost_quality_read(T0&, T1&) -> Bindings_dev083_defrost_quality_read<T0, T1>;

template <class T0, class T1>
struct Bindings_dev082_heating_settings_quality_read {
  T0& runtime;
  T1& thermia_settings_cache_valid;
};
template <class T0, class T1>
Bindings_dev082_heating_settings_quality_read(T0&, T1&) -> Bindings_dev082_heating_settings_quality_read<T0, T1>;

template <class T0, class T1>
struct Bindings_svc28_refresh_status_read {
  T0& runtime;
  T1& svc28_refresh_enable;
};
template <class T0, class T1>
Bindings_svc28_refresh_status_read(T0&, T1&) -> Bindings_svc28_refresh_status_read<T0, T1>;

template <class T0>
struct Bindings_service_clock_auto_sync_status_read {
  T0& svcclk_auto_sync_enable;
};
template <class T0>
Bindings_service_clock_auto_sync_status_read(T0&) -> Bindings_service_clock_auto_sync_status_read<T0>;

template <class T0, class T1>
struct Bindings_svc9_0410_auto_cycle_status_read {
  T0& runtime;
  T1& svc5_0410_auto_enabled;
};
template <class T0, class T1>
Bindings_svc9_0410_auto_cycle_status_read(T0&, T1&) -> Bindings_svc9_0410_auto_cycle_status_read<T0, T1>;

template <class T0, class T1>
struct Bindings_rc09_cooling_active_status_read {
  T0& runtime;
  T1& w65_cooling_active;
};
template <class T0, class T1>
Bindings_rc09_cooling_active_status_read(T0&, T1&) -> Bindings_rc09_cooling_active_status_read<T0, T1>;

template <class T0, class T1>
struct Bindings_rc09_hw_enabled_status_read {
  T0& runtime;
  T1& m6p_native_042e;
};
template <class T0, class T1>
Bindings_rc09_hw_enabled_status_read(T0&, T1&) -> Bindings_rc09_hw_enabled_status_read<T0, T1>;

template <class T0, class T1>
struct Bindings_rc09_hw_mode_status_read {
  T0& runtime;
  T1& m6p_native_042f;
};
template <class T0, class T1>
Bindings_rc09_hw_mode_status_read(T0&, T1&) -> Bindings_rc09_hw_mode_status_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_summary_filters_0 {
  T0& c5dq_hw_summary;
};
template <class T0>
Bindings_c5dq_hw_summary_filters_0(T0&) -> Bindings_c5dq_hw_summary_filters_0<T0>;

template <class T0>
struct Bindings_c5dq_hw_slot_1_filters_0 {
  T0& c5dq_hw_slot_1;
};
template <class T0>
Bindings_c5dq_hw_slot_1_filters_0(T0&) -> Bindings_c5dq_hw_slot_1_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_1_read {
  T0& runtime;
  T1& c5dq_hw_slot_1;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_1_read(T0&, T1&) -> Bindings_c5dq_hw_slot_1_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_2_filters_0 {
  T0& c5dq_hw_slot_2;
};
template <class T0>
Bindings_c5dq_hw_slot_2_filters_0(T0&) -> Bindings_c5dq_hw_slot_2_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_2_read {
  T0& runtime;
  T1& c5dq_hw_slot_2;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_2_read(T0&, T1&) -> Bindings_c5dq_hw_slot_2_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_3_filters_0 {
  T0& c5dq_hw_slot_3;
};
template <class T0>
Bindings_c5dq_hw_slot_3_filters_0(T0&) -> Bindings_c5dq_hw_slot_3_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_3_read {
  T0& runtime;
  T1& c5dq_hw_slot_3;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_3_read(T0&, T1&) -> Bindings_c5dq_hw_slot_3_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_4_filters_0 {
  T0& c5dq_hw_slot_4;
};
template <class T0>
Bindings_c5dq_hw_slot_4_filters_0(T0&) -> Bindings_c5dq_hw_slot_4_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_4_read {
  T0& runtime;
  T1& c5dq_hw_slot_4;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_4_read(T0&, T1&) -> Bindings_c5dq_hw_slot_4_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_5_filters_0 {
  T0& c5dq_hw_slot_5;
};
template <class T0>
Bindings_c5dq_hw_slot_5_filters_0(T0&) -> Bindings_c5dq_hw_slot_5_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_5_read {
  T0& runtime;
  T1& c5dq_hw_slot_5;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_5_read(T0&, T1&) -> Bindings_c5dq_hw_slot_5_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_6_filters_0 {
  T0& c5dq_hw_slot_6;
};
template <class T0>
Bindings_c5dq_hw_slot_6_filters_0(T0&) -> Bindings_c5dq_hw_slot_6_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_6_read {
  T0& runtime;
  T1& c5dq_hw_slot_6;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_6_read(T0&, T1&) -> Bindings_c5dq_hw_slot_6_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_7_filters_0 {
  T0& c5dq_hw_slot_7;
};
template <class T0>
Bindings_c5dq_hw_slot_7_filters_0(T0&) -> Bindings_c5dq_hw_slot_7_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_7_read {
  T0& runtime;
  T1& c5dq_hw_slot_7;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_7_read(T0&, T1&) -> Bindings_c5dq_hw_slot_7_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_hw_slot_8_filters_0 {
  T0& c5dq_hw_slot_8;
};
template <class T0>
Bindings_c5dq_hw_slot_8_filters_0(T0&) -> Bindings_c5dq_hw_slot_8_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c5dq_hw_slot_8_read {
  T0& runtime;
  T1& c5dq_hw_slot_8;
};
template <class T0, class T1>
Bindings_c5dq_hw_slot_8_read(T0&, T1&) -> Bindings_c5dq_hw_slot_8_read<T0, T1>;

template <class T0>
struct Bindings_c5dq_evu_summary_filters_0 {
  T0& c5dq_evu_summary;
};
template <class T0>
Bindings_c5dq_evu_summary_filters_0(T0&) -> Bindings_c5dq_evu_summary_filters_0<T0>;

template <class T0>
struct Bindings_c5dq_silent_summary_filters_0 {
  T0& c5dq_silent_summary;
};
template <class T0>
Bindings_c5dq_silent_summary_filters_0(T0&) -> Bindings_c5dq_silent_summary_filters_0<T0>;

template <class T0>
struct Bindings_c5dq_reduct_summary_filters_0 {
  T0& c5dq_reduct_summary;
};
template <class T0>
Bindings_c5dq_reduct_summary_filters_0(T0&) -> Bindings_c5dq_reduct_summary_filters_0<T0>;

template <class T0>
struct Bindings_c8_evu_slot_1_filters_0 {
  T0& c8_evu_slot_1;
};
template <class T0>
Bindings_c8_evu_slot_1_filters_0(T0&) -> Bindings_c8_evu_slot_1_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_1_read {
  T0& runtime;
  T1& c8_evu_slot_1;
};
template <class T0, class T1>
Bindings_c8_evu_slot_1_read(T0&, T1&) -> Bindings_c8_evu_slot_1_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_2_filters_0 {
  T0& c8_evu_slot_2;
};
template <class T0>
Bindings_c8_evu_slot_2_filters_0(T0&) -> Bindings_c8_evu_slot_2_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_2_read {
  T0& runtime;
  T1& c8_evu_slot_2;
};
template <class T0, class T1>
Bindings_c8_evu_slot_2_read(T0&, T1&) -> Bindings_c8_evu_slot_2_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_3_filters_0 {
  T0& c8_evu_slot_3;
};
template <class T0>
Bindings_c8_evu_slot_3_filters_0(T0&) -> Bindings_c8_evu_slot_3_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_3_read {
  T0& runtime;
  T1& c8_evu_slot_3;
};
template <class T0, class T1>
Bindings_c8_evu_slot_3_read(T0&, T1&) -> Bindings_c8_evu_slot_3_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_4_filters_0 {
  T0& c8_evu_slot_4;
};
template <class T0>
Bindings_c8_evu_slot_4_filters_0(T0&) -> Bindings_c8_evu_slot_4_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_4_read {
  T0& runtime;
  T1& c8_evu_slot_4;
};
template <class T0, class T1>
Bindings_c8_evu_slot_4_read(T0&, T1&) -> Bindings_c8_evu_slot_4_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_5_filters_0 {
  T0& c8_evu_slot_5;
};
template <class T0>
Bindings_c8_evu_slot_5_filters_0(T0&) -> Bindings_c8_evu_slot_5_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_5_read {
  T0& runtime;
  T1& c8_evu_slot_5;
};
template <class T0, class T1>
Bindings_c8_evu_slot_5_read(T0&, T1&) -> Bindings_c8_evu_slot_5_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_6_filters_0 {
  T0& c8_evu_slot_6;
};
template <class T0>
Bindings_c8_evu_slot_6_filters_0(T0&) -> Bindings_c8_evu_slot_6_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_6_read {
  T0& runtime;
  T1& c8_evu_slot_6;
};
template <class T0, class T1>
Bindings_c8_evu_slot_6_read(T0&, T1&) -> Bindings_c8_evu_slot_6_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_7_filters_0 {
  T0& c8_evu_slot_7;
};
template <class T0>
Bindings_c8_evu_slot_7_filters_0(T0&) -> Bindings_c8_evu_slot_7_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_7_read {
  T0& runtime;
  T1& c8_evu_slot_7;
};
template <class T0, class T1>
Bindings_c8_evu_slot_7_read(T0&, T1&) -> Bindings_c8_evu_slot_7_read<T0, T1>;

template <class T0>
struct Bindings_c8_evu_slot_8_filters_0 {
  T0& c8_evu_slot_8;
};
template <class T0>
Bindings_c8_evu_slot_8_filters_0(T0&) -> Bindings_c8_evu_slot_8_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_evu_slot_8_read {
  T0& runtime;
  T1& c8_evu_slot_8;
};
template <class T0, class T1>
Bindings_c8_evu_slot_8_read(T0&, T1&) -> Bindings_c8_evu_slot_8_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_1_filters_0 {
  T0& c8_silent_slot_1;
};
template <class T0>
Bindings_c8_silent_slot_1_filters_0(T0&) -> Bindings_c8_silent_slot_1_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_1_read {
  T0& runtime;
  T1& c8_silent_slot_1;
};
template <class T0, class T1>
Bindings_c8_silent_slot_1_read(T0&, T1&) -> Bindings_c8_silent_slot_1_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_2_filters_0 {
  T0& c8_silent_slot_2;
};
template <class T0>
Bindings_c8_silent_slot_2_filters_0(T0&) -> Bindings_c8_silent_slot_2_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_2_read {
  T0& runtime;
  T1& c8_silent_slot_2;
};
template <class T0, class T1>
Bindings_c8_silent_slot_2_read(T0&, T1&) -> Bindings_c8_silent_slot_2_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_3_filters_0 {
  T0& c8_silent_slot_3;
};
template <class T0>
Bindings_c8_silent_slot_3_filters_0(T0&) -> Bindings_c8_silent_slot_3_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_3_read {
  T0& runtime;
  T1& c8_silent_slot_3;
};
template <class T0, class T1>
Bindings_c8_silent_slot_3_read(T0&, T1&) -> Bindings_c8_silent_slot_3_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_4_filters_0 {
  T0& c8_silent_slot_4;
};
template <class T0>
Bindings_c8_silent_slot_4_filters_0(T0&) -> Bindings_c8_silent_slot_4_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_4_read {
  T0& runtime;
  T1& c8_silent_slot_4;
};
template <class T0, class T1>
Bindings_c8_silent_slot_4_read(T0&, T1&) -> Bindings_c8_silent_slot_4_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_5_filters_0 {
  T0& c8_silent_slot_5;
};
template <class T0>
Bindings_c8_silent_slot_5_filters_0(T0&) -> Bindings_c8_silent_slot_5_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_5_read {
  T0& runtime;
  T1& c8_silent_slot_5;
};
template <class T0, class T1>
Bindings_c8_silent_slot_5_read(T0&, T1&) -> Bindings_c8_silent_slot_5_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_6_filters_0 {
  T0& c8_silent_slot_6;
};
template <class T0>
Bindings_c8_silent_slot_6_filters_0(T0&) -> Bindings_c8_silent_slot_6_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_6_read {
  T0& runtime;
  T1& c8_silent_slot_6;
};
template <class T0, class T1>
Bindings_c8_silent_slot_6_read(T0&, T1&) -> Bindings_c8_silent_slot_6_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_7_filters_0 {
  T0& c8_silent_slot_7;
};
template <class T0>
Bindings_c8_silent_slot_7_filters_0(T0&) -> Bindings_c8_silent_slot_7_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_7_read {
  T0& runtime;
  T1& c8_silent_slot_7;
};
template <class T0, class T1>
Bindings_c8_silent_slot_7_read(T0&, T1&) -> Bindings_c8_silent_slot_7_read<T0, T1>;

template <class T0>
struct Bindings_c8_silent_slot_8_filters_0 {
  T0& c8_silent_slot_8;
};
template <class T0>
Bindings_c8_silent_slot_8_filters_0(T0&) -> Bindings_c8_silent_slot_8_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_silent_slot_8_read {
  T0& runtime;
  T1& c8_silent_slot_8;
};
template <class T0, class T1>
Bindings_c8_silent_slot_8_read(T0&, T1&) -> Bindings_c8_silent_slot_8_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_1_filters_0 {
  T0& c8_reduct_slot_1;
};
template <class T0>
Bindings_c8_reduct_slot_1_filters_0(T0&) -> Bindings_c8_reduct_slot_1_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_1_read {
  T0& runtime;
  T1& c8_reduct_slot_1;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_1_read(T0&, T1&) -> Bindings_c8_reduct_slot_1_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_2_filters_0 {
  T0& c8_reduct_slot_2;
};
template <class T0>
Bindings_c8_reduct_slot_2_filters_0(T0&) -> Bindings_c8_reduct_slot_2_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_2_read {
  T0& runtime;
  T1& c8_reduct_slot_2;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_2_read(T0&, T1&) -> Bindings_c8_reduct_slot_2_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_3_filters_0 {
  T0& c8_reduct_slot_3;
};
template <class T0>
Bindings_c8_reduct_slot_3_filters_0(T0&) -> Bindings_c8_reduct_slot_3_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_3_read {
  T0& runtime;
  T1& c8_reduct_slot_3;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_3_read(T0&, T1&) -> Bindings_c8_reduct_slot_3_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_4_filters_0 {
  T0& c8_reduct_slot_4;
};
template <class T0>
Bindings_c8_reduct_slot_4_filters_0(T0&) -> Bindings_c8_reduct_slot_4_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_4_read {
  T0& runtime;
  T1& c8_reduct_slot_4;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_4_read(T0&, T1&) -> Bindings_c8_reduct_slot_4_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_5_filters_0 {
  T0& c8_reduct_slot_5;
};
template <class T0>
Bindings_c8_reduct_slot_5_filters_0(T0&) -> Bindings_c8_reduct_slot_5_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_5_read {
  T0& runtime;
  T1& c8_reduct_slot_5;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_5_read(T0&, T1&) -> Bindings_c8_reduct_slot_5_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_6_filters_0 {
  T0& c8_reduct_slot_6;
};
template <class T0>
Bindings_c8_reduct_slot_6_filters_0(T0&) -> Bindings_c8_reduct_slot_6_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_6_read {
  T0& runtime;
  T1& c8_reduct_slot_6;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_6_read(T0&, T1&) -> Bindings_c8_reduct_slot_6_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_7_filters_0 {
  T0& c8_reduct_slot_7;
};
template <class T0>
Bindings_c8_reduct_slot_7_filters_0(T0&) -> Bindings_c8_reduct_slot_7_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_7_read {
  T0& runtime;
  T1& c8_reduct_slot_7;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_7_read(T0&, T1&) -> Bindings_c8_reduct_slot_7_read<T0, T1>;

template <class T0>
struct Bindings_c8_reduct_slot_8_filters_0 {
  T0& c8_reduct_slot_8;
};
template <class T0>
Bindings_c8_reduct_slot_8_filters_0(T0&) -> Bindings_c8_reduct_slot_8_filters_0<T0>;

template <class T0, class T1>
struct Bindings_c8_reduct_slot_8_read {
  T0& runtime;
  T1& c8_reduct_slot_8;
};
template <class T0, class T1>
Bindings_c8_reduct_slot_8_read(T0&, T1&) -> Bindings_c8_reduct_slot_8_read<T0, T1>;

template <class T0>
struct Bindings_c5do_alarm_active_summary_filters_0 {
  T0& c5do_alarm_active_summary;
};
template <class T0>
Bindings_c5do_alarm_active_summary_filters_0(T0&) -> Bindings_c5do_alarm_active_summary_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_1_filters_0 {
  T0& c5do_history_record_1;
};
template <class T0>
Bindings_c5do_history_record_1_filters_0(T0&) -> Bindings_c5do_history_record_1_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_2_filters_0 {
  T0& c5do_history_record_2;
};
template <class T0>
Bindings_c5do_history_record_2_filters_0(T0&) -> Bindings_c5do_history_record_2_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_3_filters_0 {
  T0& c5do_history_record_3;
};
template <class T0>
Bindings_c5do_history_record_3_filters_0(T0&) -> Bindings_c5do_history_record_3_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_4_filters_0 {
  T0& c5do_history_record_4;
};
template <class T0>
Bindings_c5do_history_record_4_filters_0(T0&) -> Bindings_c5do_history_record_4_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_5_filters_0 {
  T0& c5do_history_record_5;
};
template <class T0>
Bindings_c5do_history_record_5_filters_0(T0&) -> Bindings_c5do_history_record_5_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_6_filters_0 {
  T0& c5do_history_record_6;
};
template <class T0>
Bindings_c5do_history_record_6_filters_0(T0&) -> Bindings_c5do_history_record_6_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_7_filters_0 {
  T0& c5do_history_record_7;
};
template <class T0>
Bindings_c5do_history_record_7_filters_0(T0&) -> Bindings_c5do_history_record_7_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_8_filters_0 {
  T0& c5do_history_record_8;
};
template <class T0>
Bindings_c5do_history_record_8_filters_0(T0&) -> Bindings_c5do_history_record_8_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_9_filters_0 {
  T0& c5do_history_record_9;
};
template <class T0>
Bindings_c5do_history_record_9_filters_0(T0&) -> Bindings_c5do_history_record_9_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_record_10_filters_0 {
  T0& c5do_history_record_10;
};
template <class T0>
Bindings_c5do_history_record_10_filters_0(T0&) -> Bindings_c5do_history_record_10_filters_0<T0>;

template <class T0>
struct Bindings_c5do_alarm_active_decoded_filters_0 {
  T0& c5do_alarm_active_decoded;
};
template <class T0>
Bindings_c5do_alarm_active_decoded_filters_0(T0&) -> Bindings_c5do_alarm_active_decoded_filters_0<T0>;

template <class T0>
struct Bindings_svc62_fault_display_0_filters_0 {
  T0& svc62_fault_display_0;
};
template <class T0>
Bindings_svc62_fault_display_0_filters_0(T0&) -> Bindings_svc62_fault_display_0_filters_0<T0>;

template <class T0>
struct Bindings_svc62_fault_display_1_filters_0 {
  T0& svc62_fault_display_1;
};
template <class T0>
Bindings_svc62_fault_display_1_filters_0(T0&) -> Bindings_svc62_fault_display_1_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_1_filters_0 {
  T0& c5do_history_display_1;
};
template <class T0>
Bindings_c5do_history_display_1_filters_0(T0&) -> Bindings_c5do_history_display_1_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_2_filters_0 {
  T0& c5do_history_display_2;
};
template <class T0>
Bindings_c5do_history_display_2_filters_0(T0&) -> Bindings_c5do_history_display_2_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_3_filters_0 {
  T0& c5do_history_display_3;
};
template <class T0>
Bindings_c5do_history_display_3_filters_0(T0&) -> Bindings_c5do_history_display_3_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_4_filters_0 {
  T0& c5do_history_display_4;
};
template <class T0>
Bindings_c5do_history_display_4_filters_0(T0&) -> Bindings_c5do_history_display_4_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_5_filters_0 {
  T0& c5do_history_display_5;
};
template <class T0>
Bindings_c5do_history_display_5_filters_0(T0&) -> Bindings_c5do_history_display_5_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_6_filters_0 {
  T0& c5do_history_display_6;
};
template <class T0>
Bindings_c5do_history_display_6_filters_0(T0&) -> Bindings_c5do_history_display_6_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_7_filters_0 {
  T0& c5do_history_display_7;
};
template <class T0>
Bindings_c5do_history_display_7_filters_0(T0&) -> Bindings_c5do_history_display_7_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_8_filters_0 {
  T0& c5do_history_display_8;
};
template <class T0>
Bindings_c5do_history_display_8_filters_0(T0&) -> Bindings_c5do_history_display_8_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_9_filters_0 {
  T0& c5do_history_display_9;
};
template <class T0>
Bindings_c5do_history_display_9_filters_0(T0&) -> Bindings_c5do_history_display_9_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_display_10_filters_0 {
  T0& c5do_history_display_10;
};
template <class T0>
Bindings_c5do_history_display_10_filters_0(T0&) -> Bindings_c5do_history_display_10_filters_0<T0>;

template <class T0>
struct Bindings_c5do_history_layout_filters_0 {
  T0& c5do_history_layout;
};
template <class T0>
Bindings_c5do_history_layout_filters_0(T0&) -> Bindings_c5do_history_layout_filters_0<T0>;

template <class T0, class T1>
struct Bindings_w2r78_queue_status_read {
  T0& runtime;
  T1& svc46_queue_status;
};
template <class T0, class T1>
Bindings_w2r78_queue_status_read(T0&, T1&) -> Bindings_w2r78_queue_status_read<T0, T1>;

template <class T0>
struct Bindings_user_pool_status_filters_0 {
  T0& user_pool_status;
};
template <class T0>
Bindings_user_pool_status_filters_0(T0&) -> Bindings_user_pool_status_filters_0<T0>;

template <class T0>
struct Bindings_user_buffer_status_filters_0 {
  T0& user_buffer_status;
};
template <class T0>
Bindings_user_buffer_status_filters_0(T0&) -> Bindings_user_buffer_status_filters_0<T0>;

template <class T0>
struct Bindings_user_shunt1_status_filters_0 {
  T0& user_shunt1_status;
};
template <class T0>
Bindings_user_shunt1_status_filters_0(T0&) -> Bindings_user_shunt1_status_filters_0<T0>;

template <class T0>
struct Bindings_user_shunt2_status_filters_0 {
  T0& user_shunt2_status;
};
template <class T0>
Bindings_user_shunt2_status_filters_0(T0&) -> Bindings_user_shunt2_status_filters_0<T0>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54>
struct Bindings_e853_record_then_0 {
  T0& runtime;
  T1& service_ha_time;
  T2& e853_status;
  T3& e853_meter_input;
  T4& thermia_compressor_frequency;
  T5& thermia_compressor_current;
  T6& thermia_high_pressure;
  T7& thermia_fan_speed;
  T8& thermia_demand_raw;
  T9& thermia_condenser_in;
  T10& thermia_condenser_out;
  T11& thermia_average_outdoor_temperature;
  T12& dev081_defrost_direct;
  T13& thermia_heating_active;
  T14& thermia_dhw_active;
  T15& thermia_cooling_active;
  T16& e853_duration;
  T17& e853_core_coverage;
  T18& e853_extended_coverage;
  T19& e855_temp_coverage;
  T20& e855_joint_coverage;
  T21& e855_bin_coverage;
  T22& e853_avg_hz;
  T23& e853_avg_amps;
  T24& e853_measured_energy;
  T25& e853_measured_mean;
  T26& e855_mode_0;
  T27& e855_seconds_0;
  T28& e855_pos_0;
  T29& e855_neg_0;
  T30& e855_mode_1;
  T31& e855_seconds_1;
  T32& e855_pos_1;
  T33& e855_neg_1;
  T34& e855_mode_2;
  T35& e855_seconds_2;
  T36& e855_pos_2;
  T37& e855_neg_2;
  T38& e855_mode_3;
  T39& e855_seconds_3;
  T40& e855_pos_3;
  T41& e855_neg_3;
  T42& e855_mode_4;
  T43& e855_seconds_4;
  T44& e855_pos_4;
  T45& e855_neg_4;
  T46& e855_mode_5;
  T47& e855_seconds_5;
  T48& e855_pos_5;
  T49& e855_neg_5;
  T50& e855_aux_record;
  T51& e853_window;
  T52& e853_core_record;
  T53& e853_ext_record;
  T54& e853_mode_record;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54>
Bindings_e853_record_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&, T45&, T46&, T47&, T48&, T49&, T50&, T51&, T52&, T53&, T54&) -> Bindings_e853_record_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47, T48, T49, T50, T51, T52, T53, T54>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54>
struct Bindings_svc36_request_then_0 {
  T0& runtime;
  T1& svc36_stop_trial_enable;
  T2& svc13_trial_status;
  T3& svc58_topology_permission;
  T4& thermia_bus_healthy;
  T5& svc46_queue_status;
  T6& svc55_freeze;
  T7& svc15_041d_start_setting;
  T8& svc38_time_trial;
  T9& svc38_interval_trial;
  T10& svc44_leg_duration;
  T11& svc44_leg_stop;
  T12& svc44_heat_start;
  T13& svc44_heat_stop;
  T14& svc38_influence_trial;
  T15& svc38_eco_influence_trial;
  T16& svc36_stop_trial_setting;
  T17& svc43_startup;
  T18& svc43_heating_time;
  T19& svc48_cool_start;
  T20& svc48_cool_stop;
  T21& svc48_cool_time;
  T22& svc48_cool_low;
  T23& svc48_cool_high;
  T24& svc48_cool_room;
  T25& svc58_log_interval;
  T26& svc58_pool;
  T27& svc58_shunt1;
  T28& svc58_shunt2;
  T29& svc58_buffer;
  T30& svc58_optimum;
  T31& svc58_zoning;
  T32& svc57_outdoor;
  T33& svc57_system_supply;
  T34& svc57_supply;
  T35& svc57_return;
  T36& svc57_dhw_lower;
  T37& svc57_dhw_upper;
  T38& svc57_eq_tank;
  T39& svc57_buffer;
  T40& svc55_max_step;
  T41& svc55_start;
  T42& svc55_max_current;
  T43& svc55_delay;
  T44& svc54_compressor_stop;
  T45& svc54_dhw_priority;
  T46& svc52_start_flow;
  T47& svc52_idle_flow;
  T48& svc52_max_heat_flow;
  T49& svc52_min_heat_flow;
  T50& svc52_min_dhw_flow;
  T51& svc52_min_cool_flow;
  T52& svc52_min_pool_flow;
  T53& svc52_max_dhw_charge;
  T54& svc52_min_dhw_charge;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54>
Bindings_svc36_request_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&, T45&, T46&, T47&, T48&, T49&, T50&, T51&, T52&, T53&, T54&) -> Bindings_svc36_request_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47, T48, T49, T50, T51, T52, T53, T54>;

template <class T0, class T1>
struct Bindings_svc6f14_one_shot_serialized_then_0 {
  T0& runtime;
  T1& svc6_hj_status;
};
template <class T0, class T1>
Bindings_svc6f14_one_shot_serialized_then_0(T0&, T1&) -> Bindings_svc6f14_one_shot_serialized_then_0<T0, T1>;

template <class T0, class T1, class T2>
struct Bindings_svc6f14_one_shot_serialized_then_3 {
  T0& runtime;
  T1& svc6_hj_status;
  T2& s92_manual_dcm_abort;
};
template <class T0, class T1, class T2>
Bindings_svc6f14_one_shot_serialized_then_3(T0&, T1&, T2&) -> Bindings_svc6f14_one_shot_serialized_then_3<T0, T1, T2>;

template <class T0, class T1, class T2, class T3>
struct Bindings_cal26_begin_then_0 {
  T0& runtime;
  T1& cal32_status;
  T2& thermia_bus_healthy;
  T3& w2r59_write_user_enabled;
};
template <class T0, class T1, class T2, class T3>
Bindings_cal26_begin_then_0(T0&, T1&, T2&, T3&) -> Bindings_cal26_begin_then_0<T0, T1, T2, T3>;

template <class T0, class T1>
struct Bindings_cal32_nonf1_dispatch_then_0 {
  T0& runtime;
  T1& cal32_status;
};
template <class T0, class T1>
Bindings_cal32_nonf1_dispatch_then_0(T0&, T1&) -> Bindings_cal32_nonf1_dispatch_then_0<T0, T1>;

template <class T0, class T1>
struct Bindings_w2r56_calendar_batch_dispatch_then_0 {
  T0& runtime;
  T1& exp452_status;
};
template <class T0, class T1>
Bindings_w2r56_calendar_batch_dispatch_then_0(T0&, T1&) -> Bindings_w2r56_calendar_batch_dispatch_then_0<T0, T1>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
struct Bindings_oemw_prepare_descriptor_preview_then_0 {
  T0& runtime;
  T1& oemw_descriptor_preview_status;
  T2& svc3_0449_trial_status;
  T3& thermia_write_heating_curve_target_control;
  T4& exp379_hyst_low_control;
  T5& exp380_operation_mode_control;
  T6& thermia_write_heating_min_target_control;
  T7& thermia_write_heating_max_target_control;
  T8& thermia_write_curve_plus5_target_control;
  T9& thermia_write_curve_zero_target_control;
  T10& thermia_write_curve_minus5_target_control;
  T11& thermia_write_heating_stop_target_control;
  T12& thermia_write_reduced_temperature_target_control;
  T13& thermia_write_room_factor_target_control;
  T14& thermia_write_room_setpoint_target_control;
  T15& exp378_sww_mode_control;
  T16& exp378_opstart_ht_control;
  T17& exp379_cooling_enabled_control;
  T18& exp379_cooling_temp_control;
  T19& exp379_cooling_active_control;
  T20& exp379_cooling_time_control;
  T21& exp379_hyst_high_control;
  T22& exp378_sww_enabled_control;
  T23& thermia_write_last_event;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
Bindings_oemw_prepare_descriptor_preview_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&) -> Bindings_oemw_prepare_descriptor_preview_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23>;

template <class T0, class T1, class T2>
struct Bindings_main01_m6_transition_then_0 {
  T0& runtime;
  T1& w104_paged_resync_status;
  T2& thermia_write_runtime_active_sensor;
};
template <class T0, class T1, class T2>
Bindings_main01_m6_transition_then_0(T0&, T1&, T2&) -> Bindings_main01_m6_transition_then_0<T0, T1, T2>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0446_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0446;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0446_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0446_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0448_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0448;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0448_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0448_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0449_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0449;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0449_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0449_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_044a_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_044a;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_044a_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_044a_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_044b_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_044b;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_044b_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_044b_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_044c_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_044c;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_044c_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_044c_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0533_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0533;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0533_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0533_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0534_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0534;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0534_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0534_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3>
struct Bindings_svc2_draft_0535_set_action_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& svc2_draft_status;
  T3& svc2_draft_0535;
};
template <class T0, class T1, class T2, class T3>
Bindings_svc2_draft_0535_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_svc2_draft_0535_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2>
struct Bindings_cal26_start_day_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_start_day;
};
template <class T0, class T1, class T2>
Bindings_cal26_start_day_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_start_day_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal26_start_month_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_start_month;
};
template <class T0, class T1, class T2>
Bindings_cal26_start_month_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_start_month_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal26_start_year_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_start_year;
};
template <class T0, class T1, class T2>
Bindings_cal26_start_year_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_start_year_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal26_stop_day_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_stop_day;
};
template <class T0, class T1, class T2>
Bindings_cal26_stop_day_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_stop_day_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal26_stop_month_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_stop_month;
};
template <class T0, class T1, class T2>
Bindings_cal26_stop_month_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_stop_month_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal26_stop_year_set_action_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal26_stop_year;
};
template <class T0, class T1, class T2>
Bindings_cal26_stop_year_set_action_0(T0&, T1&, T2&) -> Bindings_cal26_stop_year_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_start_minute_set_action_0 {
  T0& runtime;
  T1& cal32_start_minute;
  T2& cal32_status;
};
template <class T0, class T1, class T2>
Bindings_cal32_start_minute_set_action_0(T0&, T1&, T2&) -> Bindings_cal32_start_minute_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_start_hour_set_action_0 {
  T0& runtime;
  T1& cal32_start_hour;
  T2& cal32_status;
};
template <class T0, class T1, class T2>
Bindings_cal32_start_hour_set_action_0(T0&, T1&, T2&) -> Bindings_cal32_start_hour_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_stop_minute_set_action_0 {
  T0& runtime;
  T1& cal32_stop_minute;
  T2& cal32_status;
};
template <class T0, class T1, class T2>
Bindings_cal32_stop_minute_set_action_0(T0&, T1&, T2&) -> Bindings_cal32_stop_minute_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_cal32_stop_hour_set_action_0 {
  T0& runtime;
  T1& cal32_stop_hour;
  T2& cal32_status;
};
template <class T0, class T1, class T2>
Bindings_cal32_stop_hour_set_action_0(T0&, T1&, T2&) -> Bindings_cal32_stop_hour_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_start_minute_set_action_0 {
  T0& runtime;
  T1& w2r87_f3_start_minute;
  T2& w2r87_f3_status;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_start_minute_set_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_start_minute_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_start_hour_set_action_0 {
  T0& runtime;
  T1& w2r87_f3_start_hour;
  T2& w2r87_f3_status;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_start_hour_set_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_start_hour_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_stop_minute_set_action_0 {
  T0& runtime;
  T1& w2r87_f3_stop_minute;
  T2& w2r87_f3_status;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_stop_minute_set_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_stop_minute_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_stop_hour_set_action_0 {
  T0& runtime;
  T1& w2r87_f3_stop_hour;
  T2& w2r87_f3_status;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_stop_hour_set_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_stop_hour_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_start_hour_control_set_action_0 {
  T0& runtime;
  T1& exp394_cal_start_hour_control;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_start_hour_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_start_hour_control_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_start_minute_control_set_action_0 {
  T0& runtime;
  T1& exp394_cal_start_minute_control;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_start_minute_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_start_minute_control_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_stop_hour_control_set_action_0 {
  T0& runtime;
  T1& exp394_cal_stop_hour_control;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_stop_hour_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_stop_hour_control_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp394_cal_stop_minute_control_set_action_0 {
  T0& runtime;
  T1& exp394_cal_stop_minute_control;
  T2& exp452_status;
};
template <class T0, class T1, class T2>
Bindings_exp394_cal_stop_minute_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp394_cal_stop_minute_control_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_exp379_cooling_time_control_set_action_0 {
  T0& runtime;
  T1& svc3_0449_trial_status;
  T2& oemw_prepare_descriptor_preview;
};
template <class T0, class T1, class T2>
Bindings_exp379_cooling_time_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp379_cooling_time_control_set_action_0<T0, T1, T2>;

template <class T0>
struct Bindings_exp378_verwarmingstijd_control_set_action_0 {
  T0& exp378_verwarmingstijd_control;
};
template <class T0>
Bindings_exp378_verwarmingstijd_control_set_action_0(T0&) -> Bindings_exp378_verwarmingstijd_control_set_action_0<T0>;

template <class T0, class T1>
struct Bindings_w1_heating_curve_candidate_control_set_action_0 {
  T0& runtime;
  T1& w1_heating_curve_candidate_control;
};
template <class T0, class T1>
Bindings_w1_heating_curve_candidate_control_set_action_0(T0&, T1&) -> Bindings_w1_heating_curve_candidate_control_set_action_0<T0, T1>;

template <class T0, class T1>
struct Bindings_cal27_start_date_read {
  T0& runtime;
  T1& cal27_start_date;
};
template <class T0, class T1>
Bindings_cal27_start_date_read(T0&, T1&) -> Bindings_cal27_start_date_read<T0, T1>;

template <class T0, class T1>
struct Bindings_cal27_end_date_read {
  T0& runtime;
  T1& cal27_end_date;
};
template <class T0, class T1>
Bindings_cal27_end_date_read(T0&, T1&) -> Bindings_cal27_end_date_read<T0, T1>;

template <class T0, class T1>
struct Bindings_cal27_start_time_read {
  T0& runtime;
  T1& cal27_start_time;
};
template <class T0, class T1>
Bindings_cal27_start_time_read(T0&, T1&) -> Bindings_cal27_start_time_read<T0, T1>;

template <class T0, class T1>
struct Bindings_cal27_end_time_read {
  T0& runtime;
  T1& cal27_end_time;
};
template <class T0, class T1>
Bindings_cal27_end_time_read(T0&, T1&) -> Bindings_cal27_end_time_read<T0, T1>;

template <class T0, class T1, class T2, class T3>
struct Bindings_cal26_mode_select_set_action_0 {
  T0& runtime;
  T1& service_ha_time;
  T2& cal32_status;
  T3& cal26_mode_select;
};
template <class T0, class T1, class T2, class T3>
Bindings_cal26_mode_select_set_action_0(T0&, T1&, T2&, T3&) -> Bindings_cal26_mode_select_set_action_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
struct Bindings_cal32_program_select_set_action_0 {
  T0& runtime;
  T1& cal32_program_select;
  T2& cal32_status;
  T3& cal32_start_minute;
  T4& cal32_start_hour;
  T5& cal32_stop_minute;
  T6& cal32_stop_hour;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
Bindings_cal32_program_select_set_action_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&) -> Bindings_cal32_program_select_set_action_0<T0, T1, T2, T3, T4, T5, T6>;

template <class T0, class T1, class T2>
struct Bindings_w2r87_f3_program_select_set_action_0 {
  T0& runtime;
  T1& w2r87_f3_program_select;
  T2& w2r87_f3_status;
};
template <class T0, class T1, class T2>
Bindings_w2r87_f3_program_select_set_action_0(T0&, T1&, T2&) -> Bindings_w2r87_f3_program_select_set_action_0<T0, T1, T2>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
struct Bindings_exp452_program_select_set_action_0 {
  T0& runtime;
  T1& exp452_program_select;
  T2& exp452_status;
  T3& exp394_cal_start_minute_control;
  T4& exp394_cal_start_hour_control;
  T5& exp394_cal_stop_minute_control;
  T6& exp394_cal_stop_hour_control;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
Bindings_exp452_program_select_set_action_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&) -> Bindings_exp452_program_select_set_action_0<T0, T1, T2, T3, T4, T5, T6>;

template <class T0, class T1, class T2>
struct Bindings_exp380_operation_mode_control_set_action_0 {
  T0& runtime;
  T1& exp380_operation_mode_control;
  T2& oemw_prepare_descriptor_preview;
};
template <class T0, class T1, class T2>
Bindings_exp380_operation_mode_control_set_action_0(T0&, T1&, T2&) -> Bindings_exp380_operation_mode_control_set_action_0<T0, T1, T2>;

template <class T0>
struct Bindings_e853_start_on_press_0 {
  T0& e853_record;
};
template <class T0>
Bindings_e853_start_on_press_0(T0&) -> Bindings_e853_start_on_press_0<T0>;

template <class T0, class T1, class T2>
struct Bindings_svc13_041d_trial_abort_on_press_0 {
  T0& runtime;
  T1& svc13_trial_status;
  T2& svc36_stop_trial_enable;
};
template <class T0, class T1, class T2>
Bindings_svc13_041d_trial_abort_on_press_0(T0&, T1&, T2&) -> Bindings_svc13_041d_trial_abort_on_press_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_svcclk_sync_once_on_press_0 {
  T0& runtime;
  T1& service_ha_time;
  T2& service_clock_sync_status;
};
template <class T0, class T1, class T2>
Bindings_svcclk_sync_once_on_press_0(T0&, T1&, T2&) -> Bindings_svcclk_sync_once_on_press_0<T0, T1, T2>;

template <class T0, class T1>
struct Bindings_svcclk_native_refresh_once_on_press_0 {
  T0& runtime;
  T1& service_clock_sync_status;
};
template <class T0, class T1>
Bindings_svcclk_native_refresh_once_on_press_0(T0&, T1&) -> Bindings_svcclk_native_refresh_once_on_press_0<T0, T1>;

template <class T0, class T1, class T2>
struct Bindings_cal32_read_selected_on_press_0 {
  T0& runtime;
  T1& cal32_status;
  T2& c5ds_calendar_manual_read;
};
template <class T0, class T1, class T2>
Bindings_cal32_read_selected_on_press_0(T0&, T1&, T2&) -> Bindings_cal32_read_selected_on_press_0<T0, T1, T2>;

template <class T0, class T1, class T2>
struct Bindings_thermia_hw_topup_oneshot_on_press_0 {
  T0& runtime;
  T1& exp378_status;
  T2& oemw_prepare_descriptor_preview;
};
template <class T0, class T1, class T2>
Bindings_thermia_hw_topup_oneshot_on_press_0(T0&, T1&, T2&) -> Bindings_thermia_hw_topup_oneshot_on_press_0<T0, T1, T2>;

template <class T0, class T1>
struct Bindings_w2r25_start_heating_acceptance_on_press_0 {
  T0& runtime;
  T1& oemw_descriptor_preview_status;
};
template <class T0, class T1>
Bindings_w2r25_start_heating_acceptance_on_press_0(T0&, T1&) -> Bindings_w2r25_start_heating_acceptance_on_press_0<T0, T1>;

template <class T0, class T1>
struct Bindings_main01_m3_arm_current_refresh_on_press_0 {
  T0& runtime;
  T1& thermia_write_last_event;
};
template <class T0, class T1>
Bindings_main01_m3_arm_current_refresh_on_press_0(T0&, T1&) -> Bindings_main01_m3_arm_current_refresh_on_press_0<T0, T1>;

template <class T0, class T1>
struct Bindings_svc5_0410_read_once_on_press_0 {
  T0& runtime;
  T1& svc5_0410_status;
};
template <class T0, class T1>
Bindings_svc5_0410_read_once_on_press_0(T0&, T1&) -> Bindings_svc5_0410_read_once_on_press_0<T0, T1>;

template <class T0, class T1, class T2, class T3, class T4, class T5>
struct Bindings_s92_manual_dcm_start_on_press_0 {
  T0& runtime;
  T1& waveshare_rs485_direction;
  T2& main01_m6_transition;
  T3& thermia_write_active;
  T4& thermia_write_status;
  T5& thermia_write_stage_text;
};
template <class T0, class T1, class T2, class T3, class T4, class T5>
Bindings_s92_manual_dcm_start_on_press_0(T0&, T1&, T2&, T3&, T4&, T5&) -> Bindings_s92_manual_dcm_start_on_press_0<T0, T1, T2, T3, T4, T5>;

template <class T0, class T1>
struct Bindings_svc6_hj_one_shot_on_press_0_if_then_0 {
  T0& runtime;
  T1& main01_m3_arm_current_refresh;
};
template <class T0, class T1>
Bindings_svc6_hj_one_shot_on_press_0_if_then_0(T0&, T1&) -> Bindings_svc6_hj_one_shot_on_press_0_if_then_0<T0, T1>;

template <class T0, class T1>
struct Bindings_w2r33_trial_start_button_on_press_0 {
  T0& runtime;
  T1& s92_manual_dcm_start;
};
template <class T0, class T1>
Bindings_w2r33_trial_start_button_on_press_0(T0&, T1&) -> Bindings_w2r33_trial_start_button_on_press_0<T0, T1>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7>
struct Bindings_s92_manual_dcm_abort_on_press_0 {
  T0& runtime;
  T1& cal32_status;
  T2& svc16_auto_cold_status;
  T3& waveshare_rs485_direction;
  T4& w104_paged_resync_status;
  T5& main01_m6_transition;
  T6& thermia_write_active;
  T7& thermia_write_status;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7>
Bindings_s92_manual_dcm_abort_on_press_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&) -> Bindings_s92_manual_dcm_abort_on_press_0<T0, T1, T2, T3, T4, T5, T6, T7>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8>
struct Bindings_interval_0_then_0 {
  T0& runtime;
  T1& c5dh_periodic_current_enabled;
  T2& w2r97_alarm_read_once;
  T3& svc5_0410_auto_enabled;
  T4& svc5_0410_status;
  T5& svc5_0410_read_once;
  T6& c5ds_cal_auto_enabled;
  T7& c5ds_calendar_manual_read;
  T8& svc28_refresh_enable;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8>
Bindings_interval_0_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&) -> Bindings_interval_0_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8>;

template <class T0, class T1, class T2, class T3, class T4>
struct Bindings_interval_1_then_0 {
  T0& runtime;
  T1& cal32_status;
  T2& thermia_bus_healthy;
  T3& w2r59_write_user_enabled;
  T4& c5ds_calendar_manual_read;
};
template <class T0, class T1, class T2, class T3, class T4>
Bindings_interval_1_then_0(T0&, T1&, T2&, T3&, T4&) -> Bindings_interval_1_then_0<T0, T1, T2, T3, T4>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
struct Bindings_interval_2_then_0 {
  T0& runtime;
  T1& svc36_stop_trial_enable;
  T2& svc13_trial_status;
  T3& svc36_request;
  T4& svc46_queue_status;
  T5& svc58_topology_permission;
  T6& thermia_bus_healthy;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
Bindings_interval_2_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&) -> Bindings_interval_2_then_0<T0, T1, T2, T3, T4, T5, T6>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7>
struct Bindings_interval_4_then_0 {
  T0& runtime;
  T1& service_clock_sync_status;
  T2& svcclk_auto_sync_enable;
  T3& service_clock_auto_sync_status;
  T4& service_ha_time;
  T5& svcclk_daily_last_write_epoch;
  T6& svcclk_daily_last_check_epoch;
  T7& svcclk_sync_once;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7>
Bindings_interval_4_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&) -> Bindings_interval_4_then_0<T0, T1, T2, T3, T4, T5, T6, T7>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14>
struct Bindings_interval_7_then_0 {
  T0& svc1_setting_054;
  T1& svc1_setting_055;
  T2& svc1_setting_067;
  T3& svc1_setting_079;
  T4& svc1_setting_090;
  T5& svc1_setting_091;
  T6& svc1_setting_092;
  T7& svc1_setting_093;
  T8& svc1_setting_094;
  T9& svc1_setting_143;
  T10& svc1_setting_145;
  T11& svc1_setting_146;
  T12& svc1_setting_147;
  T13& svc1_setting_148;
  T14& svc1_catalogue_status;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14>
Bindings_interval_7_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&) -> Bindings_interval_7_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13>
struct Bindings_interval_8_then_0 {
  T0& runtime;
  T1& c5ds_calendar_manual_read;
  T2& cal32_status;
  T3& cal32_start_minute;
  T4& cal32_start_hour;
  T5& cal32_stop_minute;
  T6& cal32_stop_hour;
  T7& cal26_mode_select;
  T8& cal26_start_day;
  T9& cal26_start_month;
  T10& cal26_start_year;
  T11& cal26_stop_day;
  T12& cal26_stop_month;
  T13& cal26_stop_year;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13>
Bindings_interval_8_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&) -> Bindings_interval_8_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13>;

template <class T0, class T1, class T2, class T3>
struct Bindings_interval_9_then_0 {
  T0& runtime;
  T1& cal32_status;
  T2& cal32_nonf1_dispatch;
  T3& c5ds_calendar_manual_read;
};
template <class T0, class T1, class T2, class T3>
Bindings_interval_9_then_0(T0&, T1&, T2&, T3&) -> Bindings_interval_9_then_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
struct Bindings_interval_10_then_0 {
  T0& runtime;
  T1& c5ds_calendar_manual_read;
  T2& w2r87_f3_status;
  T3& w2r87_f3_start_minute;
  T4& w2r87_f3_start_hour;
  T5& w2r87_f3_stop_minute;
  T6& w2r87_f3_stop_hour;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
Bindings_interval_10_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&) -> Bindings_interval_10_then_0<T0, T1, T2, T3, T4, T5, T6>;

template <class T0, class T1>
struct Bindings_interval_11_then_0 {
  T0& runtime;
  T1& w2r25_start_heating_acceptance;
};
template <class T0, class T1>
Bindings_interval_11_then_0(T0&, T1&) -> Bindings_interval_11_then_0<T0, T1>;

template <class T0, class T1>
struct Bindings_interval_11_then_1 {
  T0& runtime;
  T1& oemw_prepare_descriptor_preview;
};
template <class T0, class T1>
Bindings_interval_11_then_1(T0&, T1&) -> Bindings_interval_11_then_1<T0, T1>;

template <class T0, class T1, class T2, class T3>
struct Bindings_interval_15_then_0 {
  T0& runtime;
  T1& s92_manual_dcm_start;
  T2& thermia_write_status;
  T3& thermia_write_stage_text;
};
template <class T0, class T1, class T2, class T3>
Bindings_interval_15_then_0(T0&, T1&, T2&, T3&) -> Bindings_interval_15_then_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44>
struct Bindings_interval_16_then_0 {
  T0& runtime;
  T1& w2r33_trial_start_button;
  T2& svc16_auto_cold_status;
  T3& w2r52_controller_gap_one_shot;
  T4& s92_manual_dcm_start;
  T5& main01_m6_transition;
  T6& thermia_write_status;
  T7& thermia_write_stage_text;
  T8& thermia_write_last_event;
  T9& waveshare_rs485_direction;
  T10& thermia_write_active;
  T11& w104_paged_resync_status;
  T12& w1_heating_curve_candidate_control;
  T13& oemw_descriptor_preview_status;
  T14& exp452_status;
  T15& exp379_hyst_low_control;
  T16& exp380_operation_mode_control;
  T17& thermia_write_heating_curve_target_control;
  T18& thermia_write_heating_min_target_control;
  T19& thermia_write_heating_max_target_control;
  T20& thermia_write_curve_plus5_target_control;
  T21& thermia_write_curve_zero_target_control;
  T22& thermia_write_curve_minus5_target_control;
  T23& thermia_write_heating_stop_target_control;
  T24& thermia_write_reduced_temperature_target_control;
  T25& thermia_write_room_factor_target_control;
  T26& thermia_write_room_setpoint_target_control;
  T27& exp379_cooling_enabled_control;
  T28& exp379_cooling_temp_control;
  T29& exp379_cooling_active_control;
  T30& exp379_cooling_time_control;
  T31& exp379_room_sensor_control;
  T32& exp379_hyst_high_control;
  T33& exp379_status;
  T34& exp380_status;
  T35& exp378_sww_enabled_control;
  T36& exp378_sww_mode_control;
  T37& exp378_opstart_ht_control;
  T38& exp378_verwarmingstijd_control;
  T39& exp378_status;
  T40& thermia_write_runtime_active_sensor;
  T41& thermia_write_runtime_fc16_ack_sensor;
  T42& thermia_write_runtime_0708_reply_sensor;
  T43& thermia_write_write_confirmed_sensor;
  T44& c5dh_periodic_current_enabled;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44>
Bindings_interval_16_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&) -> Bindings_interval_16_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44>;

template <class T0, class T1, class T2, class T3>
struct Bindings_interval_17_then_0 {
  T0& runtime;
  T1& exp452_status;
  T2& w2r56_calendar_batch_dispatch;
  T3& w2r37_calendar_read_selected;
};
template <class T0, class T1, class T2, class T3>
Bindings_interval_17_then_0(T0&, T1&, T2&, T3&) -> Bindings_interval_17_then_0<T0, T1, T2, T3>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39>
struct Bindings_interval_20_then_0 {
  T0& runtime;
  T1& thermia_bus_healthy;
  T2& thermia_high_pressure;
  T3& thermia_compressor_frequency;
  T4& thermia_compressor_current;
  T5& thermia_fan_speed;
  T6& thermia_expansion_valve_steps;
  T7& thermia_condenser_in;
  T8& thermia_condenser_out;
  T9& thermia_condenser_delta_t;
  T10& thermia_refrigerant_temperature_1;
  T11& thermia_discharge_gas_temperature;
  T12& thermia_refrigerant_temperature_2;
  T13& thermia_average_outdoor_temperature;
  T14& thermia_compressor_temperature;
  T15& thermia_target_temperature;
  T16& thermia_outdoor_unit_operating_state_raw;
  T17& thermia_outdoor_unit_status_flags;
  T18& thermia_commanded_target_temperature;
  T19& thermia_mode_request_raw;
  T20& thermia_demand_raw;
  T21& thermia_compressor_running;
  T22& thermia_compressor_starting;
  T23& thermia_outdoor_fan_running;
  T24& thermia_outdoor_unit_state;
  T25& thermia_heating_context;
  T26& thermia_dhw_context;
  T27& thermia_cooling_context;
  T28& thermia_outdoor_unit_enabled;
  T29& dev081_defrost_direct;
  T30& thermia_operating_mode;
  T31& thermia_mode_request;
  T32& thermia_outdoor_unit_command_0007;
  T33& thermia_outdoor_unit_command_0008;
  T34& thermia_heating_active;
  T35& thermia_dhw_active;
  T36& thermia_cooling_active;
  T37& native_odu_compressor_down_alarm;
  T38& dev081_defrost_oem;
  T39& main01_m6_transition;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39>
Bindings_interval_20_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&) -> Bindings_interval_20_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10>
struct Bindings_interval_21_then_0 {
  T0& runtime;
  T1& thermia_compressor_running;
  T2& thermia_compressor_starting;
  T3& thermia_heating_active;
  T4& thermia_dhw_active;
  T5& thermia_cooling_active;
  T6& dev081_defrost_direct;
  T7& dev084_known_fault;
  T8& dev084_operating_activity;
  T9& dev084_operating_state;
  T10& dev084_operating_quality;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10>
Bindings_interval_21_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&) -> Bindings_interval_21_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13>
struct Bindings_interval_22_then_0 {
  T0& runtime;
  T1& thermia_condenser_delta_t;
  T2& thermia_compressor_running;
  T3& thermia_heating_active;
  T4& thermia_dhw_active;
  T5& thermia_cooling_active;
  T6& dev081_defrost_direct;
  T7& service_ha_time;
  T8& dev085_electrical;
  T9& dev085_flow;
  T10& dev085_thermal;
  T11& dev085_cop;
  T12& dev085_eer;
  T13& dev085_quality;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13>
Bindings_interval_22_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&) -> Bindings_interval_22_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54, class T55, class T56, class T57>
struct Bindings_interval_23_then_0 {
  T0& runtime;
  T1& thermia_demand_raw;
  T2& e851_pump;
  T3& e851_pump_diff;
  T4& dev081_defrost_direct;
  T5& e851_defrost;
  T6& e851_defrost_source;
  T7& e851_d_count;
  T8& e851_d_last;
  T9& e851_d_mean;
  T10& thermia_condenser_out;
  T11& thermia_condenser_delta_t;
  T12& thermia_average_outdoor_temperature;
  T13& e851_lift;
  T14& thermia_compressor_running;
  T15& thermia_heating_active;
  T16& thermia_dhw_active;
  T17& thermia_cooling_active;
  T18& e851_ref_thermal;
  T19& e851_ref_electric;
  T20& e851_ref_cop;
  T21& e851_q0;
  T22& e851_q1;
  T23& e851_q2;
  T24& e851_q3;
  T25& service_ha_time;
  T26& e851_flow;
  T27& e851_heat;
  T28& thermia_compressor_current;
  T29& thermia_compressor_frequency;
  T30& e856_gain;
  T31& e856_base;
  T32& e856_power_sensor;
  T33& e856_total_sensor;
  T34& e856_day_sensor;
  T35& e856_cov_sensor;
  T36& e856_day_cov_sensor;
  T37& e856_cop_sensor;
  T38& e856_cop_total_sensor;
  T39& e856_cop_day_sensor;
  T40& e856_paired_e_day_sensor;
  T41& e856_paired_q_day_sensor;
  T42& e856_paired_cov_day_sensor;
  T43& e856_paired_cov_sensor;
  T44& e856_quality;
  T45& e851_quality;
  T46& e851_energy_0_total;
  T47& e851_energy_0_day;
  T48& e851_coverage_0;
  T49& e851_energy_1_total;
  T50& e851_energy_1_day;
  T51& e851_coverage_1;
  T52& e851_energy_2_total;
  T53& e851_energy_2_day;
  T54& e851_coverage_2;
  T55& e851_energy_3_total;
  T56& e851_energy_3_day;
  T57& e851_coverage_3;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49, class T50, class T51, class T52, class T53, class T54, class T55, class T56, class T57>
Bindings_interval_23_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&, T45&, T46&, T47&, T48&, T49&, T50&, T51&, T52&, T53&, T54&, T55&, T56&, T57&) -> Bindings_interval_23_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47, T48, T49, T50, T51, T52, T53, T54, T55, T56, T57>;

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
struct Bindings_interval_24_then_0 {
  T0& runtime;
  T1& thermia_compressor_frequency;
  T2& thermia_compressor_current;
  T3& thermia_high_pressure;
  T4& thermia_condenser_out;
  T5& thermia_average_outdoor_temperature;
  T6& thermia_discharge_gas_temperature;
  T7& dev081_defrost_direct;
  T8& thermia_heating_active;
  T9& thermia_dhw_active;
  T10& thermia_cooling_active;
  T11& e852_sat_abs;
  T12& e852_sat_gauge;
  T13& e852_approach_abs;
  T14& e852_approach_gauge;
  T15& e852_pressure_reference;
  T16& e852_sat;
  T17& e852_approach;
  T18& e852_discharge;
  T19& e852_lift;
  T20& e852_carnot;
  T21& e852_current_index;
  T22& e852_gas_water;
  T23& e852_quality;
};
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23>
Bindings_interval_24_then_0(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&) -> Bindings_interval_24_then_0<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23>;

template <class T0, class T1>
struct Bindings_interval_25_then_0 {
  T0& runtime;
  T1& e853_record;
};
template <class T0, class T1>
Bindings_interval_25_then_0(T0&, T1&) -> Bindings_interval_25_then_0<T0, T1>;

} // namespace thermia_clean
