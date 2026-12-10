cmake_minimum_required(VERSION 3.22)

set(PRODUCT_CONFIG_FILE "${CMAKE_CURRENT_SOURCE_DIR}/product_config.json")
if(NOT EXISTS "${PRODUCT_CONFIG_FILE}")
  message(FATAL_ERROR "Missing product config at: ${PRODUCT_CONFIG_FILE}")
endif()

file(READ "${PRODUCT_CONFIG_FILE}" PRODUCT_CONFIG_JSON)

function(product_config_get_string output_var key default_value)
  string(JSON _value ERROR_VARIABLE _error GET "${PRODUCT_CONFIG_JSON}" "${key}")
  if(_error OR _value STREQUAL "" OR _value STREQUAL "null")
    set(_value "${default_value}")
  endif()
  set(${output_var} "${_value}" PARENT_SCOPE)
endfunction()

function(product_config_get_array output_var key)
  string(JSON _length ERROR_VARIABLE _length_error LENGTH "${PRODUCT_CONFIG_JSON}" "${key}")
  if(_length_error)
    set(${output_var} "" PARENT_SCOPE)
    return()
  endif()

  set(_values "")
  if(_length GREATER 0)
    math(EXPR _last_index "${_length} - 1")
    foreach(_index RANGE 0 ${_last_index})
      string(JSON _entry ERROR_VARIABLE _entry_error GET "${PRODUCT_CONFIG_JSON}" "${key}" ${_index})
      if(NOT _entry_error)
        list(APPEND _values "${_entry}")
      endif()
    endforeach()
  endif()

  set(${output_var} "${_values}" PARENT_SCOPE)
endfunction()

function(sanitize_bundle_segment output_var input_value fallback)
  string(TOLOWER "${input_value}" _segment)
  string(REGEX REPLACE "[^a-z0-9]+" "-" _segment "${_segment}")
  string(REGEX REPLACE "^-+" "" _segment "${_segment}")
  string(REGEX REPLACE "-+$" "" _segment "${_segment}")
  if(_segment STREQUAL "")
    set(_segment "${fallback}")
  endif()
  set(${output_var} "${_segment}" PARENT_SCOPE)
endfunction()

function(infer_fourcc output_var source_value fallback_prefix)
  string(REGEX REPLACE "[^A-Za-z0-9]" "" _code "${source_value}")
  string(TOUPPER "${_code}" _code)

  if(_code STREQUAL "")
    set(_code "${fallback_prefix}")
  endif()

  string(SUBSTRING "${_code}" 0 1 _first_char)
  if(NOT _first_char MATCHES "[A-Z]")
    set(_code "${fallback_prefix}${_code}")
  endif()

  string(LENGTH "${_code}" _length)
  while(_length LESS 4)
    string(APPEND _code "X")
    string(LENGTH "${_code}" _length)
  endwhile()

  string(SUBSTRING "${_code}" 0 4 _result)
  set(${output_var} "${_result}" PARENT_SCOPE)
endfunction()

product_config_get_string(PRODUCT_NAME "productName" "ProductName")
product_config_get_string(PRODUCT_COMPANY_NAME "companyName" "CompanyName")
product_config_get_string(PRODUCT_VERSION "versionNumber" "0.1.0")
product_config_get_string(PRODUCT_JUCE_REPOSITORY "juceRepository" "juce-framework/JUCE")
product_config_get_string(PRODUCT_JUCE_REF "juceRef" "8.0.12")
product_config_get_string(PRODUCT_APPLE_DEVELOPMENT_TEAM "appleDevelopmentTeam" "")
product_config_get_string(PRODUCT_AU_MAIN_TYPE "auMainType" "kAudioUnitType_Effect")

product_config_get_array(PRODUCT_VST3_CATEGORIES "vst3Categories")
if(NOT PRODUCT_VST3_CATEGORIES)
  set(PRODUCT_VST3_CATEGORIES "Fx")
