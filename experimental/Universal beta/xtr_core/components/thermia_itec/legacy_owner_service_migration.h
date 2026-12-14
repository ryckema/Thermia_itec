#pragma once
#include <type_traits>
#include <esphome/core/hal.h>
#include <esphome/core/log.h>
#include "native_build_policy.h"
#include "rs485_owner_io.h"
#include "universal_native_engine.h"
namespace thermia_clean::native_engine {
using namespace esphome;
template<class T> inline decltype(auto) owner_object(T& v) { if constexpr(std::is_pointer_v<T>) return *v; else return (v); }
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55,class T56,class T57,class T58,class T59,class T60,class T61,class T62,class T63,class T64,class T65,class T66,class T67,class T68,class T69,class T70,class T71,class T72,class T73,class T74,class T75,class T76,class T77,class T78,class T79,class T80,class T81,class T82,class T83,class T84,class T85,class T86,class T87,class T88,class T89,class T90,class T91,class T92,class T93,class T94,class T95,class T96,class T97,class T98,class T99,class T100,class T101,class T102,class T103,class T104,class T105,class T106,class T107,class T108,class T109,class T110,class T111,class T112,class T113,class T114,class T115,class T116,class T117,class T118,class T119,class T120,class T121,class T122,class T123,class T124,class T125,class T126,class T127,class T128,class T129,class T130,class T131,class T132,class T133,class T134,class T135,class T136,class T137,class T138,class T139,class T140,class T141,class T142,class T143,class T144,class T145,class T146,class T147,class T148,class T149,class T150,class T151,class T152,class T153,class T154,class T155,class T156,class T157,class T158,class T159,class T160,class T161,class T162,class T163,class T164,class T165,class T166,class T167,class T168,class T169,class T170,class T171,class T172,class T173,class T174,class T175,class T176,class T177,class T178,class T179,class T180,class T181,class T182,class T183,class T184,class T185,class T186,class T187,class T188,class T189,class T190,class T191,class T192,class T193,class T194,class T195,class T196,class T197,class T198,class T199,class T200,class T201,class T202,class T203,class T204,class T205,class T206,class T207,class T208,class T209,class T210,class T211,class T212,class T213,class T214,class T215,class T216,class T217,class T218,class T219,class T220,class T221,class T222,class T223,class T224,class T225,class T226,class T227,class T228,class T229,class T230,class T231,class T232,class T233,class T234,class T235,class T236,class T237,class T238,class T239,class T240,class T241,class T242,class T243,class T244,class T245,class T246,class T247,class T248,class T249,class T250,class T251,class T252,class T253,class T254,class T255,class T256,class T257,class T258,class T259,class T260,class T261,class T262,class T263,class T264,class T265,class T266,class T267,class T268,class T269,class T270,class T271,class T272,class T273,class T274,class T275,class T276,class T277,class T278,class T279,class T280,class T281> struct LegacyOwnerBindings {
  T0& c5ac_cold_join_sparse;
  T1& c5ad_first_join_used;
  T2& c5ag_origin;
  T3& c5ai_rearm_used;
  T4& c5al_auto_current_armed;
  T5& c5al_followup_0870_ms;
  T6& c5al_handoff_epoch;
  T7& c5an_oem_085f_first_ack_used;
  T8& c5av_first_join_read_pending;
  T9& c5av_first_join_read_used;
  T10& c5aw_runtime_first_ack_used;
  T11& c5ax_info_acked_mask;
  T12& c5ax_info_request_ms;
  T13& c5ay_prefix_epoch;
  T14& c5ay_prefix_tx_count;
  T15& c5az_first_normal_ack_ms;
  T16& c5ba_followup_count;
  T17& c5bb_alarm_read_pending;
  T18& c5bb_alarm_read_used;
  T19& c5bc_idle_repeat_count;
  T20& c5bc_idle_repeat_pending;
  T21& c5bo_auto_rejoin_attempted;
  T22& c5ce_retained_0884_ack_epoch;
  T23& c5cf_042e_ack_epoch;
  T24& c5cg_first_0884_ack_epoch;
  T25& c5do_evu1_words;
  T26& c5do_evu2_words;
  T27& c5do_evu3_words;
  T28& c5do_reduct1_words;
  T29& c5do_reduct2_words;
  T30& c5do_reduct3_words;
  T31& c5do_silent1_words;
  T32& c5do_silent2_words;
  T33& c5do_silent3_words;
  T34& c5v_07e4_handoff_epoch;
  T35& cal26_page_done;
  T36& cal26_sends;
  T37& cal26_step_ms;
  T38& cal26_target;
  T39& cal32_batch_active;
  T40& cal32_batch_count;
  T41& cal32_batch_epoch;
  T42& cal32_batch_index;
  T43& cal32_batch_order;
  T44& cal32_batch_original;
  T45& cal32_batch_sends;
  T46& cal32_batch_started_ms;
  T47& cal32_batch_step_ms;
  T48& cal32_batch_target;
  T49& cal32_batch_wait;
  T50& cal32_loaded;
  T51& cal32_mode;
  T52& cal32_programmed;
  T53& cal32_selected;
  T54& cal32_source_epoch;
  T55& cal32_source_ms;
  T56& cal32_stage;
  T57& cm930u_install_profile;
  T58& cm930u_native_conflict;
  T59& cm930u_trial_route;
  T60& cm930u_xtr_selected;
  T61& native_cfg_cooling_dirty_mask;
  T62& native_calendar_editor_start_hour;
  T63& native_calendar_editor_start_minute;
  T64& native_calendar_editor_stop_hour;
  T65& native_calendar_editor_stop_minute;
  T66& native_calendar_editor_weekday_mask;
  T67& native_semantic_cache_ms;
  T68& native_semantic_page_count;
  T69& native_semantic_original;
  T70& native_semantic_page;
  T71& native_semantic_target;
  T72& native_semantic_word;
  T73& native_semantic_descriptor;
  T74& observed_03e8_words;
  T75& observed_0442_words;
  T76& observed_0546_words;
  T77& observed_042e_words;
  T78& native_calendar_read_seen_mask;
  T79& native_calendar_read_selected_program;
  T80& native_calendar_read_snapshot_valid;
  T81& native_calendar_read_state;
  T82& m6s_epoch;
  T83& m6s_generation;
  T84& m6s_oldest_ms;
  T85& main01_cm930_shadow_epoch;
  T86& main01_cm930_shadow_state;
  T87& main01_cm930_shadow_version;
  T88& main01_m3_refresh_armed_ms;
  T89& main01_m3_refresh_session_epoch;
  T90& main01_m6_physical_tx_total;
  T91& main01_m6_refresh_active;
  T92& main01_m6_session_epoch;
  T93& main01_m6_session_state;
  T94& main01_m6_transition;
  T95& main01_native_accepted_epoch;
  T96& native_app_flags;
  T97& native_app_times;
  T98& native_bus_counters_clean;
  T99& native_cal_f1_words;
  T100& native_calendar_setting_write_hold;
  T101& native_current_register_bank;
  T102& native_heating_cache_words;
  T103& native_legacy_lifecycle_sync_valid;
  T104& native_register_metadata;
  T105& native_rx_page_ms;
  T106& native_rx_page_valid;
  T107& native_session_order_floor;
  T108& native_startup_ack_used;
  T109& native_transaction_state;
  T110& oemw_alert_mask;
  T111& oemw_alert_pending;
  T112& oemw_alert_register;
  T113& oemw_count;
  T114& oemw_descriptor;
  T115& oemw_desired;
  T116& oemw_epoch;
  T117& oemw_original;
  T118& oemw_page;
  T119& oemw_page_snapshot;
  T120& oemw_physical_attempts;
  T121& oemw_read_mask;
  T122& oemw_read_pending;
  T123& oemw_read_register;
  T124& oemw_word;
  T125& s92_recovery_runtime_epoch;
  T126& s92_rejoin_approved;
  T127& s92_v5_ambiguous_count;
  T128& s92_v5_crc_shadow_disagreements;
  T129& svc16_auto_cold_armed;
  T130& svc16_auto_cold_status;
  T131& svc1_words;
  T132& svc22_delete_epoch;
  T133& svc22_delete_pending;
  T134& svc22_delete_slot;
  T135& svc25_delete_baseline;
  T136& svc25_delete_phase;
  T137& svc32_peer_latched;
  T138& svc61_heat_cool_pair;
  T139& svcclk_arm_ms;
  T140& svcclk_attempts;
  T141& svcclk_desired;
  T142& svcclk_epoch;
  T143& svcclk_selector_ms;
  T144& svcclk_state;
  T145& thermia_bus_healthy;
  T146& thermia_last_valid_frame_ms;
  T147& thermia_parser_resync_count;
  T148& thermia_rx_buffer_drop_count;
  T149& thermia_uart;
  T150& thermia_write_last_event;
  T151& thermia_write_runtime_0708_reply_sensor;
  T152& thermia_write_runtime_active_sensor;
  T153& thermia_write_stage_text;
  T154& thermia_write_status;
  T155& w1_curve_arm_ms;
  T156& w1_curve_armed;
  T157& w1_curve_original_at_arm;
  T158& w1_curve_page_sent_count;
  T159& w1_curve_selector_sent;
  T160& w1_curve_session_epoch;
  T161& w2_curve_controller_readbacks;
  T162& w2_curve_desired_pending;
  T163& w2_curve_page_tx_ms;
  T164& w2_curve_tx_budget;
  T165& w2r20_heating_group_used;
  T166& w2r25_heating_session_active;
  T167& w2r25_heating_session_epoch;
  T168& w2r36_abort_latched;
  T169& w2r37_calendar_snapshot_epoch;
  T170& w2r37_calendar_snapshot_ms;
  T171& w2r38_calendar_field_plan;
  T172& w2r38_calendar_plan_count;
  T173& w2r38_calendar_plan_epoch;
  T174& w2r38_calendar_plan_program;
  T175& w2r39_calendar_trial_arm_ms;
  T176& w2r39_calendar_trial_used;
  T177& w2r42_editor_commit_ms;
  T178& w2r42_editor_desired;
  T179& w2r42_editor_original;
  T180& w2r42_editor_page;
  T181& w2r42_editor_program;
  T182& w2r42_editor_reg;
  T183& w2r54_cal_trial_arm_ms;
  T184& w2r54_cal_trial_epoch;
  T185& w2r54_cal_trial_sends;
  T186& w2r56_batch_active;
  T187& w2r56_batch_count;
  T188& w2r56_batch_epoch;
  T189& w2r56_batch_index;
  T190& w2r56_batch_order;
  T191& w2r56_batch_original;
  T192& w2r56_batch_started_ms;
  T193& w2r56_batch_target;
  T194& w2r56_batch_wait_receipt;
  T195& w2r59_write_user_enabled;
  T196& w2r63_hw_trial_commit_descriptor;
  T197& w2r63_hw_trial_commit_epoch;
  T198& w2r63_hw_trial_commit_ms;
  T199& w2r65_trial_commit_descriptor;
  T200& w2r65_trial_commit_epoch;
  T201& w2r65_trial_commit_ms;
  T202& w2r67_batch_program;
  T203& w2r68_fast_active;
  T204& w2r68_fast_changes;
  T205& w2r68_fast_mask;
  T206& w2r68_fast_page;
  T207& w2r6_descriptor_geometry;
  T208& w2r79f_write_user_manual_lockout;
  T209& w2r85_ext_batch;
  T210& waveshare_rs485_direction;
  T211& write_active;
  T212& write_arm_ms;
  T213& write_config_synced;
  T214& write_dirty_mask;
  T215& write_drop_baseline;
  T216& write_hot_rejoin_complete_ms;
  T217& write_hot_rejoin_export_complete;
  T218& write_hot_rejoin_in_progress;
  T219& write_hot_rejoin_wait_runtime;
  T220& write_page_cache_valid;
  T221& write_peer_fc16_ack_count;
  T222& write_peer_fc17_count;
  T223& write_pending_valid;
  T224& write_recovery_attempted;
  T225& write_recovery_in_progress;
  T226& write_recovery_success_count;
  T227& write_resume_done;
  T228& write_resume_pages_acked;
  T229& write_resume_start_ms;
  T230& write_resume_started;
  T231& write_resync_baseline;
  T232& write_runtime_0708_reply_count;
  T233& write_runtime_enter_ms;
  T234& write_runtime_fc16_ack_count;
  T235& write_runtime_last_ack_start;
  T236& write_runtime_last_service_ms;
  T237& write_runtime_unknown_fc03_count;
  T238& write_runtime_unknown_fc16_count;
  T239& write_semantic_response_count;
  T240& write_silence_seen;
  T241& write_stage;
  T242& write_tx_used;
  T243& write_write_state;
  T244& c5dn_hydraulic_rx_ms;
  T245& c5dn_hydraulic_words;
  T246& main01_cm930_info_product_code;
  T247& main01_cm930_info_product_epoch;
  T248& native_current_page_epoch;
  T249& native_current_page_rx_ms;
  T250& native_physical_ledger_idle;
  T251& svc13_arm_ms;
  T252& svc13_epoch;
  T253& svc13_selector_ms;
  T254& svc13_snapshot;
  T255& svc13_state;
  T256& svc13_tx_pages;
  T257& svc13_used;
  T258& svc15_original;
  T259& svc15_target;
  T260& svc36_offset;
  T261& svc36_stop_trial_enable;
  T262& svc38_is_trial;
  T263& svc38_valid;
  T264& svc40_permission_epoch;
  T265& svc40_permission_ms;
  T266& svc43_count;
  T267& svc43_mask;
  T268& svc43_page;
  T269& svc43_word;
  T270& svc52_is_optimum;
  T271& svc52_pair_valid;
  T272& svc58_topology_epoch;
  T273& svc58_topology_permission;
  T274& w2r65_0820_ms;
  T275& w2r65_0820_words;
  T276& native_service_owned_metadata;
  T277& native_service_owned_words;
  T278& svc5_0410_22_rx_ms;
  T279& svc8_0410_owned_ack_epoch;
  T280& svc8_0410_owned_ack_ms;
  T281& svc5_0410_lockout;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55,class T56,class T57,class T58,class T59,class T60,class T61,class T62,class T63,class T64,class T65,class T66,class T67,class T68,class T69,class T70,class T71,class T72,class T73,class T74,class T75,class T76,class T77,class T78,class T79,class T80,class T81,class T82,class T83,class T84,class T85,class T86,class T87,class T88,class T89,class T90,class T91,class T92,class T93,class T94,class T95,class T96,class T97,class T98,class T99,class T100,class T101,class T102,class T103,class T104,class T105,class T106,class T107,class T108,class T109,class T110,class T111,class T112,class T113,class T114,class T115,class T116,class T117,class T118,class T119,class T120,class T121,class T122,class T123,class T124,class T125,class T126,class T127,class T128,class T129,class T130,class T131,class T132,class T133,class T134,class T135,class T136,class T137,class T138,class T139,class T140,class T141,class T142,class T143,class T144,class T145,class T146,class T147,class T148,class T149,class T150,class T151,class T152,class T153,class T154,class T155,class T156,class T157,class T158,class T159,class T160,class T161,class T162,class T163,class T164,class T165,class T166,class T167,class T168,class T169,class T170,class T171,class T172,class T173,class T174,class T175,class T176,class T177,class T178,class T179,class T180,class T181,class T182,class T183,class T184,class T185,class T186,class T187,class T188,class T189,class T190,class T191,class T192,class T193,class T194,class T195,class T196,class T197,class T198,class T199,class T200,class T201,class T202,class T203,class T204,class T205,class T206,class T207,class T208,class T209,class T210,class T211,class T212,class T213,class T214,class T215,class T216,class T217,class T218,class T219,class T220,class T221,class T222,class T223,class T224,class T225,class T226,class T227,class T228,class T229,class T230,class T231,class T232,class T233,class T234,class T235,class T236,class T237,class T238,class T239,class T240,class T241,class T242,class T243,class T244,class T245,class T246,class T247,class T248,class T249,class T250,class T251,class T252,class T253,class T254,class T255,class T256,class T257,class T258,class T259,class T260,class T261,class T262,class T263,class T264,class T265,class T266,class T267,class T268,class T269,class T270,class T271,class T272,class T273,class T274,class T275,class T276,class T277,class T278,class T279,class T280,class T281> LegacyOwnerBindings(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&,T43&,T44&,T45&,T46&,T47&,T48&,T49&,T50&,T51&,T52&,T53&,T54&,T55&,T56&,T57&,T58&,T59&,T60&,T61&,T62&,T63&,T64&,T65&,T66&,T67&,T68&,T69&,T70&,T71&,T72&,T73&,T74&,T75&,T76&,T77&,T78&,T79&,T80&,T81&,T82&,T83&,T84&,T85&,T86&,T87&,T88&,T89&,T90&,T91&,T92&,T93&,T94&,T95&,T96&,T97&,T98&,T99&,T100&,T101&,T102&,T103&,T104&,T105&,T106&,T107&,T108&,T109&,T110&,T111&,T112&,T113&,T114&,T115&,T116&,T117&,T118&,T119&,T120&,T121&,T122&,T123&,T124&,T125&,T126&,T127&,T128&,T129&,T130&,T131&,T132&,T133&,T134&,T135&,T136&,T137&,T138&,T139&,T140&,T141&,T142&,T143&,T144&,T145&,T146&,T147&,T148&,T149&,T150&,T151&,T152&,T153&,T154&,T155&,T156&,T157&,T158&,T159&,T160&,T161&,T162&,T163&,T164&,T165&,T166&,T167&,T168&,T169&,T170&,T171&,T172&,T173&,T174&,T175&,T176&,T177&,T178&,T179&,T180&,T181&,T182&,T183&,T184&,T185&,T186&,T187&,T188&,T189&,T190&,T191&,T192&,T193&,T194&,T195&,T196&,T197&,T198&,T199&,T200&,T201&,T202&,T203&,T204&,T205&,T206&,T207&,T208&,T209&,T210&,T211&,T212&,T213&,T214&,T215&,T216&,T217&,T218&,T219&,T220&,T221&,T222&,T223&,T224&,T225&,T226&,T227&,T228&,T229&,T230&,T231&,T232&,T233&,T234&,T235&,T236&,T237&,T238&,T239&,T240&,T241&,T242&,T243&,T244&,T245&,T246&,T247&,T248&,T249&,T250&,T251&,T252&,T253&,T254&,T255&,T256&,T257&,T258&,T259&,T260&,T261&,T262&,T263&,T264&,T265&,T266&,T267&,T268&,T269&,T270&,T271&,T272&,T273&,T274&,T275&,T276&,T277&,T278&,T279&,T280&,T281&)->LegacyOwnerBindings<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42,T43,T44,T45,T46,T47,T48,T49,T50,T51,T52,T53,T54,T55,T56,T57,T58,T59,T60,T61,T62,T63,T64,T65,T66,T67,T68,T69,T70,T71,T72,T73,T74,T75,T76,T77,T78,T79,T80,T81,T82,T83,T84,T85,T86,T87,T88,T89,T90,T91,T92,T93,T94,T95,T96,T97,T98,T99,T100,T101,T102,T103,T104,T105,T106,T107,T108,T109,T110,T111,T112,T113,T114,T115,T116,T117,T118,T119,T120,T121,T122,T123,T124,T125,T126,T127,T128,T129,T130,T131,T132,T133,T134,T135,T136,T137,T138,T139,T140,T141,T142,T143,T144,T145,T146,T147,T148,T149,T150,T151,T152,T153,T154,T155,T156,T157,T158,T159,T160,T161,T162,T163,T164,T165,T166,T167,T168,T169,T170,T171,T172,T173,T174,T175,T176,T177,T178,T179,T180,T181,T182,T183,T184,T185,T186,T187,T188,T189,T190,T191,T192,T193,T194,T195,T196,T197,T198,T199,T200,T201,T202,T203,T204,T205,T206,T207,T208,T209,T210,T211,T212,T213,T214,T215,T216,T217,T218,T219,T220,T221,T222,T223,T224,T225,T226,T227,T228,T229,T230,T231,T232,T233,T234,T235,T236,T237,T238,T239,T240,T241,T242,T243,T244,T245,T246,T247,T248,T249,T250,T251,T252,T253,T254,T255,T256,T257,T258,T259,T260,T261,T262,T263,T264,T265,T266,T267,T268,T269,T270,T271,T272,T273,T274,T275,T276,T277,T278,T279,T280,T281>;
template<class R,class Bytes,class Slave,class Fc,class Revoke,class Partial,class Qualified,class Info,class Engine,class Modern,class ForeignRefs,class ForeignCfg,class Word,class Approval>
inline bool legacy_owner_migration(R& refs,Bytes& bytes,Slave& slave,Fc& fc,Revoke& s92_rx_revoke_authority,Partial& c5bj_proven_partial_04a6_resume,Qualified& c5di_setup_or_qualified_runtime,Info& info_completion_offer,Engine& engine,const Modern* modern,bool cm930u_isolated_offer,ForeignRefs& foreign_refs,ForeignCfg& foreign_cfg,Word& u16,Approval& build_universal_fc23_response,bool cm930_xtr_native_enabled,bool cm930_modern_trial_enabled,bool cm930_atec_trial_enabled,const uint8_t* payload,size_t length) {
#define TH_OWNER_ACTIVE 1
#define TH_OWNER_REF(name) TH_OWNER_REF_##name
#define TH_OWNER_REF_c5ac_cold_join_sparse refs.c5ac_cold_join_sparse
#define TH_OWNER_REF_c5ad_first_join_used refs.c5ad_first_join_used
#define TH_OWNER_REF_c5ag_origin refs.c5ag_origin
#define TH_OWNER_REF_c5ai_rearm_used refs.c5ai_rearm_used
#define TH_OWNER_REF_c5al_auto_current_armed refs.c5al_auto_current_armed
#define TH_OWNER_REF_c5al_followup_0870_ms refs.c5al_followup_0870_ms
#define TH_OWNER_REF_c5al_handoff_epoch refs.c5al_handoff_epoch
#define TH_OWNER_REF_c5an_oem_085f_first_ack_used refs.c5an_oem_085f_first_ack_used
#define TH_OWNER_REF_c5av_first_join_read_pending refs.c5av_first_join_read_pending
#define TH_OWNER_REF_c5av_first_join_read_used refs.c5av_first_join_read_used
#define TH_OWNER_REF_c5aw_runtime_first_ack_used refs.c5aw_runtime_first_ack_used
#define TH_OWNER_REF_c5ax_info_acked_mask refs.c5ax_info_acked_mask
#define TH_OWNER_REF_c5ax_info_request_ms refs.c5ax_info_request_ms
#define TH_OWNER_REF_c5ay_prefix_epoch refs.c5ay_prefix_epoch
#define TH_OWNER_REF_c5ay_prefix_tx_count refs.c5ay_prefix_tx_count
#define TH_OWNER_REF_c5az_first_normal_ack_ms refs.c5az_first_normal_ack_ms
#define TH_OWNER_REF_c5ba_followup_count refs.c5ba_followup_count
#define TH_OWNER_REF_c5bb_alarm_read_pending refs.c5bb_alarm_read_pending
#define TH_OWNER_REF_c5bb_alarm_read_used refs.c5bb_alarm_read_used
#define TH_OWNER_REF_c5bc_idle_repeat_count refs.c5bc_idle_repeat_count
#define TH_OWNER_REF_c5bc_idle_repeat_pending refs.c5bc_idle_repeat_pending
#define TH_OWNER_REF_c5bo_auto_rejoin_attempted refs.c5bo_auto_rejoin_attempted
#define TH_OWNER_REF_c5ce_retained_0884_ack_epoch refs.c5ce_retained_0884_ack_epoch
#define TH_OWNER_REF_c5cf_042e_ack_epoch refs.c5cf_042e_ack_epoch
#define TH_OWNER_REF_c5cg_first_0884_ack_epoch refs.c5cg_first_0884_ack_epoch
#define TH_OWNER_REF_c5do_evu1_words refs.c5do_evu1_words
#define TH_OWNER_REF_c5do_evu2_words refs.c5do_evu2_words
#define TH_OWNER_REF_c5do_evu3_words refs.c5do_evu3_words
#define TH_OWNER_REF_c5do_reduct1_words refs.c5do_reduct1_words
#define TH_OWNER_REF_c5do_reduct2_words refs.c5do_reduct2_words
#define TH_OWNER_REF_c5do_reduct3_words refs.c5do_reduct3_words
#define TH_OWNER_REF_c5do_silent1_words refs.c5do_silent1_words
#define TH_OWNER_REF_c5do_silent2_words refs.c5do_silent2_words
#define TH_OWNER_REF_c5do_silent3_words refs.c5do_silent3_words
#define TH_OWNER_REF_c5v_07e4_handoff_epoch refs.c5v_07e4_handoff_epoch
#define TH_OWNER_REF_cal26_page_done refs.cal26_page_done
#define TH_OWNER_REF_cal26_sends refs.cal26_sends
#define TH_OWNER_REF_cal26_step_ms refs.cal26_step_ms
#define TH_OWNER_REF_cal26_target refs.cal26_target
#define TH_OWNER_REF_cal32_batch_active refs.cal32_batch_active
#define TH_OWNER_REF_cal32_batch_count refs.cal32_batch_count
#define TH_OWNER_REF_cal32_batch_epoch refs.cal32_batch_epoch
#define TH_OWNER_REF_cal32_batch_index refs.cal32_batch_index
#define TH_OWNER_REF_cal32_batch_order refs.cal32_batch_order
#define TH_OWNER_REF_cal32_batch_original refs.cal32_batch_original
#define TH_OWNER_REF_cal32_batch_sends refs.cal32_batch_sends
#define TH_OWNER_REF_cal32_batch_started_ms refs.cal32_batch_started_ms
#define TH_OWNER_REF_cal32_batch_step_ms refs.cal32_batch_step_ms
#define TH_OWNER_REF_cal32_batch_target refs.cal32_batch_target
#define TH_OWNER_REF_cal32_batch_wait refs.cal32_batch_wait
#define TH_OWNER_REF_cal32_loaded refs.cal32_loaded
#define TH_OWNER_REF_cal32_mode refs.cal32_mode
#define TH_OWNER_REF_cal32_programmed refs.cal32_programmed
#define TH_OWNER_REF_cal32_selected refs.cal32_selected
#define TH_OWNER_REF_cal32_source_epoch refs.cal32_source_epoch
#define TH_OWNER_REF_cal32_source_ms refs.cal32_source_ms
#define TH_OWNER_REF_cal32_stage refs.cal32_stage
#define TH_OWNER_REF_cm930u_install_profile refs.cm930u_install_profile
#define TH_OWNER_REF_cm930u_native_conflict refs.cm930u_native_conflict
#define TH_OWNER_REF_cm930u_trial_route refs.cm930u_trial_route
#define TH_OWNER_REF_cm930u_xtr_selected refs.cm930u_xtr_selected
#define TH_OWNER_REF_native_cfg_cooling_dirty_mask refs.native_cfg_cooling_dirty_mask
#define TH_OWNER_REF_native_calendar_editor_start_hour refs.native_calendar_editor_start_hour
#define TH_OWNER_REF_native_calendar_editor_start_minute refs.native_calendar_editor_start_minute
#define TH_OWNER_REF_native_calendar_editor_stop_hour refs.native_calendar_editor_stop_hour
#define TH_OWNER_REF_native_calendar_editor_stop_minute refs.native_calendar_editor_stop_minute
#define TH_OWNER_REF_native_calendar_editor_weekday_mask refs.native_calendar_editor_weekday_mask
#define TH_OWNER_REF_native_semantic_cache_ms refs.native_semantic_cache_ms
#define TH_OWNER_REF_native_semantic_page_count refs.native_semantic_page_count
#define TH_OWNER_REF_native_semantic_original refs.native_semantic_original
#define TH_OWNER_REF_native_semantic_page refs.native_semantic_page
#define TH_OWNER_REF_native_semantic_target refs.native_semantic_target
#define TH_OWNER_REF_native_semantic_word refs.native_semantic_word
#define TH_OWNER_REF_native_semantic_descriptor refs.native_semantic_descriptor
#define TH_OWNER_REF_observed_03e8_words refs.observed_03e8_words
#define TH_OWNER_REF_observed_0442_words refs.observed_0442_words
#define TH_OWNER_REF_observed_0546_words refs.observed_0546_words
#define TH_OWNER_REF_observed_042e_words refs.observed_042e_words
#define TH_OWNER_REF_native_calendar_read_seen_mask refs.native_calendar_read_seen_mask
#define TH_OWNER_REF_native_calendar_read_selected_program refs.native_calendar_read_selected_program
#define TH_OWNER_REF_native_calendar_read_snapshot_valid refs.native_calendar_read_snapshot_valid
#define TH_OWNER_REF_native_calendar_read_state refs.native_calendar_read_state
#define TH_OWNER_REF_m6s_epoch refs.m6s_epoch
#define TH_OWNER_REF_m6s_generation refs.m6s_generation
#define TH_OWNER_REF_m6s_oldest_ms refs.m6s_oldest_ms
#define TH_OWNER_REF_main01_cm930_shadow_epoch refs.main01_cm930_shadow_epoch
#define TH_OWNER_REF_main01_cm930_shadow_state refs.main01_cm930_shadow_state
#define TH_OWNER_REF_main01_cm930_shadow_version refs.main01_cm930_shadow_version
#define TH_OWNER_REF_main01_m3_refresh_armed_ms refs.main01_m3_refresh_armed_ms
#define TH_OWNER_REF_main01_m3_refresh_session_epoch refs.main01_m3_refresh_session_epoch
#define TH_OWNER_REF_main01_m6_physical_tx_total refs.main01_m6_physical_tx_total
#define TH_OWNER_REF_main01_m6_refresh_active refs.main01_m6_refresh_active
#define TH_OWNER_REF_main01_m6_session_epoch refs.main01_m6_session_epoch
#define TH_OWNER_REF_main01_m6_session_state refs.main01_m6_session_state
#define TH_OWNER_REF_main01_m6_transition owner_object(refs.main01_m6_transition)
#define TH_OWNER_REF_main01_native_accepted_epoch refs.main01_native_accepted_epoch
#define TH_OWNER_REF_native_app_flags refs.native_app_flags
#define TH_OWNER_REF_native_app_times refs.native_app_times
#define TH_OWNER_REF_native_bus_counters_clean refs.native_bus_counters_clean
#define TH_OWNER_REF_native_cal_f1_words refs.native_cal_f1_words
#define TH_OWNER_REF_native_calendar_setting_write_hold refs.native_calendar_setting_write_hold
#define TH_OWNER_REF_native_current_register_bank refs.native_current_register_bank
#define TH_OWNER_REF_native_heating_cache_words refs.native_heating_cache_words
#define TH_OWNER_REF_native_legacy_lifecycle_sync_valid refs.native_legacy_lifecycle_sync_valid
#define TH_OWNER_REF_native_register_metadata refs.native_register_metadata
#define TH_OWNER_REF_native_rx_page_ms refs.native_rx_page_ms
#define TH_OWNER_REF_native_rx_page_valid refs.native_rx_page_valid
#define TH_OWNER_REF_native_session_order_floor refs.native_session_order_floor
#define TH_OWNER_REF_native_startup_ack_used refs.native_startup_ack_used
#define TH_OWNER_REF_native_transaction_state refs.native_transaction_state
#define TH_OWNER_REF_oemw_alert_mask refs.oemw_alert_mask
#define TH_OWNER_REF_oemw_alert_pending refs.oemw_alert_pending
#define TH_OWNER_REF_oemw_alert_register refs.oemw_alert_register
#define TH_OWNER_REF_oemw_count refs.oemw_count
#define TH_OWNER_REF_oemw_descriptor refs.oemw_descriptor
#define TH_OWNER_REF_oemw_desired refs.oemw_desired
#define TH_OWNER_REF_oemw_epoch refs.oemw_epoch
#define TH_OWNER_REF_oemw_original refs.oemw_original
#define TH_OWNER_REF_oemw_page refs.oemw_page
#define TH_OWNER_REF_oemw_page_snapshot refs.oemw_page_snapshot
#define TH_OWNER_REF_oemw_physical_attempts refs.oemw_physical_attempts
#define TH_OWNER_REF_oemw_read_mask refs.oemw_read_mask
#define TH_OWNER_REF_oemw_read_pending refs.oemw_read_pending
#define TH_OWNER_REF_oemw_read_register refs.oemw_read_register
#define TH_OWNER_REF_oemw_word refs.oemw_word
#define TH_OWNER_REF_s92_recovery_runtime_epoch refs.s92_recovery_runtime_epoch
#define TH_OWNER_REF_s92_rejoin_approved refs.s92_rejoin_approved
#define TH_OWNER_REF_s92_v5_ambiguous_count refs.s92_v5_ambiguous_count
#define TH_OWNER_REF_s92_v5_crc_shadow_disagreements refs.s92_v5_crc_shadow_disagreements
#define TH_OWNER_REF_svc16_auto_cold_armed refs.svc16_auto_cold_armed
#define TH_OWNER_REF_svc16_auto_cold_status owner_object(refs.svc16_auto_cold_status)
#define TH_OWNER_REF_svc1_words refs.svc1_words
#define TH_OWNER_REF_svc22_delete_epoch refs.svc22_delete_epoch
#define TH_OWNER_REF_svc22_delete_pending refs.svc22_delete_pending
#define TH_OWNER_REF_svc22_delete_slot refs.svc22_delete_slot
#define TH_OWNER_REF_svc25_delete_baseline refs.svc25_delete_baseline
#define TH_OWNER_REF_svc25_delete_phase refs.svc25_delete_phase
#define TH_OWNER_REF_svc32_peer_latched refs.svc32_peer_latched
#define TH_OWNER_REF_svc61_heat_cool_pair refs.svc61_heat_cool_pair
#define TH_OWNER_REF_svcclk_arm_ms refs.svcclk_arm_ms
#define TH_OWNER_REF_svcclk_attempts refs.svcclk_attempts
#define TH_OWNER_REF_svcclk_desired refs.svcclk_desired
#define TH_OWNER_REF_svcclk_epoch refs.svcclk_epoch
#define TH_OWNER_REF_svcclk_selector_ms refs.svcclk_selector_ms
#define TH_OWNER_REF_svcclk_state refs.svcclk_state
#define TH_OWNER_REF_thermia_bus_healthy owner_object(refs.thermia_bus_healthy)
#define TH_OWNER_REF_thermia_last_valid_frame_ms refs.thermia_last_valid_frame_ms
#define TH_OWNER_REF_thermia_parser_resync_count refs.thermia_parser_resync_count
#define TH_OWNER_REF_thermia_rx_buffer_drop_count refs.thermia_rx_buffer_drop_count
#define TH_OWNER_REF_thermia_uart owner_object(refs.thermia_uart)
#define TH_OWNER_REF_thermia_write_last_event owner_object(refs.thermia_write_last_event)
#define TH_OWNER_REF_thermia_write_runtime_0708_reply_sensor owner_object(refs.thermia_write_runtime_0708_reply_sensor)
#define TH_OWNER_REF_thermia_write_runtime_active_sensor owner_object(refs.thermia_write_runtime_active_sensor)
#define TH_OWNER_REF_thermia_write_stage_text owner_object(refs.thermia_write_stage_text)
#define TH_OWNER_REF_thermia_write_status owner_object(refs.thermia_write_status)
#define TH_OWNER_REF_w1_curve_arm_ms refs.w1_curve_arm_ms
#define TH_OWNER_REF_w1_curve_armed refs.w1_curve_armed
#define TH_OWNER_REF_w1_curve_original_at_arm refs.w1_curve_original_at_arm
#define TH_OWNER_REF_w1_curve_page_sent_count refs.w1_curve_page_sent_count
#define TH_OWNER_REF_w1_curve_selector_sent refs.w1_curve_selector_sent
#define TH_OWNER_REF_w1_curve_session_epoch refs.w1_curve_session_epoch
#define TH_OWNER_REF_w2_curve_controller_readbacks refs.w2_curve_controller_readbacks
#define TH_OWNER_REF_w2_curve_desired_pending refs.w2_curve_desired_pending
#define TH_OWNER_REF_w2_curve_page_tx_ms refs.w2_curve_page_tx_ms
#define TH_OWNER_REF_w2_curve_tx_budget refs.w2_curve_tx_budget
#define TH_OWNER_REF_w2r20_heating_group_used refs.w2r20_heating_group_used
#define TH_OWNER_REF_w2r25_heating_session_active refs.w2r25_heating_session_active
#define TH_OWNER_REF_w2r25_heating_session_epoch refs.w2r25_heating_session_epoch
#define TH_OWNER_REF_w2r36_abort_latched refs.w2r36_abort_latched
#define TH_OWNER_REF_w2r37_calendar_snapshot_epoch refs.w2r37_calendar_snapshot_epoch
#define TH_OWNER_REF_w2r37_calendar_snapshot_ms refs.w2r37_calendar_snapshot_ms
#define TH_OWNER_REF_w2r38_calendar_field_plan refs.w2r38_calendar_field_plan
#define TH_OWNER_REF_w2r38_calendar_plan_count refs.w2r38_calendar_plan_count
#define TH_OWNER_REF_w2r38_calendar_plan_epoch refs.w2r38_calendar_plan_epoch
#define TH_OWNER_REF_w2r38_calendar_plan_program refs.w2r38_calendar_plan_program
#define TH_OWNER_REF_w2r39_calendar_trial_arm_ms refs.w2r39_calendar_trial_arm_ms
#define TH_OWNER_REF_w2r39_calendar_trial_used refs.w2r39_calendar_trial_used
#define TH_OWNER_REF_w2r42_editor_commit_ms refs.w2r42_editor_commit_ms
#define TH_OWNER_REF_w2r42_editor_desired refs.w2r42_editor_desired
#define TH_OWNER_REF_w2r42_editor_original refs.w2r42_editor_original
#define TH_OWNER_REF_w2r42_editor_page refs.w2r42_editor_page
#define TH_OWNER_REF_w2r42_editor_program refs.w2r42_editor_program
#define TH_OWNER_REF_w2r42_editor_reg refs.w2r42_editor_reg
#define TH_OWNER_REF_w2r54_cal_trial_arm_ms refs.w2r54_cal_trial_arm_ms
#define TH_OWNER_REF_w2r54_cal_trial_epoch refs.w2r54_cal_trial_epoch
#define TH_OWNER_REF_w2r54_cal_trial_sends refs.w2r54_cal_trial_sends
#define TH_OWNER_REF_w2r56_batch_active refs.w2r56_batch_active
#define TH_OWNER_REF_w2r56_batch_count refs.w2r56_batch_count
#define TH_OWNER_REF_w2r56_batch_epoch refs.w2r56_batch_epoch
#define TH_OWNER_REF_w2r56_batch_index refs.w2r56_batch_index
#define TH_OWNER_REF_w2r56_batch_order refs.w2r56_batch_order
#define TH_OWNER_REF_w2r56_batch_original refs.w2r56_batch_original
#define TH_OWNER_REF_w2r56_batch_started_ms refs.w2r56_batch_started_ms
#define TH_OWNER_REF_w2r56_batch_target refs.w2r56_batch_target
#define TH_OWNER_REF_w2r56_batch_wait_receipt refs.w2r56_batch_wait_receipt
#define TH_OWNER_REF_w2r59_write_user_enabled owner_object(refs.w2r59_write_user_enabled)
#define TH_OWNER_REF_w2r63_hw_trial_commit_descriptor refs.w2r63_hw_trial_commit_descriptor
#define TH_OWNER_REF_w2r63_hw_trial_commit_epoch refs.w2r63_hw_trial_commit_epoch
#define TH_OWNER_REF_w2r63_hw_trial_commit_ms refs.w2r63_hw_trial_commit_ms
#define TH_OWNER_REF_w2r65_trial_commit_descriptor refs.w2r65_trial_commit_descriptor
#define TH_OWNER_REF_w2r65_trial_commit_epoch refs.w2r65_trial_commit_epoch
#define TH_OWNER_REF_w2r65_trial_commit_ms refs.w2r65_trial_commit_ms
#define TH_OWNER_REF_w2r67_batch_program refs.w2r67_batch_program
#define TH_OWNER_REF_w2r68_fast_active refs.w2r68_fast_active
#define TH_OWNER_REF_w2r68_fast_changes refs.w2r68_fast_changes
#define TH_OWNER_REF_w2r68_fast_mask refs.w2r68_fast_mask
#define TH_OWNER_REF_w2r68_fast_page refs.w2r68_fast_page
#define TH_OWNER_REF_w2r6_descriptor_geometry refs.w2r6_descriptor_geometry
#define TH_OWNER_REF_w2r79f_write_user_manual_lockout refs.w2r79f_write_user_manual_lockout
#define TH_OWNER_REF_w2r85_ext_batch refs.w2r85_ext_batch
#define TH_OWNER_REF_waveshare_rs485_direction owner_object(refs.waveshare_rs485_direction)
#define TH_OWNER_REF_write_active refs.write_active
#define TH_OWNER_REF_write_arm_ms refs.write_arm_ms
#define TH_OWNER_REF_write_config_synced refs.write_config_synced
#define TH_OWNER_REF_write_dirty_mask refs.write_dirty_mask
#define TH_OWNER_REF_write_drop_baseline refs.write_drop_baseline
#define TH_OWNER_REF_write_hot_rejoin_complete_ms refs.write_hot_rejoin_complete_ms
#define TH_OWNER_REF_write_hot_rejoin_export_complete refs.write_hot_rejoin_export_complete
#define TH_OWNER_REF_write_hot_rejoin_in_progress refs.write_hot_rejoin_in_progress
#define TH_OWNER_REF_write_hot_rejoin_wait_runtime refs.write_hot_rejoin_wait_runtime
#define TH_OWNER_REF_write_page_cache_valid refs.write_page_cache_valid
#define TH_OWNER_REF_write_peer_fc16_ack_count refs.write_peer_fc16_ack_count
#define TH_OWNER_REF_write_peer_fc17_count refs.write_peer_fc17_count
#define TH_OWNER_REF_write_pending_valid refs.write_pending_valid
#define TH_OWNER_REF_write_recovery_attempted refs.write_recovery_attempted
#define TH_OWNER_REF_write_recovery_in_progress refs.write_recovery_in_progress
#define TH_OWNER_REF_write_recovery_success_count refs.write_recovery_success_count
#define TH_OWNER_REF_write_resume_done refs.write_resume_done
#define TH_OWNER_REF_write_resume_pages_acked refs.write_resume_pages_acked
#define TH_OWNER_REF_write_resume_start_ms refs.write_resume_start_ms
#define TH_OWNER_REF_write_resume_started refs.write_resume_started
#define TH_OWNER_REF_write_resync_baseline refs.write_resync_baseline
#define TH_OWNER_REF_write_runtime_0708_reply_count refs.write_runtime_0708_reply_count
#define TH_OWNER_REF_write_runtime_enter_ms refs.write_runtime_enter_ms
#define TH_OWNER_REF_write_runtime_fc16_ack_count refs.write_runtime_fc16_ack_count
#define TH_OWNER_REF_write_runtime_last_ack_start refs.write_runtime_last_ack_start
#define TH_OWNER_REF_write_runtime_last_service_ms refs.write_runtime_last_service_ms
#define TH_OWNER_REF_write_runtime_unknown_fc03_count refs.write_runtime_unknown_fc03_count
#define TH_OWNER_REF_write_runtime_unknown_fc16_count refs.write_runtime_unknown_fc16_count
#define TH_OWNER_REF_write_semantic_response_count refs.write_semantic_response_count
#define TH_OWNER_REF_write_silence_seen refs.write_silence_seen
#define TH_OWNER_REF_write_stage refs.write_stage
#define TH_OWNER_REF_write_tx_used refs.write_tx_used
#define TH_OWNER_REF_write_write_state refs.write_write_state
#define TH_OWNER_REF_c5dn_hydraulic_rx_ms refs.c5dn_hydraulic_rx_ms
#define TH_OWNER_REF_c5dn_hydraulic_words refs.c5dn_hydraulic_words
#define TH_OWNER_REF_main01_cm930_info_product_code refs.main01_cm930_info_product_code
#define TH_OWNER_REF_main01_cm930_info_product_epoch refs.main01_cm930_info_product_epoch
#define TH_OWNER_REF_native_current_page_epoch refs.native_current_page_epoch
#define TH_OWNER_REF_native_current_page_rx_ms refs.native_current_page_rx_ms
#define TH_OWNER_REF_native_physical_ledger_idle refs.native_physical_ledger_idle
#define TH_OWNER_REF_svc13_arm_ms refs.svc13_arm_ms
#define TH_OWNER_REF_svc13_epoch refs.svc13_epoch
#define TH_OWNER_REF_svc13_selector_ms refs.svc13_selector_ms
#define TH_OWNER_REF_svc13_snapshot refs.svc13_snapshot
#define TH_OWNER_REF_svc13_state refs.svc13_state
#define TH_OWNER_REF_svc13_tx_pages refs.svc13_tx_pages
#define TH_OWNER_REF_svc13_used refs.svc13_used
#define TH_OWNER_REF_svc15_original refs.svc15_original
#define TH_OWNER_REF_svc15_target refs.svc15_target
#define TH_OWNER_REF_svc36_offset refs.svc36_offset
#define TH_OWNER_REF_svc36_stop_trial_enable owner_object(refs.svc36_stop_trial_enable)
#define TH_OWNER_REF_svc38_is_trial refs.svc38_is_trial
#define TH_OWNER_REF_svc38_valid refs.svc38_valid
#define TH_OWNER_REF_svc40_permission_epoch refs.svc40_permission_epoch
#define TH_OWNER_REF_svc40_permission_ms refs.svc40_permission_ms
#define TH_OWNER_REF_svc43_count refs.svc43_count
#define TH_OWNER_REF_svc43_mask refs.svc43_mask
#define TH_OWNER_REF_svc43_page refs.svc43_page
#define TH_OWNER_REF_svc43_word refs.svc43_word
#define TH_OWNER_REF_svc52_is_optimum refs.svc52_is_optimum
#define TH_OWNER_REF_svc52_pair_valid refs.svc52_pair_valid
#define TH_OWNER_REF_svc58_topology_epoch refs.svc58_topology_epoch
#define TH_OWNER_REF_svc58_topology_permission owner_object(refs.svc58_topology_permission)
#define TH_OWNER_REF_w2r65_0820_ms refs.w2r65_0820_ms
#define TH_OWNER_REF_w2r65_0820_words refs.w2r65_0820_words
#define TH_OWNER_REF_native_service_owned_metadata refs.native_service_owned_metadata
#define TH_OWNER_REF_native_service_owned_words refs.native_service_owned_words
#define TH_OWNER_REF_svc5_0410_22_rx_ms refs.svc5_0410_22_rx_ms
#define TH_OWNER_REF_svc8_0410_owned_ack_epoch refs.svc8_0410_owned_ack_epoch
#define TH_OWNER_REF_svc8_0410_owned_ack_ms refs.svc8_0410_owned_ack_ms
#define TH_OWNER_REF_svc5_0410_lockout refs.svc5_0410_lockout
#include "legacy_owner_body.h"
#undef TH_OWNER_REF_native_service_owned_metadata
#undef TH_OWNER_REF_native_service_owned_words
#undef TH_OWNER_REF_svc5_0410_22_rx_ms
#undef TH_OWNER_REF_svc8_0410_owned_ack_epoch
#undef TH_OWNER_REF_svc8_0410_owned_ack_ms
#undef TH_OWNER_REF_svc5_0410_lockout
#undef TH_OWNER_REF_c5dn_hydraulic_rx_ms
#undef TH_OWNER_REF_c5dn_hydraulic_words
#undef TH_OWNER_REF_main01_cm930_info_product_code
#undef TH_OWNER_REF_main01_cm930_info_product_epoch
#undef TH_OWNER_REF_native_current_page_epoch
#undef TH_OWNER_REF_native_current_page_rx_ms
#undef TH_OWNER_REF_native_physical_ledger_idle
#undef TH_OWNER_REF_svc13_arm_ms
#undef TH_OWNER_REF_svc13_epoch
#undef TH_OWNER_REF_svc13_selector_ms
#undef TH_OWNER_REF_svc13_snapshot
#undef TH_OWNER_REF_svc13_state
#undef TH_OWNER_REF_svc13_tx_pages
#undef TH_OWNER_REF_svc13_used
#undef TH_OWNER_REF_svc15_original
#undef TH_OWNER_REF_svc15_target
#undef TH_OWNER_REF_svc36_offset
#undef TH_OWNER_REF_svc36_stop_trial_enable
#undef TH_OWNER_REF_svc38_is_trial
#undef TH_OWNER_REF_svc38_valid
#undef TH_OWNER_REF_svc40_permission_epoch
#undef TH_OWNER_REF_svc40_permission_ms
#undef TH_OWNER_REF_svc43_count
#undef TH_OWNER_REF_svc43_mask
#undef TH_OWNER_REF_svc43_page
#undef TH_OWNER_REF_svc43_word
#undef TH_OWNER_REF_svc52_is_optimum
#undef TH_OWNER_REF_svc52_pair_valid
#undef TH_OWNER_REF_svc58_topology_epoch
#undef TH_OWNER_REF_svc58_topology_permission
#undef TH_OWNER_REF_w2r65_0820_ms
#undef TH_OWNER_REF_w2r65_0820_words

#undef TH_OWNER_REF_c5ac_cold_join_sparse
#undef TH_OWNER_REF_c5ad_first_join_used
#undef TH_OWNER_REF_c5ag_origin
#undef TH_OWNER_REF_c5ai_rearm_used
#undef TH_OWNER_REF_c5al_auto_current_armed
#undef TH_OWNER_REF_c5al_followup_0870_ms
#undef TH_OWNER_REF_c5al_handoff_epoch
#undef TH_OWNER_REF_c5an_oem_085f_first_ack_used
#undef TH_OWNER_REF_c5av_first_join_read_pending
#undef TH_OWNER_REF_c5av_first_join_read_used
#undef TH_OWNER_REF_c5aw_runtime_first_ack_used
#undef TH_OWNER_REF_c5ax_info_acked_mask
#undef TH_OWNER_REF_c5ax_info_request_ms
#undef TH_OWNER_REF_c5ay_prefix_epoch
#undef TH_OWNER_REF_c5ay_prefix_tx_count
#undef TH_OWNER_REF_c5az_first_normal_ack_ms
#undef TH_OWNER_REF_c5ba_followup_count
#undef TH_OWNER_REF_c5bb_alarm_read_pending
#undef TH_OWNER_REF_c5bb_alarm_read_used
#undef TH_OWNER_REF_c5bc_idle_repeat_count
#undef TH_OWNER_REF_c5bc_idle_repeat_pending
#undef TH_OWNER_REF_c5bo_auto_rejoin_attempted
#undef TH_OWNER_REF_c5ce_retained_0884_ack_epoch
#undef TH_OWNER_REF_c5cf_042e_ack_epoch
#undef TH_OWNER_REF_c5cg_first_0884_ack_epoch
#undef TH_OWNER_REF_c5do_evu1_words
#undef TH_OWNER_REF_c5do_evu2_words
#undef TH_OWNER_REF_c5do_evu3_words
#undef TH_OWNER_REF_c5do_reduct1_words
#undef TH_OWNER_REF_c5do_reduct2_words
#undef TH_OWNER_REF_c5do_reduct3_words
#undef TH_OWNER_REF_c5do_silent1_words
#undef TH_OWNER_REF_c5do_silent2_words
#undef TH_OWNER_REF_c5do_silent3_words
#undef TH_OWNER_REF_c5v_07e4_handoff_epoch
#undef TH_OWNER_REF_cal26_page_done
#undef TH_OWNER_REF_cal26_sends
#undef TH_OWNER_REF_cal26_step_ms
#undef TH_OWNER_REF_cal26_target
#undef TH_OWNER_REF_cal32_batch_active
#undef TH_OWNER_REF_cal32_batch_count
#undef TH_OWNER_REF_cal32_batch_epoch
#undef TH_OWNER_REF_cal32_batch_index
#undef TH_OWNER_REF_cal32_batch_order
#undef TH_OWNER_REF_cal32_batch_original
#undef TH_OWNER_REF_cal32_batch_sends
#undef TH_OWNER_REF_cal32_batch_started_ms
#undef TH_OWNER_REF_cal32_batch_step_ms
#undef TH_OWNER_REF_cal32_batch_target
#undef TH_OWNER_REF_cal32_batch_wait
#undef TH_OWNER_REF_cal32_loaded
#undef TH_OWNER_REF_cal32_mode
#undef TH_OWNER_REF_cal32_programmed
#undef TH_OWNER_REF_cal32_selected
#undef TH_OWNER_REF_cal32_source_epoch
#undef TH_OWNER_REF_cal32_source_ms
#undef TH_OWNER_REF_cal32_stage
#undef TH_OWNER_REF_cm930u_install_profile
#undef TH_OWNER_REF_cm930u_native_conflict
#undef TH_OWNER_REF_cm930u_trial_route
#undef TH_OWNER_REF_cm930u_xtr_selected
#undef TH_OWNER_REF_native_cfg_cooling_dirty_mask
#undef TH_OWNER_REF_native_calendar_editor_start_hour
#undef TH_OWNER_REF_native_calendar_editor_start_minute
#undef TH_OWNER_REF_native_calendar_editor_stop_hour
#undef TH_OWNER_REF_native_calendar_editor_stop_minute
#undef TH_OWNER_REF_native_calendar_editor_weekday_mask
#undef TH_OWNER_REF_native_semantic_cache_ms
#undef TH_OWNER_REF_native_semantic_page_count
#undef TH_OWNER_REF_native_semantic_original
#undef TH_OWNER_REF_native_semantic_page
#undef TH_OWNER_REF_native_semantic_target
#undef TH_OWNER_REF_native_semantic_word
#undef TH_OWNER_REF_native_semantic_descriptor
#undef TH_OWNER_REF_observed_03e8_words
#undef TH_OWNER_REF_observed_0442_words
#undef TH_OWNER_REF_observed_0546_words
#undef TH_OWNER_REF_observed_042e_words
#undef TH_OWNER_REF_native_calendar_read_seen_mask
#undef TH_OWNER_REF_native_calendar_read_selected_program
#undef TH_OWNER_REF_native_calendar_read_snapshot_valid
#undef TH_OWNER_REF_native_calendar_read_state
#undef TH_OWNER_REF_m6s_epoch
#undef TH_OWNER_REF_m6s_generation
#undef TH_OWNER_REF_m6s_oldest_ms
#undef TH_OWNER_REF_main01_cm930_shadow_epoch
#undef TH_OWNER_REF_main01_cm930_shadow_state
#undef TH_OWNER_REF_main01_cm930_shadow_version
#undef TH_OWNER_REF_main01_m3_refresh_armed_ms
#undef TH_OWNER_REF_main01_m3_refresh_session_epoch
#undef TH_OWNER_REF_main01_m6_physical_tx_total
#undef TH_OWNER_REF_main01_m6_refresh_active
#undef TH_OWNER_REF_main01_m6_session_epoch
#undef TH_OWNER_REF_main01_m6_session_state
#undef TH_OWNER_REF_main01_m6_transition
#undef TH_OWNER_REF_main01_native_accepted_epoch
#undef TH_OWNER_REF_native_app_flags
#undef TH_OWNER_REF_native_app_times
#undef TH_OWNER_REF_native_bus_counters_clean
#undef TH_OWNER_REF_native_cal_f1_words
#undef TH_OWNER_REF_native_calendar_setting_write_hold
#undef TH_OWNER_REF_native_current_register_bank
#undef TH_OWNER_REF_native_heating_cache_words
#undef TH_OWNER_REF_native_legacy_lifecycle_sync_valid
#undef TH_OWNER_REF_native_register_metadata
#undef TH_OWNER_REF_native_rx_page_ms
#undef TH_OWNER_REF_native_rx_page_valid
#undef TH_OWNER_REF_native_session_order_floor
#undef TH_OWNER_REF_native_startup_ack_used
#undef TH_OWNER_REF_native_transaction_state
#undef TH_OWNER_REF_oemw_alert_mask
#undef TH_OWNER_REF_oemw_alert_pending
#undef TH_OWNER_REF_oemw_alert_register
#undef TH_OWNER_REF_oemw_count
#undef TH_OWNER_REF_oemw_descriptor
#undef TH_OWNER_REF_oemw_desired
#undef TH_OWNER_REF_oemw_epoch
#undef TH_OWNER_REF_oemw_original
#undef TH_OWNER_REF_oemw_page
#undef TH_OWNER_REF_oemw_page_snapshot
#undef TH_OWNER_REF_oemw_physical_attempts
#undef TH_OWNER_REF_oemw_read_mask
#undef TH_OWNER_REF_oemw_read_pending
#undef TH_OWNER_REF_oemw_read_register
#undef TH_OWNER_REF_oemw_word
#undef TH_OWNER_REF_s92_recovery_runtime_epoch
#undef TH_OWNER_REF_s92_rejoin_approved
#undef TH_OWNER_REF_s92_v5_ambiguous_count
#undef TH_OWNER_REF_s92_v5_crc_shadow_disagreements
#undef TH_OWNER_REF_svc16_auto_cold_armed
#undef TH_OWNER_REF_svc16_auto_cold_status
#undef TH_OWNER_REF_svc1_words
#undef TH_OWNER_REF_svc22_delete_epoch
#undef TH_OWNER_REF_svc22_delete_pending
#undef TH_OWNER_REF_svc22_delete_slot
#undef TH_OWNER_REF_svc25_delete_baseline
#undef TH_OWNER_REF_svc25_delete_phase
#undef TH_OWNER_REF_svc32_peer_latched
#undef TH_OWNER_REF_svc61_heat_cool_pair
#undef TH_OWNER_REF_svcclk_arm_ms
#undef TH_OWNER_REF_svcclk_attempts
#undef TH_OWNER_REF_svcclk_desired
#undef TH_OWNER_REF_svcclk_epoch
#undef TH_OWNER_REF_svcclk_selector_ms
#undef TH_OWNER_REF_svcclk_state
#undef TH_OWNER_REF_thermia_bus_healthy
#undef TH_OWNER_REF_thermia_last_valid_frame_ms
#undef TH_OWNER_REF_thermia_parser_resync_count
#undef TH_OWNER_REF_thermia_rx_buffer_drop_count
#undef TH_OWNER_REF_thermia_uart
#undef TH_OWNER_REF_thermia_write_last_event
#undef TH_OWNER_REF_thermia_write_runtime_0708_reply_sensor
#undef TH_OWNER_REF_thermia_write_runtime_active_sensor
#undef TH_OWNER_REF_thermia_write_stage_text
#undef TH_OWNER_REF_thermia_write_status
#undef TH_OWNER_REF_w1_curve_arm_ms
#undef TH_OWNER_REF_w1_curve_armed
#undef TH_OWNER_REF_w1_curve_original_at_arm
#undef TH_OWNER_REF_w1_curve_page_sent_count
#undef TH_OWNER_REF_w1_curve_selector_sent
#undef TH_OWNER_REF_w1_curve_session_epoch
#undef TH_OWNER_REF_w2_curve_controller_readbacks
#undef TH_OWNER_REF_w2_curve_desired_pending
#undef TH_OWNER_REF_w2_curve_page_tx_ms
#undef TH_OWNER_REF_w2_curve_tx_budget
#undef TH_OWNER_REF_w2r20_heating_group_used
#undef TH_OWNER_REF_w2r25_heating_session_active
#undef TH_OWNER_REF_w2r25_heating_session_epoch
#undef TH_OWNER_REF_w2r36_abort_latched
#undef TH_OWNER_REF_w2r37_calendar_snapshot_epoch
#undef TH_OWNER_REF_w2r37_calendar_snapshot_ms
#undef TH_OWNER_REF_w2r38_calendar_field_plan
#undef TH_OWNER_REF_w2r38_calendar_plan_count
#undef TH_OWNER_REF_w2r38_calendar_plan_epoch
#undef TH_OWNER_REF_w2r38_calendar_plan_program
#undef TH_OWNER_REF_w2r39_calendar_trial_arm_ms
#undef TH_OWNER_REF_w2r39_calendar_trial_used
#undef TH_OWNER_REF_w2r42_editor_commit_ms
#undef TH_OWNER_REF_w2r42_editor_desired
#undef TH_OWNER_REF_w2r42_editor_original
#undef TH_OWNER_REF_w2r42_editor_page
#undef TH_OWNER_REF_w2r42_editor_program
#undef TH_OWNER_REF_w2r42_editor_reg
#undef TH_OWNER_REF_w2r54_cal_trial_arm_ms
#undef TH_OWNER_REF_w2r54_cal_trial_epoch
#undef TH_OWNER_REF_w2r54_cal_trial_sends
#undef TH_OWNER_REF_w2r56_batch_active
#undef TH_OWNER_REF_w2r56_batch_count
#undef TH_OWNER_REF_w2r56_batch_epoch
#undef TH_OWNER_REF_w2r56_batch_index
#undef TH_OWNER_REF_w2r56_batch_order
#undef TH_OWNER_REF_w2r56_batch_original
#undef TH_OWNER_REF_w2r56_batch_started_ms
#undef TH_OWNER_REF_w2r56_batch_target
#undef TH_OWNER_REF_w2r56_batch_wait_receipt
#undef TH_OWNER_REF_w2r59_write_user_enabled
#undef TH_OWNER_REF_w2r63_hw_trial_commit_descriptor
#undef TH_OWNER_REF_w2r63_hw_trial_commit_epoch
#undef TH_OWNER_REF_w2r63_hw_trial_commit_ms
#undef TH_OWNER_REF_w2r65_trial_commit_descriptor
#undef TH_OWNER_REF_w2r65_trial_commit_epoch
#undef TH_OWNER_REF_w2r65_trial_commit_ms
#undef TH_OWNER_REF_w2r67_batch_program
#undef TH_OWNER_REF_w2r68_fast_active
#undef TH_OWNER_REF_w2r68_fast_changes
#undef TH_OWNER_REF_w2r68_fast_mask
#undef TH_OWNER_REF_w2r68_fast_page
#undef TH_OWNER_REF_w2r6_descriptor_geometry
#undef TH_OWNER_REF_w2r79f_write_user_manual_lockout
#undef TH_OWNER_REF_w2r85_ext_batch
#undef TH_OWNER_REF_waveshare_rs485_direction
#undef TH_OWNER_REF_write_active
#undef TH_OWNER_REF_write_arm_ms
#undef TH_OWNER_REF_write_config_synced
#undef TH_OWNER_REF_write_dirty_mask
#undef TH_OWNER_REF_write_drop_baseline
#undef TH_OWNER_REF_write_hot_rejoin_complete_ms
#undef TH_OWNER_REF_write_hot_rejoin_export_complete
#undef TH_OWNER_REF_write_hot_rejoin_in_progress
#undef TH_OWNER_REF_write_hot_rejoin_wait_runtime
#undef TH_OWNER_REF_write_page_cache_valid
#undef TH_OWNER_REF_write_peer_fc16_ack_count
#undef TH_OWNER_REF_write_peer_fc17_count
#undef TH_OWNER_REF_write_pending_valid
#undef TH_OWNER_REF_write_recovery_attempted
#undef TH_OWNER_REF_write_recovery_in_progress
#undef TH_OWNER_REF_write_recovery_success_count
#undef TH_OWNER_REF_write_resume_done
#undef TH_OWNER_REF_write_resume_pages_acked
#undef TH_OWNER_REF_write_resume_start_ms
#undef TH_OWNER_REF_write_resume_started
#undef TH_OWNER_REF_write_resync_baseline
#undef TH_OWNER_REF_write_runtime_0708_reply_count
#undef TH_OWNER_REF_write_runtime_enter_ms
#undef TH_OWNER_REF_write_runtime_fc16_ack_count
#undef TH_OWNER_REF_write_runtime_last_ack_start
#undef TH_OWNER_REF_write_runtime_last_service_ms
#undef TH_OWNER_REF_write_runtime_unknown_fc03_count
#undef TH_OWNER_REF_write_runtime_unknown_fc16_count
#undef TH_OWNER_REF_write_semantic_response_count
#undef TH_OWNER_REF_write_silence_seen
#undef TH_OWNER_REF_write_stage
#undef TH_OWNER_REF_write_tx_used
#undef TH_OWNER_REF_write_write_state
#undef TH_OWNER_REF
#undef TH_OWNER_ACTIVE
}
} // namespace thermia_clean::native_engine
