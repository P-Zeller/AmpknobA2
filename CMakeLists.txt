cmake_minimum_required(VERSION 3.22)
project(AmpknobA2 VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# 1. JUCE
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.6
)
FetchContent_MakeAvailable(JUCE)

# 2. NeuralAmpModelerCore (local vendored, com A2 fast)
set(NAM_ENABLE_A2_FAST ON CACHE BOOL "" FORCE)
set(NAM_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(NAM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(libs/NeuralAmpModelerCore EXCLUDE_FROM_ALL)

# 3. NAM A2 Engine (local vendored)
add_subdirectory(libs/nam-a2-engine EXCLUDE_FROM_ALL)

# 4. Assets embebidos (nomes exatos confirmados em Assets/)
juce_add_binary_data(AmpknobAssets
    SOURCES
        Assets/gui.png
        Assets/model.nam
        Assets/ir_a.wav
        Assets/ir_b.wav
)

# 5. Plugin (VST3 + AU no macOS, VST3 no Windows/Linux)
juce_add_plugin(AmpknobA2
    COMPANY_NAME "CustomAudio"
    PLUGIN_MANUFACTURER_CODE Cstm
    PLUGIN_CODE Amp2
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "Ampknob A2"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(AmpknobA2 PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
)

target_compile_definitions(AmpknobA2 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(AmpknobA2 PRIVATE
    AmpknobAssets
    nam_a2::nam_core
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

target_include_directories(AmpknobA2 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/NeuralAmpModelerCore
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/NeuralAmpModelerCore/NAM
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/NeuralAmpModelerCore/Dependencies/eigen
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/NeuralAmpModelerCore/Dependencies/nlohmann
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/NeuralAmpModelerCore/Dependencies/AudioDSPTools
)