endif()

product_config_get_array(PRODUCT_AAX_CATEGORIES "aaxCategories")
if(NOT PRODUCT_AAX_CATEGORIES)
  set(PRODUCT_AAX_CATEGORIES "AAX_ePlugInCategory_Effect")
endif()

sanitize_bundle_segment(PRODUCT_COMPANY_SEGMENT "${PRODUCT_COMPANY_NAME}" "companyname")
sanitize_bundle_segment(PRODUCT_NAME_SEGMENT "${PRODUCT_NAME}" "productname")
set(PRODUCT_BUNDLE_ID_INFERRED "com.${PRODUCT_COMPANY_SEGMENT}.${PRODUCT_NAME_SEGMENT}")

infer_fourcc(PRODUCT_PLUGIN_CODE_INFERRED "${PRODUCT_NAME}" "PROD")
infer_fourcc(PRODUCT_MANUFACTURER_CODE_INFERRED "${PRODUCT_COMPANY_NAME}" "COMP")

# Optional explicit overrides (keep the codes of the existing Yum Audio product line).
product_config_get_string(PRODUCT_BUNDLE_ID "bundleId" "${PRODUCT_BUNDLE_ID_INFERRED}")
product_config_get_string(PRODUCT_PLUGIN_CODE "pluginCode" "${PRODUCT_PLUGIN_CODE_INFERRED}")
product_config_get_string(PRODUCT_MANUFACTURER_CODE "manufacturerCode" "${PRODUCT_MANUFACTURER_CODE_INFERRED}")

list(JOIN PRODUCT_VST3_CATEGORIES ";" PRODUCT_VST3_CATEGORIES_JOINED)
list(JOIN PRODUCT_AAX_CATEGORIES ";" PRODUCT_AAX_CATEGORIES_JOINED)

project(PluginProduct VERSION ${PRODUCT_VERSION} LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BA_AUTO_INSTALL_VSCODE_CATEGORY_EXTENSION
  "Automatically package and install local VS Code product-config editor during configure"
  ON
)

include(cmake/InstallVSCodeProductConfigExtension.cmake)

if(BA_AUTO_INSTALL_VSCODE_CATEGORY_EXTENSION)
  ba_install_vscode_product_config_extension(
    "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/BA_ProductConfigEditor"
    "${CMAKE_BINARY_DIR}"
  )
endif()

if(POLICY CMP0175)
  cmake_policy(SET CMP0175 OLD)
  set(CMAKE_POLICY_DEFAULT_CMP0175 OLD)
endif()

message(STATUS "Building ${PRODUCT_NAME} ${PRODUCT_VERSION}")
message(STATUS "Inferred bundle id: ${PRODUCT_BUNDLE_ID}")
message(STATUS "Inferred manufacturer code: ${PRODUCT_MANUFACTURER_CODE}")
message(STATUS "Inferred plugin code: ${PRODUCT_PLUGIN_CODE}")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo)

if(APPLE)
  enable_language(OBJC OBJCXX)
endif()

include(cmake/CPM.cmake)
set(JUCE_GITHUB_REPOSITORY "${PRODUCT_JUCE_REPOSITORY}" CACHE STRING "JUCE repository")
set(JUCE_REF "${PRODUCT_JUCE_REF}" CACHE STRING "JUCE git ref")
include(cmake/IncludeJuce.cmake)

include(CTest)
if(BUILD_TESTING)
  CPMAddPackage(
    NAME Catch2
    GITHUB_REPOSITORY catchorg/Catch2
    GIT_TAG v3.7.1
    OPTIONS
      "CATCH_INSTALL_DOCS OFF"
      "CATCH_INSTALL_EXTRAS OFF"
  )
endif()

set(PROJECT_OUTPUT_FILE_NAME "${PRODUCT_NAME}")

