cmake_minimum_required(VERSION 3.22)

option(ENABLE_XCP "Enable Simulink XCP External Mode runtime" OFF)
set(MATLAB_ROOT "" CACHE PATH "MATLAB installation root for XCP runtime")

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

# Collect User layer sources and include directories automatically
file(GLOB_RECURSE USER_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/User_File/*.c
    ${CMAKE_SOURCE_DIR}/User_File/*.cpp
)

if(ENABLE_XCP)
    message(FATAL_ERROR
        "ENABLE_XCP is not available in stage one: no Simulink model is attached. "
        "Integrate the model in stage two before enabling the XCP runtime.")
endif()

list(REMOVE_ITEM USER_SOURCES
    "${CMAKE_SOURCE_DIR}/User_File/4_Task/ExternalMode/xcp_platform_custom.cpp"
    "${CMAKE_SOURCE_DIR}/User_File/4_Task/ExternalMode/xcp_rtiostream_uart10.cpp"
)

file(GLOB_RECURSE USER_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/User_File/*.h
    ${CMAKE_SOURCE_DIR}/User_File/*.hpp
) 

set(USER_INCLUDE_DIRS)
foreach(USER_HEADER ${USER_HEADERS})
    get_filename_component(USER_INCLUDE_DIR ${USER_HEADER} DIRECTORY)
    list(APPEND USER_INCLUDE_DIRS ${USER_INCLUDE_DIR})
endforeach()

# Project headers commonly use paths relative to User_File (e.g. 1_Middleware/...)
list(APPEND USER_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/User_File)
list(REMOVE_DUPLICATES USER_INCLUDE_DIRS)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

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
