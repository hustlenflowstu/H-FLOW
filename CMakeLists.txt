cmake_minimum_required(VERSION 3.22)

project(HFLOW VERSION 0.1.0 LANGUAGES C CXX)

option(HFLOW_BUILD_DESKTOP_APP "Build the JUCE desktop application" ON)
option(HFLOW_BUILD_TESTS "Build H-FLOW core tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hflow_core
    Source/Core/SampleAnalyzer.cpp
    Source/Core/AudioEngine.cpp
    Source/Core/TrackManager.cpp
    Source/Core/Arrangement.cpp
    Source/Core/MusicalTime.cpp
    Source/Core/ProjectSettings.cpp
    Source/Core/MultitrackRenderer.cpp
)

target_include_directories(hflow_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

target_compile_features(hflow_core PUBLIC cxx_std_20)

if(HFLOW_BUILD_TESTS)
    enable_testing()
    add_executable(hflow_core_tests
        Tests/SampleAnalyzerTests.cpp
    )
    target_link_libraries(hflow_core_tests PRIVATE hflow_core)
    add_test(NAME hflow_core_tests COMMAND hflow_core_tests)
    add_executable(hflow_audio_engine_tests Tests/AudioEngineTests.cpp)
target_link_libraries(hflow_audio_engine_tests PRIVATE hflow_core)
add_test(NAME hflow_audio_engine_tests COMMAND hflow_audio_engine_tests)
    add_executable(hflow_track_manager_tests Tests/TrackManagerTests.cpp)
    target_link_libraries(hflow_track_manager_tests PRIVATE hflow_core)
    add_test(NAME hflow_track_manager_tests COMMAND hflow_track_manager_tests)
    add_executable(hflow_arrangement_tests Tests/ArrangementTests.cpp)
    target_link_libraries(hflow_arrangement_tests PRIVATE hflow_core)
    add_test(NAME hflow_arrangement_tests COMMAND hflow_arrangement_tests)
    add_executable(hflow_project_settings_tests Tests/ProjectSettingsTests.cpp)
    target_link_libraries(hflow_project_settings_tests PRIVATE hflow_core)
    add_test(NAME hflow_project_settings_tests COMMAND hflow_project_settings_tests)

    add_executable(hflow_multitrack_renderer_tests Tests/MultitrackRendererTests.cpp)
    target_link_libraries(hflow_multitrack_renderer_tests PRIVATE hflow_core)
    add_test(NAME hflow_multitrack_renderer_tests COMMAND hflow_multitrack_renderer_tests)
endif()

if(HFLOW_BUILD_DESKTOP_APP)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/JUCE/CMakeLists.txt")
        message(FATAL_ERROR
            "JUCE submodule is missing. Run: git submodule update --init --recursive\n"
            "For core-only tests, configure with -DHFLOW_BUILD_DESKTOP_APP=OFF."
        )
    endif()

    add_subdirectory(external/JUCE)

    juce_add_gui_app(HFLOW
        PRODUCT_NAME "H-FLOW"
        COMPANY_NAME "HF COMMUNITY"
        BUNDLE_ID "com.hfcommunity.hflow"
        VERSION "${PROJECT_VERSION}"
    )

    target_sources(HFLOW PRIVATE
        Source/App/Main.cpp
        Source/App/MainComponent.cpp
        Source/App/MainComponent.h
    )

    target_compile_definitions(HFLOW PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:HFLOW,JUCE_PRODUCT_NAME>"
        JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}"
    )

    target_link_libraries(HFLOW PRIVATE
        hflow_core
        juce::juce_audio_utils
        juce::juce_audio_formats
        juce::juce_dsp
        juce::juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
    )
endif()
