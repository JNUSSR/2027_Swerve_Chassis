cmake_minimum_required(VERSION 3.22)

option(ENABLE_XCP "Enable Simulink XCP External Mode runtime" OFF)
set(MATLAB_ROOT "" CACHE PATH "MATLAB installation root for XCP runtime")
set(XCP_EXTMODE_EVENT_DECIMATION 2 CACHE STRING "Model steps per XCP External Mode event")

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(SIMULINK_CODEGEN_DIR "" CACHE PATH "Optional Simulink ERT codegen directory for auto-sync")


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME dm02_test)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C and C++ languages
enable_language(C CXX ASM)

if(NOT SIMULINK_CODEGEN_DIR STREQUAL "")
    if(NOT IS_DIRECTORY "${SIMULINK_CODEGEN_DIR}")
        message(FATAL_ERROR
            "SIMULINK_CODEGEN_DIR is set but does not exist: ${SIMULINK_CODEGEN_DIR}")
    endif()

    set(SIMULINK_CODEGEN_DEST
        "${CMAKE_SOURCE_DIR}/User_File/3_Module/Chassis/swerve_codegen")
    set(SIMULINK_SHAREDUTILS_DIR
        "${SIMULINK_CODEGEN_DIR}/../slprj/ert/_sharedutils")
    if(NOT IS_DIRECTORY "${SIMULINK_SHAREDUTILS_DIR}")
        set(SIMULINK_SHAREDUTILS_DIR "")
    endif()
    execute_process(
        COMMAND "${CMAKE_COMMAND}"
            "-DSIMULINK_CODEGEN_DIR=${SIMULINK_CODEGEN_DIR}"
            "-DSIMULINK_SHAREDUTILS_DIR=${SIMULINK_SHAREDUTILS_DIR}"
            "-DDEST_DIR=${SIMULINK_CODEGEN_DEST}"
            "-DXCP_DEFS_OUT=${SIMULINK_CODEGEN_DEST}/xcp_codegen_defs.cmake"
            "-DMANIFEST_OUT=${SIMULINK_CODEGEN_DEST}/sync_manifest.txt"
            -P "${CMAKE_SOURCE_DIR}/cmake/sync_simulink_codegen.cmake"
        RESULT_VARIABLE _simulink_sync_result
    )
    if(NOT _simulink_sync_result EQUAL 0)
        message(FATAL_ERROR "Simulink generated-code synchronization failed")
    endif()

    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${SIMULINK_CODEGEN_DIR}/SwerveControl.mk"
        "${CMAKE_SOURCE_DIR}/cmake/sync_simulink_codegen.cmake")
    if(EXISTS "${SIMULINK_CODEGEN_DIR}/rtw_proj.tmw")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            "${SIMULINK_CODEGEN_DIR}/rtw_proj.tmw")
    endif()

    foreach(_sync_source_dir "${SIMULINK_CODEGEN_DIR}" "${SIMULINK_SHAREDUTILS_DIR}")
        if(NOT _sync_source_dir STREQUAL "")
            foreach(_extension c cpp h hpp)
                file(GLOB _sync_source_files CONFIGURE_DEPENDS
                    "${_sync_source_dir}/*.${_extension}")
                list(APPEND _simulink_configure_dependencies ${_sync_source_files})
            endforeach()
        endif()
    endforeach()
    if(_simulink_configure_dependencies)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            ${_simulink_configure_dependencies})
    endif()
endif()