file(WRITE "${CMAKE_BINARY_DIR}/.project_version" "${PROJECT_VERSION}\n")
file(WRITE "${CMAKE_BINARY_DIR}/.project_name" "${PROJECT_OUTPUT_FILE_NAME}\n")
file(WRITE "${CMAKE_BINARY_DIR}/.company_name" "${PRODUCT_COMPANY_NAME}\n")
file(WRITE "${CMAKE_BINARY_DIR}/.apple_development_team" "${PRODUCT_APPLE_DEVELOPMENT_TEAM}\n")

set(PRODUCT_FORMATS_DEFAULT "VST3;AU;AAX;Standalone")

if(NOT APPLE)
  list(REMOVE_ITEM PRODUCT_FORMATS_DEFAULT "AU")
endif()

if(NOT APPLE AND NOT WIN32)
  list(REMOVE_ITEM PRODUCT_FORMATS_DEFAULT "AAX")
endif()

if(DEFINED PLUGIN_TARGETS_TO_BUILD AND NOT PLUGIN_TARGETS_TO_BUILD STREQUAL "")
  set(PRODUCT_FORMATS_RAW "${PLUGIN_TARGETS_TO_BUILD}")
else()
  set(PRODUCT_FORMATS_RAW "${PRODUCT_FORMATS_DEFAULT}")
endif()

string(REPLACE "," ";" PRODUCT_FORMATS_RAW "${PRODUCT_FORMATS_RAW}")
string(REPLACE " " ";" PRODUCT_FORMATS_RAW "${PRODUCT_FORMATS_RAW}")

set(PRODUCT_FORMATS "")
foreach(_format IN LISTS PRODUCT_FORMATS_RAW)
  if(_format STREQUAL "")
    continue()
  endif()

  string(TOUPPER "${_format}" _upper)
  if(_upper STREQUAL "VST3")
    list(APPEND PRODUCT_FORMATS "VST3")
  elseif(_upper STREQUAL "AU")
    list(APPEND PRODUCT_FORMATS "AU")
  elseif(_upper STREQUAL "AAX")
    list(APPEND PRODUCT_FORMATS "AAX")
  elseif(_upper STREQUAL "STANDALONE" OR _upper STREQUAL "APP")
    list(APPEND PRODUCT_FORMATS "Standalone")
  endif()
endforeach()

list(REMOVE_DUPLICATES PRODUCT_FORMATS)
if(NOT PRODUCT_FORMATS)
  message(FATAL_ERROR "No plugin formats selected.")
endif()

set(BUILD_HAS_STANDALONE_FORMAT FALSE)
if("Standalone" IN_LIST PRODUCT_FORMATS)
  set(BUILD_HAS_STANDALONE_FORMAT TRUE)
endif()

