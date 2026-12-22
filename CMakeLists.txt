cmake_minimum_required(VERSION 3.22)

# Must be set before project() to take effect on Apple platforms
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS version")

project(Saempl VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    message(FATAL_ERROR "JUCE submodule is missing. Run: git submodule update --init --recursive")
endif()

add_subdirectory(JUCE)

# ==================================================================================================
# Plugin target

juce_add_plugin(Saempl
    PRODUCT_NAME "Saempl"
    VERSION ${PROJECT_VERSION}
    COMPANY_NAME "Blome Audio"
    COMPANY_WEBSITE "https://github.com/jonasblome"
    COMPANY_EMAIL "jonas.blome@gmx.de"
    BUNDLE_ID "com.BlomeAudio.Saempl"
    DESCRIPTION "Advanced Sample Library Manager"
    PLUGIN_MANUFACTURER_CODE BLAU
    PLUGIN_CODE SMPL
    FORMATS AU VST3 Standalone
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    AU_MAIN_TYPE kAudioUnitType_Effect
    VST3_CATEGORIES Fx
    COPY_PLUGIN_AFTER_BUILD TRUE)

# Lets existing sources keep using #include "JuceHeader.h"
juce_generate_juce_header(Saempl)

file(GLOB SAEMPL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h")

target_sources(Saempl PRIVATE ${SAEMPL_SOURCES})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/Source" PREFIX "Source" FILES ${SAEMPL_SOURCES})

# Parse the JUCE headers once instead of in every source file.
# JUCE's own module sources are compiled into this target too and must not use the PCH.
target_precompile_headers(Saempl PRIVATE <JuceHeader.h>)
file(GLOB_RECURSE JUCE_MODULE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/modules/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/modules/*.mm"
    "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/modules/*.c")
set_source_files_properties(${JUCE_MODULE_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# ==================================================================================================
# Binary resources (accessible via BinaryData::<name>)

file(GLOB SAEMPL_ASSETS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Assets/*.png")

juce_add_binary_data(SaemplBinaryData
    HEADER_NAME BinaryData.h
    NAMESPACE BinaryData
    SOURCES ${SAEMPL_ASSETS})

# ==================================================================================================

target_compile_definitions(Saempl
    PUBLIC
        JUCE_STRICT_REFCOUNTEDPOINTER=1
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0)

# Must be linked after juce_recommended_warning_flags so these come later on the command line.
# double->float and int->float precision loss is harmless for GUI/DSP values.
# Float->int truncation (-Wfloat-conversion) stays enabled.
add_library(SaemplWarningOverrides INTERFACE)
target_compile_options(SaemplWarningOverrides INTERFACE
    -Wno-implicit-float-conversion
    -Wno-unused-parameter
    -Wno-float-equal
    -Wno-float-conversion
    -Wno-shadow
    -Wno-sign-conversion
)

target_link_libraries(Saempl
    PRIVATE
        SaemplBinaryData
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_processors_headless
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
        SaemplWarningOverrides
    )
