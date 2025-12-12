cmake_minimum_required(VERSION 3.15)

project(PostMaloneVocalChain VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE as subdirectory
add_subdirectory(JUCE)

# Create the plugin target
juce_add_plugin(PostMaloneVocalChain
    COMPANY_NAME "PostyPlugins"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Psty
    PLUGIN_CODE Pmvc
    FORMATS Standalone VST3
    PRODUCT_NAME "Post Malone Vocal Chain"
)

# Generate JUCE header
juce_generate_juce_header(PostMaloneVocalChain)

# Add source files
target_sources(PostMaloneVocalChain
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/DarkLookAndFeel.cpp
)

# Compile definitions
target_compile_definitions(PostMaloneVocalChain
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

# Link required JUCE modules
target_link_libraries(PostMaloneVocalChain
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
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
)