if(BUILD_HAS_STANDALONE_FORMAT)
  set(BA_STANDALONE_TRANSPORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/BA_StandaloneTransport")
  if(NOT EXISTS "${BA_STANDALONE_TRANSPORT_DIR}/BA_StandaloneTransport.h")
    message(FATAL_ERROR "BA_StandaloneTransport submodule is missing. Run: git submodule update --init --recursive")
  endif()

  set(BA_AUDIO_FILE_PLAYER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/BA_AudioFilePlayer")
  if(NOT EXISTS "${BA_AUDIO_FILE_PLAYER_DIR}/BA_AudioFilePlayer.h")
    message(FATAL_ERROR "BA_AudioFilePlayer submodule is missing. Run: git submodule update --init --recursive")
  endif()

  juce_add_module("${BA_STANDALONE_TRANSPORT_DIR}")
  juce_add_module("${BA_AUDIO_FILE_PLAYER_DIR}")
endif()

if((NOT APPLE) AND ("AU" IN_LIST PRODUCT_FORMATS))
  message(FATAL_ERROR "AU can only be built on macOS.")
endif()

if((NOT APPLE AND NOT WIN32) AND ("AAX" IN_LIST PRODUCT_FORMATS))
  message(FATAL_ERROR "AAX can only be built on macOS or Windows.")
endif()

if(NOT DEFINED ENABLE_PLUGIN_COPY_AFTER_BUILD)
  set(ENABLE_PLUGIN_COPY_AFTER_BUILD ON)
endif()

set(VST3_COPY_DIR "")
set(AU_COPY_DIR "")
set(AAX_COPY_DIR "")

if(APPLE)
  set(VST3_COPY_DIR "$ENV{HOME}/Library/Audio/Plug-Ins/VST3")
  set(AU_COPY_DIR "$ENV{HOME}/Library/Audio/Plug-Ins/Components")
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(AAX_COPY_DIR "$ENV{HOME}/Library/Application Support/Avid/Audio/Plug-Ins")
  else()
    set(AAX_COPY_DIR "/Library/Application Support/Avid/Audio/Plug-Ins")
  endif()
elseif(WIN32)
  if(DEFINED ENV{COMMONPROGRAMFILES} AND NOT "$ENV{COMMONPROGRAMFILES}" STREQUAL "")
    set(_common_program_files "$ENV{COMMONPROGRAMFILES}")
  else()
    set(_common_program_files "C:/Program Files/Common Files")
  endif()
  set(VST3_COPY_DIR "${_common_program_files}/VST3")
  set(AAX_COPY_DIR "${_common_program_files}/Avid/Audio/Plug-Ins")
endif()

set(AAX_SDK_PATH "${juce_SOURCE_DIR}/modules/juce_audio_plugin_client/AAX/SDK" CACHE PATH "Bundled AAX SDK path" FORCE)
if("AAX" IN_LIST PRODUCT_FORMATS)
  if(NOT EXISTS "${AAX_SDK_PATH}")
    message(FATAL_ERROR "AAX requested but bundled SDK not found at: ${AAX_SDK_PATH}")
  endif()
endif()

juce_add_binary_data(ProductConfigBinaryData
  SOURCES
    "${PRODUCT_CONFIG_FILE}"
)

juce_add_plugin(PluginProduct
  COMPANY_NAME                "${PRODUCT_COMPANY_NAME}"
  BUNDLE_ID                   "${PRODUCT_BUNDLE_ID}"
  PRODUCT_NAME                "${PROJECT_OUTPUT_FILE_NAME}"
  PLUGIN_NAME                 "${PRODUCT_NAME}"
  DESCRIPTION                 "${PRODUCT_NAME}"
  IS_SYNTH                    FALSE
  NEEDS_MIDI_INPUT            FALSE
  NEEDS_MIDI_OUTPUT           FALSE
  IS_MIDI_EFFECT              FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  PLUGIN_MANUFACTURER_CODE    "${PRODUCT_MANUFACTURER_CODE}"
  PLUGIN_CODE                 "${PRODUCT_PLUGIN_CODE}"
  FORMATS                     ${PRODUCT_FORMATS}
  COPY_PLUGIN_AFTER_BUILD     ${ENABLE_PLUGIN_COPY_AFTER_BUILD}
  VST3_COPY_DIR               "${VST3_COPY_DIR}"
  AU_COPY_DIR                 "${AU_COPY_DIR}"
  AAX_COPY_DIR                "${AAX_COPY_DIR}"
  AU_MAIN_TYPE                "${PRODUCT_AU_MAIN_TYPE}"
  VST3_CATEGORIES             "${PRODUCT_VST3_CATEGORIES_JOINED}"
  AAX_CATEGORY                "${PRODUCT_AAX_CATEGORIES_JOINED}"
)

juce_generate_juce_header(PluginProduct)

target_sources(PluginProduct PRIVATE
  Source/ProductConfig.h
  Source/ProductConfig.cpp
  Source/PluginProcessor.h
  Source/PluginProcessor.cpp
  Source/PluginEditor.h
  Source/PluginEditor.cpp
)

# ---- LoFi Rack DSP -----------------------------------------------------------
# gen~ exports (Playtime V1, Flux Machine, Tapestop) and the RNBO 1.3.3 export (Drifter) are
# compiled unchanged, each in its own translation unit. genlib and RNBO are compiled once.
set(LOFI_GEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/yum_GenWrapper")
set(LOFI_RNBO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/yum_RNBOAudioProcessor/rnbo")

if(NOT EXISTS "${LOFI_GEN_DIR}/gen_dsp/genlib.cpp" OR NOT EXISTS "${LOFI_RNBO_DIR}/RNBO.cpp")
  message(FATAL_ERROR "yum_GenWrapper or yum_RNBOAudioProcessor submodule is missing. Run: git submodule update --init Submodules/yum_GenWrapper Submodules/yum_RNBOAudioProcessor")
endif()

set(LOFI_RACK_DSP_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Rack/LofiModule.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Rack/RackEngine.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Rack/RackParameters.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Rack/RackState.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Modules/GenParameterNames.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Modules/GenModule.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Modules/DrifterModule.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Modules/PitchDropoutModule.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Modules/ModuleFactory.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/PitchDropout/PitchDropoutEngine.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/PitchDropout/PitchDropoutParameters.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/PitchDropout/PitchDropoutTransport.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/PitchDropout/PitchDropoutVisualisationData.cpp"
)

set(LOFI_RACK_GENLIB_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Gen/GenRuntime.cpp"
  "${LOFI_GEN_DIR}/gen_dsp/json.c"
  "${LOFI_GEN_DIR}/gen_dsp/json_builder.c"
)

set(LOFI_RACK_EXPORT_SOURCES
  ${LOFI_RACK_GENLIB_SOURCES}
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Gen/GenPlaytimeExport.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Gen/GenFluxMachineExport.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Gen/GenTapestopExport.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Drifter/RnboLibrary.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP/Drifter/RnboDrifterPatcher.cpp"
)

# Generated third-party code: no warnings. json_parse_ex clashes with the VST3 SDK.
if(MSVC)
  set_source_files_properties(${LOFI_RACK_EXPORT_SOURCES} PROPERTIES COMPILE_OPTIONS "/w")
else()
  set_source_files_properties(${LOFI_RACK_EXPORT_SOURCES} PROPERTIES COMPILE_OPTIONS "-w")
endif()
set_source_files_properties(${LOFI_RACK_GENLIB_SOURCES} PROPERTIES COMPILE_DEFINITIONS "json_parse_ex=json_parse_ex_gen")

function(lofi_rack_add_dsp target_name)
  target_sources(${target_name} PRIVATE ${LOFI_RACK_DSP_SOURCES} ${LOFI_RACK_EXPORT_SOURCES})
  target_include_directories(${target_name} PRIVATE
    "${LOFI_GEN_DIR}/gen_dsp"
    "${LOFI_GEN_DIR}/yum_dsp"
    "${LOFI_RNBO_DIR}"
    "${LOFI_RNBO_DIR}/common"
    "${LOFI_RNBO_DIR}/src"
    "${LOFI_RNBO_DIR}/src/3rdparty"
  )
  # The Drifter patcher is linked statically and passed to RNBO::CoreObject directly.
  target_compile_definitions(${target_name} PRIVATE RNBO_NO_PATCHERFACTORY=1)
endfunction()

lofi_rack_add_dsp(PluginProduct)

# ---- LoFi Rack UI ------------------------------------------------------------
# The drawer shows each plugin's original panel (Source/UI/Panels, see Source/UI/SOURCE.md). Those panels
# use these Yum Audio JUCE modules, at the same commits as the plugins.
foreach(_yum_module yum_Helpers yum_ThreadSafeSlider yum_LAFs yum_Fonts yum_MouseReactiveUiNames)
  if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Submodules/${_yum_module}/${_yum_module}.h")
    message(FATAL_ERROR "Submodule ${_yum_module} is missing. Run: git submodule update --init --recursive")
  endif()
  juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/Submodules/${_yum_module}")
endforeach()

# Copied (Source/UI/SOURCE.md): needs a small fix for JUCE 8.
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/Vendor/yum_Oscilloscope")

# One binary-data namespace per panel: the plugins use the same asset file names.
set(LOFI_PANEL_BINARY_DATA)
foreach(_panel Playtime FluxMachine Tapestop Drifter PitchDropout)
  file(GLOB_RECURSE _panel_assets CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Assets/Panels/${_panel}/*")
  list(FILTER _panel_assets EXCLUDE REGEX "/\\.DS_Store$")
  juce_add_binary_data(${_panel}BinaryData
    NAMESPACE ${_panel}BinaryData
    HEADER_NAME ${_panel}BinaryData.h
    SOURCES ${_panel_assets}
  )
  list(APPEND LOFI_PANEL_BINARY_DATA ${_panel}BinaryData)
endforeach()

file(GLOB_RECURSE _rack_assets CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Assets/Rack/*")
list(FILTER _rack_assets EXCLUDE REGEX "/\\.DS_Store$")
if(_rack_assets)
  juce_add_binary_data(RackBinaryData NAMESPACE RackBinaryData HEADER_NAME RackBinaryData.h SOURCES ${_rack_assets})
  list(APPEND LOFI_PANEL_BINARY_DATA RackBinaryData)
endif()

# The copied panel .cpp files are compiled through the <Panel>Panel.cpp wrappers, which map
# BinaryData to the panel's own namespace. Every other .cpp under Source/UI is compiled directly.
file(GLOB_RECURSE LOFI_RACK_UI_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/*.cpp")
list(FILTER LOFI_RACK_UI_SOURCES EXCLUDE REGEX "/Source/UI/Vendor/yum_Oscilloscope/")
list(FILTER LOFI_RACK_UI_SOURCES EXCLUDE REGEX "/Source/UI/Panels/[^/]+/(LoFi[A-Za-z]+UI|UI|LookAndFeels|FooterKnobVisualisation|PitchDropout(LookAndFeel|VisualisationModel|DisplayComponent|EditorComponent))\\.cpp$")

function(lofi_rack_add_ui target_name)
  target_sources(${target_name} PRIVATE ${LOFI_RACK_UI_SOURCES})
  target_include_directories(${target_name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/Vendor")
  target_link_libraries(${target_name} PRIVATE
    yum_Helpers yum_ThreadSafeSlider yum_LAFs yum_Fonts yum_Oscilloscope yum_MouseReactiveUiNames
    ${LOFI_PANEL_BINARY_DATA}
  )
  # yum_Fonts only compiles the fonts that are switched on.
  target_compile_definitions(${target_name} PRIVATE NAOMISHAND STRAWBERRY VCROSD FZMEMBOSSED BERGENTEXT BARLOW)
endfunction()

lofi_rack_add_ui(PluginProduct)

target_compile_definitions(PluginProduct PRIVATE
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  foreach(_juce_target PluginProduct PluginProduct_VST3 PluginProduct_AU PluginProduct_AAX PluginProduct_Standalone)
    if(TARGET ${_juce_target})
      target_compile_options(${_juce_target} PRIVATE
        -Wno-nontrivial-memcall
        -Wno-switch-enum
        -Wno-shadow
      )
    endif()
  endforeach()

  if(TARGET juce_recommended_warning_flags)
    target_compile_options(juce_recommended_warning_flags INTERFACE
      -Wno-nontrivial-memcall
      -Wno-switch-enum
      -Wno-shadow
    )
  endif()
endif()

target_link_libraries(PluginProduct
  PRIVATE
    ProductConfigBinaryData
    juce::juce_audio_utils
  PUBLIC
    juce::juce_recommended_config_flags
)

if(BUILD_HAS_STANDALONE_FORMAT)
  target_link_libraries(PluginProduct PRIVATE
    BA_StandaloneTransport
    BA_AudioFilePlayer
  )
endif()

if(BUILD_TESTING)
  file(GLOB_RECURSE PLUGIN_TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Tests/*.cpp"
  )

  if(PLUGIN_TEST_SOURCES)
    # Console app so the tests can use JUCE and the rack DSP directly.
    juce_add_console_app(PluginProductTests PRODUCT_NAME "LoFi Rack Tests")
    juce_generate_juce_header(PluginProductTests)

    target_sources(PluginProductTests PRIVATE ${PLUGIN_TEST_SOURCES})
    lofi_rack_add_dsp(PluginProductTests)
    lofi_rack_add_ui(PluginProductTests)

    target_compile_definitions(PluginProductTests PRIVATE
      LOFI_RACK_TESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/Tests"
      JUCE_MODAL_LOOPS_PERMITTED=1
      JUCE_WEB_BROWSER=0
      JUCE_USE_CURL=0
    )

    target_link_libraries(PluginProductTests PRIVATE
      juce::juce_audio_utils
      Catch2::Catch2WithMain
      juce::juce_recommended_config_flags
    )

    include("${Catch2_SOURCE_DIR}/extras/Catch.cmake")
    catch_discover_tests(PluginProductTests)
  endif()
endif()

set(HARDCODED_OUT_DIR "${CMAKE_SOURCE_DIR}/Out")
set(CMAKE_INSTALL_PREFIX "${HARDCODED_OUT_DIR}" CACHE PATH "Hardcoded install directory" FORCE)
set(CMAKE_INSTALL_DEFAULT_COMPONENT_NAME runtime)

function(install_plugin_artifact target_name)
  if(NOT TARGET ${target_name})
    return()
  endif()

  if(APPLE OR "${target_name}" STREQUAL "PluginProduct_Standalone")
    install(TARGETS ${target_name}
      RUNTIME DESTINATION "${HARDCODED_OUT_DIR}"
      LIBRARY DESTINATION "${HARDCODED_OUT_DIR}"
      ARCHIVE DESTINATION "${HARDCODED_OUT_DIR}"
      BUNDLE DESTINATION "${HARDCODED_OUT_DIR}"
      COMPONENT runtime
    )
  else()
    install(CODE
      "set(_bin \"$<TARGET_FILE:${target_name}>\")
       if(NOT EXISTS \"\${_bin}\")
         message(FATAL_ERROR \"Target file for ${target_name} not found at '\${_bin}'\")
       endif()

       get_filename_component(_p1 \"\${_bin}\" DIRECTORY)
       get_filename_component(_p2 \"\${_p1}\" DIRECTORY)
       get_filename_component(_bundle \"\${_p2}\" DIRECTORY)

       if(NOT IS_DIRECTORY \"\${_bundle}\")
         message(FATAL_ERROR \"Bundle directory for ${target_name} not found at '\${_bundle}'\")
       endif()

       get_filename_component(_bundle_name \"\${_bundle}\" NAME)
       set(_dest \"${HARDCODED_OUT_DIR}/\${_bundle_name}\")

       execute_process(COMMAND \"${CMAKE_COMMAND}\" -E rm -rf \"\${_dest}\")
       execute_process(
         COMMAND \"${CMAKE_COMMAND}\" -E copy_directory \"\${_bundle}\" \"\${_dest}\"
         RESULT_VARIABLE _copy_result
       )

       if(NOT _copy_result EQUAL 0)
         message(FATAL_ERROR \"Failed to copy bundle '\${_bundle}' to '\${_dest}'\")
       endif()"
      COMPONENT runtime
    )
  endif()
endfunction()

install_plugin_artifact(PluginProduct_AU)
install_plugin_artifact(PluginProduct_VST3)
install_plugin_artifact(PluginProduct_AAX)
install_plugin_artifact(PluginProduct_Standalone)
