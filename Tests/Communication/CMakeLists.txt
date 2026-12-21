cmake_minimum_required(VERSION 3.22)
project(communication_tests LANGUAGES CXX)
enable_testing()
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
get_filename_component(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
add_executable(communication_tests
    communication_tests.cpp
    ${REPO_ROOT}/User_File/5_Protocol/IBus/ibus.cpp
    ${REPO_ROOT}/User_File/2_Device/Remote/IBus/ibus_uart.cpp
    ${REPO_ROOT}/User_File/1_Middleware/Driver/UART/drv_uart.cpp
)
target_include_directories(communication_tests PRIVATE
    stubs ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(communication_tests PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
endif()
if(MINGW)
    # Avoid picking incompatible MinGW runtime DLLs from another tool's PATH.
    target_link_options(communication_tests PRIVATE -static)
endif()
add_test(NAME communication_tests COMMAND communication_tests)
set_tests_properties(communication_tests PROPERTIES TIMEOUT 15)

file(GLOB SWERVE_CODEGEN_SOURCES CONFIGURE_DEPENDS
    "${REPO_ROOT}/User_File/3_Module/Chassis/swerve_codegen/*.c"
    "${REPO_ROOT}/User_File/3_Module/Chassis/swerve_codegen/*.cpp")
list(FILTER SWERVE_CODEGEN_SOURCES EXCLUDE
    REGEX "/ert_main\\.(c|cpp)$")

add_executable(chassis_tests
    chassis_tests.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/ibus_chassis_control.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/swerve_runtime.cpp
    ${SWERVE_CODEGEN_SOURCES}
)
target_include_directories(chassis_tests PRIVATE
    ${REPO_ROOT}/User_File/3_Module/Chassis/xcp_off_stubs
    ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(chassis_tests PRIVATE -Wall -Wextra)
endif()
if(MINGW)
    target_link_options(chassis_tests PRIVATE -static)
endif()
add_test(NAME chassis_tests COMMAND chassis_tests)
set_tests_properties(chassis_tests PROPERTIES TIMEOUT 15)

add_executable(buzzer_alert_tests
    buzzer_alert_tests.cpp
    ${REPO_ROOT}/User_File/3_Module/Buzzer/buzzer_alert_controller.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/ibus_chassis_control.cpp
)
target_include_directories(buzzer_alert_tests PRIVATE ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(buzzer_alert_tests PRIVATE -Wall -Wextra -UNDEBUG)
endif()
if(MINGW)
    target_link_options(buzzer_alert_tests PRIVATE -static)
endif()
add_test(NAME buzzer_alert_tests COMMAND buzzer_alert_tests)
set_tests_properties(buzzer_alert_tests PROPERTIES TIMEOUT 15)

add_executable(xcp_byte_queue_tests xcp_byte_queue_tests.cpp)
target_include_directories(xcp_byte_queue_tests PRIVATE ${REPO_ROOT}/User_File)
if(MINGW)
    target_link_options(xcp_byte_queue_tests PRIVATE -static)
endif()
add_test(NAME xcp_byte_queue_tests COMMAND xcp_byte_queue_tests)
set_tests_properties(xcp_byte_queue_tests PROPERTIES TIMEOUT 15)

add_executable(xcp_platform_tests
    xcp_platform_tests.cpp
    ${REPO_ROOT}/User_File/4_Task/ExternalMode/xcp_platform_custom.cpp
)
target_include_directories(xcp_platform_tests PRIVATE stubs ${REPO_ROOT}/User_File)
target_compile_definitions(xcp_platform_tests PRIVATE XCP_PLATFORM_HOST_TEST=1)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xcp_platform_tests PRIVATE -Wall -Wextra)
endif()
if(MINGW)
    target_link_options(xcp_platform_tests PRIVATE -static)
endif()
add_test(NAME xcp_platform_tests COMMAND xcp_platform_tests)
set_tests_properties(xcp_platform_tests PROPERTIES TIMEOUT 15)

add_executable(vqf_tests
    vqf_tests.cpp
    ${REPO_ROOT}/User_File/1_Middleware/Algorithm/Filter/VQF/alg_filter_vqf.cpp
    vqf_reference/vqf.cpp
)
target_include_directories(vqf_tests PRIVATE
    vqf_reference
    ${REPO_ROOT}/User_File/1_Middleware/Algorithm/Filter/VQF)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(vqf_tests PRIVATE -Wall -Wextra -UNDEBUG)
endif()
if(MINGW)
    target_link_options(vqf_tests PRIVATE -static)
endif()
add_test(NAME vqf_tests COMMAND vqf_tests)
set_tests_properties(vqf_tests PROPERTIES TIMEOUT 30)

add_executable(bmi088_spsc_queue_tests bmi088_spsc_queue_tests.cpp)
find_package(Threads REQUIRED)
target_link_libraries(bmi088_spsc_queue_tests PRIVATE Threads::Threads)
target_include_directories(bmi088_spsc_queue_tests PRIVATE
    ${REPO_ROOT}/User_File/1_Middleware/Algorithm/Filter/VQF)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bmi088_spsc_queue_tests PRIVATE -Wall -Wextra -UNDEBUG)
endif()
if(MINGW)
    target_link_options(bmi088_spsc_queue_tests PRIVATE -static)
endif()
add_test(NAME bmi088_spsc_queue_tests COMMAND bmi088_spsc_queue_tests)
set_tests_properties(bmi088_spsc_queue_tests PROPERTIES TIMEOUT 15)

add_executable(spi_chain_tests
    spi_chain_tests.cpp
    ${REPO_ROOT}/User_File/1_Middleware/Driver/SPI/drv_spi.cpp
    ${REPO_ROOT}/User_File/1_Middleware/System/Timestamp/sys_timestamp.cpp
)
target_include_directories(spi_chain_tests PRIVATE spi_stubs ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(spi_chain_tests PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers -UNDEBUG)
endif()
if(MINGW)
    target_link_options(spi_chain_tests PRIVATE -static)
endif()
add_test(NAME spi_chain_tests COMMAND spi_chain_tests)
set_tests_properties(spi_chain_tests PROPERTIES TIMEOUT 15)

add_executable(xcp_uart_transport_tests
    xcp_uart_transport_tests.cpp
    ${REPO_ROOT}/User_File/4_Task/ExternalMode/xcp_rtiostream_uart10.cpp
)
target_include_directories(xcp_uart_transport_tests PRIVATE
    xcp_transport_stubs ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xcp_uart_transport_tests PRIVATE -Wall -Wextra -UNDEBUG)
endif()
if(MINGW)
    target_link_options(xcp_uart_transport_tests PRIVATE -static)
endif()
add_test(NAME xcp_uart_transport_tests COMMAND xcp_uart_transport_tests)
set_tests_properties(xcp_uart_transport_tests PROPERTIES TIMEOUT 15)

add_executable(xcp_event_gate_tests
    xcp_event_gate_tests.cpp)
find_package(Threads REQUIRED)
target_link_libraries(xcp_event_gate_tests PRIVATE Threads::Threads)
target_include_directories(xcp_event_gate_tests PRIVATE ${REPO_ROOT}/User_File)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xcp_event_gate_tests PRIVATE -Wall -Wextra -UNDEBUG)
endif()
if(MINGW)
    target_link_options(xcp_event_gate_tests PRIVATE -static)
endif()
add_test(NAME xcp_event_gate_tests COMMAND xcp_event_gate_tests)
set_tests_properties(xcp_event_gate_tests PROPERTIES TIMEOUT 30)

add_library(localization_core STATIC
    ${REPO_ROOT}/User_File/3_Module/Imu/imu_sample.cpp
    ${REPO_ROOT}/User_File/3_Module/Imu/bmi088_imu_adapter.cpp
    ${REPO_ROOT}/User_File/3_Module/Odometry/local_odometry.cpp
)
target_include_directories(localization_core PUBLIC ${REPO_ROOT}/User_File)
add_executable(imu_abstraction_tests
    imu_abstraction_tests.cpp
    ${REPO_ROOT}/User_File/3_Module/Odometry/swerve_odometry_parameters.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/swerve_runtime.cpp
    ${SWERVE_CODEGEN_SOURCES}
)
target_include_directories(imu_abstraction_tests PRIVATE
    ${REPO_ROOT}/User_File/3_Module/Chassis/xcp_off_stubs)
add_executable(local_odometry_tests
    local_odometry_tests.cpp
    ${REPO_ROOT}/User_File/3_Module/Odometry/swerve_odometry_parameters.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/ibus_chassis_control.cpp
    ${REPO_ROOT}/User_File/3_Module/Chassis/swerve_codegen/SwerveControl_data.cpp
)
target_include_directories(local_odometry_tests PRIVATE
    ${REPO_ROOT}/User_File/3_Module/Chassis/xcp_off_stubs)
foreach(_localization_target localization_core imu_abstraction_tests local_odometry_tests)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${_localization_target} PRIVATE -Wall -Wextra -UNDEBUG)
    endif()
endforeach()
foreach(_localization_test imu_abstraction_tests local_odometry_tests)
    target_link_libraries(${_localization_test} PRIVATE localization_core)
    if(MINGW)
        target_link_options(${_localization_test} PRIVATE -static)
    endif()
    add_test(NAME ${_localization_test} COMMAND ${_localization_test})
    set_tests_properties(${_localization_test} PROPERTIES TIMEOUT 30)
endforeach()
