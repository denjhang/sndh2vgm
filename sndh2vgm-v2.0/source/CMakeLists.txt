cmake_minimum_required(VERSION 3.15)
project(sndh2vgm)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable security warnings on Windows
if(WIN32)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

# Musashi CPU emulator sources
set(MUSASHI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/AtariAudio/external/Musashi)
set(MUSASHI_SOURCES
    ${MUSASHI_DIR}/m68kcpu.c
    ${MUSASHI_DIR}/m68kops.c
    ${MUSASHI_DIR}/m68kdasm.c
)

# AtariAudio library
add_library(AtariAudio STATIC
    AtariAudio/AtariMachine.cpp
    AtariAudio/ym2149c.cpp
    AtariAudio/Mk68901.cpp
    AtariAudio/SteDac.cpp
    AtariAudio/SndhFile.cpp
    AtariAudio/external/ice_24.c
    ${MUSASHI_SOURCES}
)

target_include_directories(AtariAudio PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/AtariAudio
    ${MUSASHI_DIR}
)

# VGM Writer library
add_library(VgmWriter STATIC
    VgmWriter/VgmWriter.cpp
)

target_include_directories(VgmWriter PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/VgmWriter
)

# SNDH to VGM converter console application
add_executable(sndh2vgm
    sndh2vgm/main.cpp
)

target_link_libraries(sndh2vgm
    AtariAudio
    VgmWriter
)

target_include_directories(sndh2vgm PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Set output directory
set_target_properties(sndh2vgm PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Installation
install(TARGETS sndh2vgm
    RUNTIME DESTINATION bin
)

# Print configuration
message(STATUS "")
message(STATUS "SNDH to VGM Converter Configuration:")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "")
