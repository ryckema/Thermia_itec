// Private shared legacy FC16_ACK statement body. Deliberately no include guard: included only
// by a profile wrapper within its existing frame callback. The inactive top-level include
// (ESPHome includes copies this header) emits no declarations.
#if defined(THERMIA_FC16_ACK_BODY_ACTIVE)
if (fc==0x10 && bytes.size()==8) {
  const bool echo03e8 =
    THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[0] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[0] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[0])<100UL &&
    bytes[2]==0x03 && bytes[3]==0xE8 &&
    bytes[4]==0x00 && bytes[5]==0x0E;
  const bool echo03fc =
    THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[1] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[1] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[1])<100UL &&
    bytes[2]==0x03 && bytes[3]==0xFC &&
    bytes[4]==0x00 && bytes[5]==0x0B;
  const bool echo0410 =
    THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[2] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[2] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[2])<100UL &&
    bytes[2]==0x04 && bytes[3]==0x10 &&
    bytes[4]==0x00 && bytes[5]==0x16;
  const bool echo042e = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[3] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[3] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[3])<100UL && bytes[2]==0x04 && bytes[3]==0x2E && bytes[4]==0x00 && bytes[5]==0x0F;
  const bool echo0442 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[4] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[4] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[4])<100UL && bytes[2]==0x04 && bytes[3]==0x42 && bytes[4]==0x00 && bytes[5]==0x0D;
  const bool echo0456 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[5] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[5] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[5])<100UL && bytes[2]==0x04 && bytes[3]==0x56 && bytes[4]==0x00 && bytes[5]==0x0C;
  const bool echo046a = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[6] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[6] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[6])<100UL && bytes[2]==0x04 && bytes[3]==0x6A && bytes[4]==0x00 && bytes[5]==0x12;
  const bool echo047e = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[7] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[7] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[7])<100UL && bytes[2]==0x04 && bytes[3]==0x7E && bytes[4]==0x00 && bytes[5]==0x13;
  const bool echo0492 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[8] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[8] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[8])<100UL && bytes[2]==0x04 && bytes[3]==0x92 && bytes[4]==0x00 && bytes[5]==0x0B;
  const bool echo04a6 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[9] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[9] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[9])<100UL && bytes[2]==0x04 && bytes[3]==0xA6 && bytes[4]==0x00 && bytes[5]==0x0D;
  const bool echo04ba = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[10] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[10] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[10])<100UL && bytes[2]==0x04 && bytes[3]==0xBA && bytes[4]==0x00 && bytes[5]==0x16;
  const bool echo04d8 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[11] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[11] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[11])<100UL && bytes[2]==0x04 && bytes[3]==0xD8 && bytes[4]==0x00 && bytes[5]==0x1B;
  const bool echo04f6 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[12] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[12] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[12])<100UL && bytes[2]==0x04 && bytes[3]==0xF6 && bytes[4]==0x00 && bytes[5]==0x0E;
  const bool echo050a = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[13] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[13] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[13])<100UL && bytes[2]==0x05 && bytes[3]==0x0A && bytes[4]==0x00 && bytes[5]==0x13;
  const bool echo051e = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[14] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[14] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[14])<100UL && bytes[2]==0x05 && bytes[3]==0x1E && bytes[4]==0x00 && bytes[5]==0x0A;
  const bool echo0532 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[15] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[15] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[15])<100UL && bytes[2]==0x05 && bytes[3]==0x32 && bytes[4]==0x00 && bytes[5]==0x12;
  const bool echo0546 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[16] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[16] && (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[16])<100UL && bytes[2]==0x05 && bytes[3]==0x46 && bytes[4]==0x00 && bytes[5]==0x14;
  const bool echo055a = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[17] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[17] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[17])<100UL &&
    bytes[2]==0x05 && bytes[3]==0x5A &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo057b = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[18] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[18] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[18])<100UL &&
    bytes[2]==0x05 && bytes[3]==0x7B &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo059c = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[19] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[19] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[19])<100UL &&
    bytes[2]==0x05 && bytes[3]==0x9C &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo05bd = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[20] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[20] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[20])<100UL &&
    bytes[2]==0x05 && bytes[3]==0xBD &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo05de = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[21] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[21] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[21])<100UL &&
    bytes[2]==0x05 && bytes[3]==0xDE &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo05ff = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[22] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[22] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[22])<100UL &&
    bytes[2]==0x05 && bytes[3]==0xFF &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo0620 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[23] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[23] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[23])<100UL &&
    bytes[2]==0x06 && bytes[3]==0x20 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo0641 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[24] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[24] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[24])<100UL &&
    bytes[2]==0x06 && bytes[3]==0x41 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo0662 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[25] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[25] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[25])<100UL &&
    bytes[2]==0x06 && bytes[3]==0x62 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo0683 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[26] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[26] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[26])<100UL &&
    bytes[2]==0x06 && bytes[3]==0x83 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo06a4 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[27] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[27] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[27])<100UL &&
    bytes[2]==0x06 && bytes[3]==0xA4 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo06c5 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[28] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[28] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[28])<100UL &&
    bytes[2]==0x06 && bytes[3]==0xC5 &&
    bytes[4]==0x00 && bytes[5]==0x21;
  const bool echo06ea = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[29] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[29] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[29])<100UL &&
    bytes[2]==0x06 && bytes[3]==0xEA &&
    bytes[4]==0x00 && bytes[5]==0x07;
  const bool echo06f1 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[30] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[30] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[30])<100UL &&
    bytes[2]==0x06 && bytes[3]==0xF1 &&
    bytes[4]==0x00 && bytes[5]==0x03;
  const bool echo06f4 = THERMIA_FC16_ACK_FIELD(native_startup_ack_used)[31] && THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[31] &&
    (now_ms-THERMIA_FC16_ACK_FIELD(native_startup_ack_ms)[31])<100UL &&
    bytes[2]==0x06 && bytes[3]==0xF4 &&
    bytes[4]==0x00 && bytes[5]==0x13;
  const bool echo_runtime = THERMIA_FC16_ACK_FIELD(write_stage)==40 &&
    THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_ms) &&
    (now_ms-THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_ms))<100UL &&
    (((uint16_t(bytes[2])<<8)|bytes[3]) == THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_start)) &&
    (((uint16_t(bytes[4])<<8)|bytes[5]) == THERMIA_FC16_ACK_FIELD(write_runtime_last_ack_count));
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