# Collect User layer sources and include directories automatically
file(GLOB_RECURSE USER_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/User_File/*.c
    ${CMAKE_SOURCE_DIR}/User_File/*.cpp
)

file(GLOB_RECURSE USER_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/User_File/*.h
    ${CMAKE_SOURCE_DIR}/User_File/*.hpp
) 

set(USER_INCLUDE_DIRS)
foreach(USER_HEADER ${USER_HEADERS})
    get_filename_component(USER_INCLUDE_DIR ${USER_HEADER} DIRECTORY)
    if(NOT USER_INCLUDE_DIR STREQUAL
       "${CMAKE_SOURCE_DIR}/User_File/3_Module/Chassis/xcp_off_stubs")
        list(APPEND USER_INCLUDE_DIRS ${USER_INCLUDE_DIR})
    endif()
endforeach()

# Project headers commonly use paths relative to User_File (e.g. 1_Middleware/...)
list(APPEND USER_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/User_File)

if(ENABLE_XCP)
    if(NOT MATLAB_ROOT)
        message(FATAL_ERROR "Set MATLAB_ROOT when ENABLE_XCP=ON")
    endif()
    set(XCP_CODEGEN_DEFS
        "${CMAKE_SOURCE_DIR}/User_File/3_Module/Chassis/swerve_codegen/xcp_codegen_defs.cmake")
    if(NOT EXISTS "${XCP_CODEGEN_DEFS}")
        message(FATAL_ERROR
            "Missing ${XCP_CODEGEN_DEFS}; configure SIMULINK_CODEGEN_DIR to sync code "
            "or restore the checked-in generated-code snapshot and definitions.")
    endif()
    include("${XCP_CODEGEN_DEFS}")

    set(XCP_ROOT "${MATLAB_ROOT}/toolbox/coder/xcp/src/target")
    set(XCP_INCLUDE_DIRS
        "${MATLAB_ROOT}/extern/include"
        "${MATLAB_ROOT}/simulink/include"
        "${MATLAB_ROOT}/rtw/c/src"
        "${MATLAB_ROOT}/rtw/c/src/ext_mode/common"
        "${MATLAB_ROOT}/rtw/c/ert"
        "${MATLAB_ROOT}/toolbox/coder/rtiostream/src"
        "${XCP_ROOT}/server/include"
        "${XCP_ROOT}/server/common"
        "${XCP_ROOT}/server/protocol/src"
        "${XCP_ROOT}/server/protocol/include"
        "${XCP_ROOT}/server/transport/include"
        "${XCP_ROOT}/server/transport/src"
        "${XCP_ROOT}/server/platform/include"
        "${XCP_ROOT}/server/platform/default"
        "${XCP_ROOT}/ext_mode/include"
        "${XCP_ROOT}/ext_mode/src"
    )
    set(XCP_SOURCES
        "${XCP_ROOT}/ext_mode/src/xcp_ext_mode.c"
        "${XCP_ROOT}/ext_mode/src/xcp_ext_common.c"
        "${XCP_ROOT}/ext_mode/src/xcp_ext_classic_trigger.c"
        "${XCP_ROOT}/server/protocol/src/xcp.c"
        "${XCP_ROOT}/server/protocol/src/xcp_standard.c"
        "${XCP_ROOT}/server/protocol/src/xcp_daq.c"
        "${XCP_ROOT}/server/protocol/src/xcp_calibration.c"
        "${XCP_ROOT}/server/transport/src/xcp_fifo.c"
        "${XCP_ROOT}/server/transport/src/xcp_transport.c"
        "${XCP_ROOT}/server/platform/default/xcp_mem_default.c"
        "${XCP_ROOT}/server/platform/default/xcp_drv_rtiostream.c"
        "${XCP_ROOT}/server/common/xcp_utils.c"
        "${XCP_ROOT}/server/transport/src/xcp_frame_serial.c"
        "${XCP_ROOT}/ext_mode/src/xcp_ext_param_default_serial.c"
    )
    foreach(XCP_PATH IN LISTS XCP_INCLUDE_DIRS XCP_SOURCES)
        if(NOT EXISTS "${XCP_PATH}")
            message(FATAL_ERROR "Missing MATLAB XCP runtime path: ${XCP_PATH}")
        endif()
    endforeach()
    list(APPEND USER_INCLUDE_DIRS ${XCP_INCLUDE_DIRS})
    list(APPEND USER_SOURCES ${XCP_SOURCES})
    set(XCP_COMPILE_DEFINITIONS
        ENABLE_XCP=1
        XCP_CUSTOM_PLATFORM=1
        XCP_EXTMODE_EVENT_DECIMATION=${XCP_EXTMODE_EVENT_DECIMATION}
        ${SWERVE_XCP_CODEGEN_DEFINITIONS}
    )
else()
    list(REMOVE_ITEM USER_SOURCES
        "${CMAKE_SOURCE_DIR}/User_File/4_Task/ExternalMode/xcp_chassis_bridge.cpp"
        "${CMAKE_SOURCE_DIR}/User_File/4_Task/ExternalMode/xcp_platform_custom.cpp"
        "${CMAKE_SOURCE_DIR}/User_File/4_Task/ExternalMode/xcp_rtiostream_uart10.cpp"
    )
    list(APPEND USER_INCLUDE_DIRS
        "${CMAKE_SOURCE_DIR}/User_File/3_Module/Chassis/xcp_off_stubs")
    set(XCP_COMPILE_DEFINITIONS ENABLE_XCP=0)
endif()
list(REMOVE_DUPLICATES USER_INCLUDE_DIRS)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE ${XCP_COMPILE_DEFINITIONS})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Keep custom include path outside generated files so CubeMX regeneration is safe.
target_include_directories(stm32cubemx INTERFACE
    ${CMAKE_SOURCE_DIR}/User_File
)

# Keep the model-independent XCP transport continuously compile-checkable
# without linking it into the stage-one firmware.
add_library(xcp_transport_compile_check OBJECT EXCLUDE_FROM_ALL
    User_File/4_Task/ExternalMode/xcp_platform_custom.cpp
    User_File/4_Task/ExternalMode/xcp_rtiostream_uart10.cpp
)
target_include_directories(xcp_transport_compile_check PRIVATE
    ${USER_INCLUDE_DIRS}
)
target_compile_definitions(xcp_transport_compile_check PRIVATE XCP_CUSTOM_PLATFORM=1)
target_link_libraries(xcp_transport_compile_check PRIVATE stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    ${USER_SOURCES}
)

# Force FreeRTOS & main C file to be compiled as C++
set_source_files_properties(
    ${CMAKE_SOURCE_DIR}/Core/Src/freertos.c
    ${CMAKE_SOURCE_DIR}/Core/Src/main.c
    PROPERTIES LANGUAGE CXX
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${USER_INCLUDE_DIRS}
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

# Enable floating-point formatting for printf with newlib-nano.
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE -u _printf_float)
