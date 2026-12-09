#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
static const hw_test_case tests[] = {
  { "test_bilinear_interp_q", invoke_0 },
  { "test_cpx_rotate_q", invoke_1 },
  { "test_decay_factor_from_tau_q", invoke_2 },
  { "test_deg_to_rad_q", invoke_3 },
  { "test_one_pole_smoother_q", invoke_4 },
  { "test_packet_loss_rate_q", invoke_5 },
  { "test_q64_clamp", invoke_6 },
  { "test_q64_lerp", invoke_7 },
  { "test_q_div_round_even", invoke_8 },
  { "test_q_mul_add_sat", invoke_9 },
  { "test_q_mul_round_even", invoke_10 },
  { "test_q_to_i32_round", invoke_11 },
  { "test_radps_to_rpm_q", invoke_12 },
  { "test_rad_to_deg_q", invoke_13 },
  { "test_range_expand_differential", invoke_14 },
  { "test_range_expand_i32", invoke_15 },
  { "test_remaining_api", invoke_16 },
  { "test_roll_pitch_from_accel_q", invoke_17 },
  { "test_rpm_to_radps_q", invoke_18 },
  { "test_strain_ratio_q", invoke_19 },
  { "test_table_inverse_index_q", invoke_20 },
  { "test_trilinear_interp_q", invoke_21 },
  { "test_voltage_divider_q", invoke_22 },
};
void app_main(void) {
  unsigned passed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) ++passed;
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  if (passed==total) printf("QUANTELIS_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("_HW_FAIL|passed=%u/%u\n",passed,total);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
