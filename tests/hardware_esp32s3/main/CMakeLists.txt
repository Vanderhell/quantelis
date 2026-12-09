set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/test_bilinear_interp_q.c"
"${ROOT}/tests/test_cpx_rotate_q.c"
"${ROOT}/tests/test_decay_factor_from_tau_q.c"
"${ROOT}/tests/test_deg_to_rad_q.c"
"${ROOT}/tests/test_one_pole_smoother_q.c"
"${ROOT}/tests/test_packet_loss_rate_q.c"
"${ROOT}/tests/test_q64_clamp.c"
"${ROOT}/tests/test_q64_lerp.c"
"${ROOT}/tests/test_q_div_round_even.c"
"${ROOT}/tests/test_q_mul_add_sat.c"
"${ROOT}/tests/test_q_mul_round_even.c"
"${ROOT}/tests/test_q_to_i32_round.c"
"${ROOT}/tests/test_radps_to_rpm_q.c"
"${ROOT}/tests/test_rad_to_deg_q.c"
"${ROOT}/tests/test_range_expand_differential.c"
"${ROOT}/tests/test_range_expand_i32.c"
"${ROOT}/tests/test_remaining_api.c"
"${ROOT}/tests/test_roll_pitch_from_accel_q.c"
"${ROOT}/tests/test_rpm_to_radps_q.c"
"${ROOT}/tests/test_strain_ratio_q.c"
"${ROOT}/tests/test_table_inverse_index_q.c"
"${ROOT}/tests/test_trilinear_interp_q.c"
"${ROOT}/tests/test_voltage_divider_q.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/quantelis_bearing2_q.c"
"${ROOT}/src/quantelis_bilinear_interp_q.c"
"${ROOT}/src/quantelis_constant_velocity_predict_q.c"
"${ROOT}/src/quantelis_cpx_rotate_q.c"
"${ROOT}/src/quantelis_decay_factor_from_halflife_q.c"
"${ROOT}/src/quantelis_decay_factor_from_tau_q.c"
"${ROOT}/src/quantelis_deg_to_rad_q.c"
"${ROOT}/src/quantelis_direction_quantize16_q.c"
"${ROOT}/src/quantelis_direction_quantize8_q.c"
"${ROOT}/src/quantelis_one_pole_smoother_q.c"
"${ROOT}/src/quantelis_packet_loss_rate_q.c"
"${ROOT}/src/quantelis_q_div_round_even.c"
"${ROOT}/src/quantelis_q_hypot2.c"
"${ROOT}/src/quantelis_q_hypot3.c"
"${ROOT}/src/quantelis_q_mul_add_sat.c"
"${ROOT}/src/quantelis_q_mul_round_even.c"
"${ROOT}/src/quantelis_q_to_i32_round.c"
"${ROOT}/src/quantelis_q64_clamp.c"
"${ROOT}/src/quantelis_q64_lerp.c"
"${ROOT}/src/quantelis_rad_to_deg_q.c"
"${ROOT}/src/quantelis_radps_to_rpm_q.c"
"${ROOT}/src/quantelis_range_expand_i32.c"
"${ROOT}/src/quantelis_ratio_round_even_u32.c"
"${ROOT}/src/quantelis_roll_pitch_from_accel_q.c"
"${ROOT}/src/quantelis_rpm_to_radps_q.c"
"${ROOT}/src/quantelis_strain_ratio_q.c"
"${ROOT}/src/quantelis_table_inverse_index_q.c"
"${ROOT}/src/quantelis_time_ratio_internal.c"
"${ROOT}/src/quantelis_time_to_target_q.c"
"${ROOT}/src/quantelis_trilinear_interp_q.c"
"${ROOT}/src/quantelis_voltage_divider_q.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/test_bilinear_interp_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/test_cpx_rotate_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/test_decay_factor_from_tau_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/test_deg_to_rad_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/test_one_pole_smoother_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/test_packet_loss_rate_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/test_q64_clamp.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/test_q64_lerp.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/test_q_div_round_even.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/test_q_mul_add_sat.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/test_q_mul_round_even.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/test_q_to_i32_round.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/test_radps_to_rpm_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/test_rad_to_deg_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/test_range_expand_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/test_range_expand_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/test_remaining_api.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/test_roll_pitch_from_accel_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/test_rpm_to_radps_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/test_strain_ratio_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/test_table_inverse_index_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/test_trilinear_interp_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/test_voltage_divider_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
