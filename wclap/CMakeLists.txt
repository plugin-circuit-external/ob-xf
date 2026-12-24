# OB-Xf as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations.
# Submodules it needs: MTS-ESP, fmt, simde, sst-basic-blocks, sst-cpputils, sst-plugininfra.
cmake_minimum_required(VERSION 3.25)
project(ob-xf-wclap VERSION 1.1.1 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="OB-Xf" JucePlugin_Desc="OB-Xf" JucePlugin_Manufacturer="Surge Synth Team"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=1 JucePlugin_WantsMidiInput=1
    JucePlugin_ProducesMidiOutput=0 JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=1)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/src")
set(LIBS "${ROOT}/libs")
set(FACTORY "${ROOT}/assets/installer/Surge Synth Team/OB-Xf")
set(BUNDLE "${CMAKE_BINARY_DIR}/ob-xf.wclap")

file(GLOB THEME "${ROOT}/assets/binary/VectorTheme/*")
# Trek.ttf has no author or licence, so it can't be in the bundle: Jersey 20 takes its place in the MIDI learn popup
configure_file("${ROOT}/assets/binary/Jersey20.ttf" "${CMAKE_BINARY_DIR}/fonts/Trek.ttf" COPYONLY)
circuit_forge_binary_data(BINARY_DATA BinaryData
    "${ROOT}/assets/binary/icon.svg" "${ROOT}/assets/binary/icon-links.svg" "${ROOT}/assets/binary/logo.svg"
    "${ROOT}/assets/binary/Jersey20.ttf" "${CMAKE_BINARY_DIR}/fonts/Trek.ttf" ${THEME})

add_library(obxf_processor OBJECT
    "${SRC}/ObxfProcessor.cpp" "${SRC}/Utils.cpp" "${SRC}/state/StateManager.cpp" "${SRC}/state/ObxdImporter.cpp"
    "${SRC}/midi/MidiHandler.cpp" "${SRC}/parameter/ParameterUpdateHandler.cpp" "${SRC}/parameter/ParameterCoordinator.cpp"
    plugininfra_wclap.cpp version_information.cpp
    "${LIBS}/sst/sst-plugininfra/libs/strnatcmp/strnatcmp.cpp" "${LIBS}/MTS-ESP/Client/libMTSClient.cpp" ${BINARY_DATA})
target_include_directories(obxf_processor PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}" "${CMAKE_CURRENT_LIST_DIR}/shim" "${CMAKE_CURRENT_BINARY_DIR}/generated"
    "${SRC}" "${SRC}/components" "${SRC}/editor" "${SRC}/engine" "${SRC}/gui" "${SRC}/interface" "${SRC}/core"
    "${SRC}/midi" "${SRC}/utilities" "${SRC}/parameter" "${SRC}/state"
    "${LIBS}/sst/sst-cpputils/include" "${LIBS}/sst/sst-basic-blocks/include" "${LIBS}/sst/sst-plugininfra/include"
    "${LIBS}/sst/sst-plugininfra/libs/strnatcmp"
    "${LIBS}/fmt/include" "${LIBS}/simde" "${LIBS}/MTS-ESP/Client")
target_compile_definitions(obxf_processor PUBLIC
    FMT_HEADER_ONLY=1 SST_PLUGININFRA_HAS_VERSION_INFORMATION=1 OBXF_VERSION_STR="${PROJECT_VERSION}" OBXF_WCLAP=1
    SIMDE_ENABLE_NATIVE_ALIASES=1
    SIMDE_FLOAT16_API=1 # portable: simde picks _Float16 for WASI, which clang doesn't have there
    $<$<NOT:$<STREQUAL:${CIRCUIT_FORGE_VARIANT},editor>>:OBXF_HEADLESS=1>)
target_compile_options(obxf_processor PUBLIC -w $<$<COMPILE_LANGUAGE:CXX>:-fno-char8_t>)
target_link_libraries(obxf_processor PUBLIC circuit_forge_juce)

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    set(FONTS "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans.ttf" "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans-Bold.ttf")
    circuit_forge_binary_data(WEB_FONTS WebFonts ${FONTS})
    add_executable(obxf_editor editor.cpp ${WEB_FONTS}
        "${SRC}/ObxfEditor.cpp" "${SRC}/utilities/KeyCommandHandler.cpp" "${SRC}/components/ScalingImageCache.cpp"
        "${SRC}/editor/ObxfEditorLayout.cpp" "${SRC}/editor/ObxfEditorMenus.cpp" "${SRC}/editor/ObxfEditorMidiLearn.cpp"
        "${SRC}/editor/ObxfEditorProgrammer.cpp" "${SRC}/editor/ObxfEditorTheme.cpp" "${SRC}/gui/LookAndFeel.cpp")
    target_link_libraries(obxf_editor PRIVATE obxf_processor)
    circuit_forge_editor(obxf_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")

    # Patches and themes, in the editor's file system at /factory. No 4x images: 18 MB for few screens.
    file(REMOVE_RECURSE "${CMAKE_BINARY_DIR}/factory")
    file(COPY "${FACTORY}/Patches" "${FACTORY}/Themes" DESTINATION "${CMAKE_BINARY_DIR}/factory" PATTERN "*@4x*" EXCLUDE)
    target_link_options(obxf_editor PRIVATE "SHELL:--preload-file ${CMAKE_BINARY_DIR}/factory@/factory")
else()
    add_executable(obxf_module module.cpp "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_link_libraries(obxf_module PRIVATE obxf_processor)
    circuit_forge_module(obxf_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET obxf_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/LICENSE" "${BUNDLE}/LICENSE" VERBATIM)
endif()
