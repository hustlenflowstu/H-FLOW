cmake_minimum_required(VERSION 3.22)

project(HFLOW VERSION 0.1.0 LANGUAGES C CXX)

option(HFLOW_BUILD_DESKTOP_APP "Build the JUCE desktop application" ON)
option(HFLOW_BUILD_TESTS "Build H-FLOW core tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hflow_core
    Source/Core/SampleAnalyzer.cpp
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
