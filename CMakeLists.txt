cmake_minimum_required(VERSION 3.16)
project(Quantelis VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(QUANTELIS_BUILD_TESTS "Build Quantelis tests" OFF)
option(QUANTELIS_BUILD_EXAMPLES "Build Quantelis examples" OFF)
option(QUANTELIS_STRICT_WARNINGS "Treat supported compiler warnings as errors" ON)

function(quantelis_apply_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(QUANTELIS_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(QUANTELIS_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

add_library(quantelis STATIC
    src/quantelis_bearing2_q.c
    src/quantelis_bilinear_interp_q.c
    src/quantelis_constant_velocity_predict_q.c
    src/quantelis_cpx_rotate_q.c
    src/quantelis_decay_factor_from_halflife_q.c
    src/quantelis_decay_factor_from_tau_q.c
    src/quantelis_deg_to_rad_q.c
    src/quantelis_direction_quantize16_q.c
    src/quantelis_direction_quantize8_q.c
    src/quantelis_one_pole_smoother_q.c
    src/quantelis_packet_loss_rate_q.c
    src/quantelis_q64_clamp.c
    src/quantelis_q64_lerp.c
    src/quantelis_q_div_round_even.c
    src/quantelis_q_hypot2.c
    src/quantelis_q_hypot3.c
    src/quantelis_q_mul_add_sat.c
    src/quantelis_q_mul_round_even.c
    src/quantelis_q_to_i32_round.c
    src/quantelis_rad_to_deg_q.c
    src/quantelis_radps_to_rpm_q.c
    src/quantelis_range_expand_i32.c
    src/quantelis_ratio_round_even_u32.c
    src/quantelis_roll_pitch_from_accel_q.c
    src/quantelis_rpm_to_radps_q.c
    src/quantelis_strain_ratio_q.c
    src/quantelis_table_inverse_index_q.c
    src/quantelis_time_ratio_internal.c
    src/quantelis_time_to_target_q.c
    src/quantelis_trilinear_interp_q.c
    src/quantelis_voltage_divider_q.c
)
add_library(Quantelis::Quantelis ALIAS quantelis)
target_compile_features(quantelis PUBLIC c_std_99)
set_target_properties(quantelis PROPERTIES
    C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO EXPORT_NAME Quantelis)
target_include_directories(quantelis PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
quantelis_apply_warnings(quantelis)

if(QUANTELIS_BUILD_EXAMPLES)
    add_executable(quantelis_example_minimal examples/minimal.c)
    target_link_libraries(quantelis_example_minimal PRIVATE Quantelis::Quantelis)
    target_compile_features(quantelis_example_minimal PRIVATE c_std_99)
    set_target_properties(quantelis_example_minimal PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
    quantelis_apply_warnings(quantelis_example_minimal)
endif()

if(QUANTELIS_BUILD_TESTS)
    enable_testing()
    enable_language(CXX)
    set(QUANTELIS_TESTS
        bilinear_interp_q cpx_rotate_q decay_factor_from_tau_q deg_to_rad_q one_pole_smoother_q
        packet_loss_rate_q q64_clamp q64_lerp q_div_round_even q_mul_add_sat
        q_mul_round_even q_to_i32_round rad_to_deg_q radps_to_rpm_q range_expand_i32
        range_expand_differential remaining_api roll_pitch_from_accel_q rpm_to_radps_q strain_ratio_q
        table_inverse_index_q trilinear_interp_q voltage_divider_q)
    foreach(test_name IN LISTS QUANTELIS_TESTS)
        add_executable(quantelis_test_${test_name} tests/test_${test_name}.c)
        target_link_libraries(quantelis_test_${test_name} PRIVATE Quantelis::Quantelis)
        if((test_name STREQUAL "remaining_api" OR test_name STREQUAL "cpx_rotate_q") AND UNIX)
            target_link_libraries(quantelis_test_${test_name} PRIVATE m)
        endif()
        target_include_directories(quantelis_test_${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
        set_target_properties(quantelis_test_${test_name} PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        target_compile_features(quantelis_test_${test_name} PRIVATE c_std_99)
        quantelis_apply_warnings(quantelis_test_${test_name})
        if(MSVC)
            target_compile_options(quantelis_test_${test_name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(quantelis_test_${test_name} PRIVATE -UNDEBUG)
        endif()
        add_test(NAME quantelis.${test_name} COMMAND quantelis_test_${test_name})
    endforeach()
    set(QUANTELIS_PUBLIC_HEADERS
        bearing2_q.h bilinear_interp_q.h constant_velocity_predict_q.h cpx_q.h cpx_rotate_q.h decay_factor_from_halflife_q.h
        decay_factor_from_tau_q.h deg_to_rad_q.h direction_quantize16_q.h direction_quantize8_q.h
        one_pole_smoother_q.h packet_loss_rate_q.h q64_clamp.h q64_lerp.h q_div_round_even.h
        q_hypot2.h q_hypot3.h q_mul_add_sat.h q_mul_round_even.h q_to_i32_round.h rad_to_deg_q.h
        radps_to_rpm_q.h range_expand_i32.h ratio_round_even_u32.h roll_pitch_from_accel_q.h
        rpm_to_radps_q.h strain_ratio_q.h table_inverse_index_q.h time_to_target_q.h
        trilinear_interp_q.h voltage_divider_q.h)
    foreach(header IN LISTS QUANTELIS_PUBLIC_HEADERS)
        string(REPLACE ".h" "" header_test_name "${header}")
        set(header_smoke_source "${CMAKE_CURRENT_BINARY_DIR}/header_${header_test_name}.c")
        file(WRITE "${header_smoke_source}" "#include <quantelis/fixed_point/${header}>\nint main(void) { return 0; }\n")
        add_executable(quantelis_header_${header_test_name} "${header_smoke_source}")
        target_link_libraries(quantelis_header_${header_test_name} PRIVATE Quantelis::Quantelis)
        target_compile_features(quantelis_header_${header_test_name} PRIVATE c_std_99)
        set_target_properties(quantelis_header_${header_test_name} PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        quantelis_apply_warnings(quantelis_header_${header_test_name})
        add_test(NAME quantelis.header.${header_test_name} COMMAND quantelis_header_${header_test_name})
    endforeach()
    set(QUANTELIS_CPP_HEADER_SMOKE "")
    foreach(header IN LISTS QUANTELIS_PUBLIC_HEADERS)
        string(APPEND QUANTELIS_CPP_HEADER_SMOKE "#include <quantelis/fixed_point/${header}>\n")
    endforeach()
    string(APPEND QUANTELIS_CPP_HEADER_SMOKE
        "int main() { int64_t result = 0; return quantelis_q64_clamp(1, 0, 2, &result) && result == 1 ? 0 : 1; }\n")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp" "${QUANTELIS_CPP_HEADER_SMOKE}")
    add_executable(quantelis_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp")
    target_link_libraries(quantelis_headers_cpp PRIVATE Quantelis::Quantelis)
    quantelis_apply_warnings(quantelis_headers_cpp)
    add_test(NAME quantelis.headers_cpp COMMAND quantelis_headers_cpp)
endif()

install(TARGETS quantelis EXPORT QuantelisTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT QuantelisTargets FILE QuantelisTargets.cmake NAMESPACE Quantelis::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantelis)
configure_package_config_file(cmake/QuantelisConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/QuantelisConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantelis)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/QuantelisConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/QuantelisConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/QuantelisConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantelis)
