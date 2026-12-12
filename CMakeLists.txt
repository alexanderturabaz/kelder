cmake_minimum_required(VERSION 3.22)

# Mac: universele build (Apple Silicon + Intel)
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")
# Windows: runtime meebakken, zodat er geen extra installatie nodig is
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(Kelder VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE: gebruik een lokale map (-DJUCE_DIR=...) of download versie 8.0.9
set(JUCE_DIR "" CACHE PATH "Pad naar een bestaande JUCE-map (optioneel)")
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.9
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

set(KELDER_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND KELDER_FORMATS AU)
endif()

juce_add_plugin(Kelder
    COMPANY_NAME "Kelder Audio"
    PLUGIN_MANUFACTURER_CODE Kldr
    PLUGIN_CODE Kld1
    PRODUCT_NAME "Kelder"
    FORMATS ${KELDER_FORMATS}
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(Kelder PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(Kelder PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Kelder
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# Losse test van de synth-engine (geen JUCE nodig)
add_executable(kelder_render_test Tests/render_test.cpp)
target_include_directories(kelder_render_test PRIVATE Source)
