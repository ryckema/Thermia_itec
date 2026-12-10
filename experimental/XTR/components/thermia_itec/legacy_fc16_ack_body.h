// Private shared legacy FC16_ACK statement body. Deliberately no include guard: included only
// by a profile wrapper within its existing frame callback. The inactive top-level include
// (ESPHome includes copies this header) emits no declarations.
#if defined(THERMIA_FC16_ACK_BODY_ACTIVE)
if (fc==0x10 && bytes.size()==8) {
  const bool echo03e8=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[0] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x03E8u,0x000Eu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[0],now_ms);
  const bool echo03fc=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[1] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x03FCu,0x000Bu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[1],now_ms);
  const bool echo0410=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[2] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0410u,0x0016u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[2],now_ms);
  const bool echo042e=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[3] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x042Eu,0x000Fu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[3],now_ms);
  const bool echo0442=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[4] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0442u,0x000Du},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[4],now_ms);
  const bool echo0456=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[5] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0456u,0x000Cu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[5],now_ms);
  const bool echo046a=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[6] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x046Au,0x0012u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[6],now_ms);
  const bool echo047e=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[7] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x047Eu,0x0013u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[7],now_ms);
  const bool echo0492=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[8] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0492u,0x000Bu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[8],now_ms);
  const bool echo04a6=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[9] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x04A6u,0x000Du},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[9],now_ms);
  const bool echo04ba=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[10] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x04BAu,0x0016u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[10],now_ms);
  const bool echo04d8=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[11] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x04D8u,0x001Bu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[11],now_ms);
  const bool echo04f6=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[12] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x04F6u,0x000Eu},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[12],now_ms);
  const bool echo050a=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[13] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x050Au,0x0013u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[13],now_ms);
  const bool echo051e=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[14] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x051Eu,0x000Au},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[14],now_ms);
  const bool echo0532=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[15] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0532u,0x0012u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[15],now_ms);
  const bool echo0546=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[16] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0546u,0x0014u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[16],now_ms);
  const bool echo055a=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[17] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x055Au,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[17],now_ms);
  const bool echo057b=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[18] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x057Bu,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[18],now_ms);
  const bool echo059c=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[19] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x059Cu,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[19],now_ms);
  const bool echo05bd=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[20] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x05BDu,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[20],now_ms);
  const bool echo05de=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[21] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x05DEu,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[21],now_ms);
  const bool echo05ff=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[22] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x05FFu,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[22],now_ms);
  const bool echo0620=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[23] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0620u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[23],now_ms);
  const bool echo0641=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[24] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0641u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[24],now_ms);
  const bool echo0662=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[25] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0662u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[25],now_ms);
  const bool echo0683=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[26] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x0683u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[26],now_ms);
  const bool echo06a4=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[27] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x06A4u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[27],now_ms);
  const bool echo06c5=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[28] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x06C5u,0x0021u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[28],now_ms);
  const bool echo06ea=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[29] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x06EAu,0x0007u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[29],now_ms);
  const bool echo06f1=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[30] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x06F1u,0x0003u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[30],now_ms);
  const bool echo06f4=THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[31] &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {0x06F4u,0x0013u},THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[31],now_ms);
  const bool echo_runtime = THERMIA_FC16_ACK_FIELD(write_stage)==40 &&
    ::thermia_clean::read_transaction::WireMatch::recent_ack_echo(bytes.data(),bytes.size(),
      {uint16_t(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_start)),uint16_t(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_count))},
      THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_ms),now_ms);
  if (echo03e8) {
    THERMIA_FC16_ACK_FIELD(write_self_echo_ack_count)++;
#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_03E8_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[0]),raw325); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_03E8_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[0]),raw325);
#endif
  } else if (echo03fc) {
    THERMIA_FC16_ACK_FIELD(write_self_echo_03fc_ack_count)++;
#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_03FC_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_03fc_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[1]),raw325); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_03FC_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_03fc_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[1]),raw325);
#endif
  } else if (echo0410) {
    THERMIA_FC16_ACK_FIELD(write_self_echo_0410_ack_count)++;
#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_0410_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_0410_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[2]),raw325); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_0410_ACK n=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_self_echo_0410_ack_count)),unsigned(now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[2]),raw325);
#endif
  } else if (echo_runtime) {
    THERMIA_FC16_ACK_FIELD(write_runtime_self_echo_ack_count)++;

#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] RUNTIME_SELF_ECHO_ACK n=%u start=%04X count=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_self_echo_ack_count)),
      unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_start)),unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_count)),
      unsigned(now_ms-THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_ms)),raw325); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] RUNTIME_SELF_ECHO_ACK n=%u start=%04X count=%u after=%ums RAW=%s\033[0m",
      unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_self_echo_ack_count)),
      unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_start)),unsigned(THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_count)),
      unsigned(now_ms-THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_ms)),raw325);
#endif
  } else if (echo042e || echo0442 || echo0456 || echo046a || echo047e || echo0492 ||
             echo04a6 || echo04ba || echo04d8 || echo04f6 || echo050a || echo051e || echo0532 || echo0546 ||
             echo055a || echo057b || echo059c || echo05bd || echo05de || echo05ff || echo0620 || echo0641 || echo0662 || echo0683 || echo06a4 || echo06c5 ||
             echo06ea || echo06f1 || echo06f4) {
#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_BATCH_ACK RAW=%s\033[0m",raw325); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SELF_ECHO_BATCH_ACK RAW=%s\033[0m",raw325);
#endif
  } else {
    THERMIA_FC16_ACK_FIELD(write_peer_fc16_ack_count)++; THERMIA_FC16_ACK_FIELD(svc32_peer_latched)=true;

#if defined(THERMIA_FC16_ACK_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ABORT external 0F FC16 ACK RAW=%s =====\033[0m",raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ABORT external 0F FC16 ACK RAW=%s =====\033[0m",raw325);
#endif
    write_stop("ABORTED / external 0x0F FC16 responder detected","unexpected 8-byte FC16 ACK observed");
  }
}
#endif // THERMIA_FC16_ACK_BODY_ACTIVE
