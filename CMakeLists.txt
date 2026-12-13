cmake_minimum_required(VERSION 3.24)
project(VortexAstra VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(JUCE_MODULES_ONLY ON CACHE BOOL "" FORCE)
if (MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  add_compile_options(/bigobj /utf-8 /permissive- /Zc:__cplusplus)
endif()
add_subdirectory(third_party/JUCE EXCLUDE_FROM_ALL)
add_executable(VortexAstra WIN32 src/Main.cpp)
target_compile_definitions(VortexAstra PRIVATE
  JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 JUCE_STANDALONE_APPLICATION=1
  JUCE_PLUGINHOST_VST3=1 JUCE_PLUGINHOST_VST=0 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
  JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_DISPLAY_SPLASH_SCREEN=0
  JUCE_USE_WINDOWS_MEDIA_FORMAT=0 NOMINMAX=1 WIN32_LEAN_AND_MEAN=1)
target_link_libraries(VortexAstra PRIVATE juce::juce_audio_utils juce::juce_dsp)
if(MSVC)
  target_link_options(VortexAstra PRIVATE /INCREMENTAL:NO /MANIFEST:EMBED /MANIFESTINPUT:${CMAKE_CURRENT_SOURCE_DIR}/src/windows.manifest)
endif()
enable_testing()
add_test(NAME studio COMMAND VortexAstra --verify "${CMAKE_BINARY_DIR}/verification")
set_tests_properties(studio PROPERTIES TIMEOUT 120)
