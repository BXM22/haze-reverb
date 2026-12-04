cmake_minimum_required(VERSION 3.22)
project(HazeUI VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(JUCE_PATH "$ENV{HOME}/JUCE-9.0.6" CACHE PATH "Folder that contains JUCE")
add_subdirectory("${JUCE_PATH}" JUCE)

juce_add_gui_app(HazeUI PRODUCT_NAME "HazeUI")

target_sources(HazeUI PRIVATE Main.cpp)

set(ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../design/assets")
juce_add_binary_data(HazeAssets SOURCES
    "${ASSETS}/images/background.png"
    "${ASSETS}/images/knob-strip.png"
    "${ASSETS}/images/knob-strip-bypassed.png"
    "${ASSETS}/fonts/PressStart2P-Regular.ttf")

target_compile_definitions(HazeUI PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0)

target_link_libraries(HazeUI
    PRIVATE
        HazeAssets
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)
