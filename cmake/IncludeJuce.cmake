if(DEFINED _PLUGIN_PRODUCT_INCLUDE_JUCE_INCLUDED)
  return()
endif()
set(_PLUGIN_PRODUCT_INCLUDE_JUCE_INCLUDED TRUE)

if(NOT DEFINED CPM_PATH)
  set(CPM_PATH "${CMAKE_SOURCE_DIR}/cmake/CPM.cmake")
endif()

if(NOT EXISTS "${CPM_PATH}")
  message(FATAL_ERROR "IncludeJuce.cmake: CPM.cmake not found at '${CPM_PATH}'")
endif()

include("${CPM_PATH}")

if(NOT DEFINED JUCE_GITHUB_REPOSITORY OR JUCE_GITHUB_REPOSITORY STREQUAL "")
  set(JUCE_GITHUB_REPOSITORY "juce-framework/JUCE")
endif()

if(NOT DEFINED JUCE_REF OR JUCE_REF STREQUAL "")
  set(JUCE_REF "8.0.12")
endif()

if(NOT DEFINED USE_LOCAL_JUCE_IF_AVAILABLE)
  set(USE_LOCAL_JUCE_IF_AVAILABLE ON)
endif()

set(_candidate_local "")
if(USE_LOCAL_JUCE_IF_AVAILABLE)
  if(DEFINED JUCE_LOCAL_DIR AND NOT JUCE_LOCAL_DIR STREQUAL "")
    set(_candidate_local "${JUCE_LOCAL_DIR}")
  else()
    if(APPLE)
      set(_candidate_local "/Applications/JUCE")
    elseif(WIN32)
      set(_candidate_local "C:/ProgramData/JUCE")
    endif()
  endif()
endif()

set(_use_local FALSE)
if(_candidate_local)
  if(EXISTS "${_candidate_local}/modules/juce_core/juce_core.h" OR EXISTS "${_candidate_local}/CMakeLists.txt")
    set(_use_local TRUE)
  endif()
endif()

if(_use_local)
  message(STATUS "IncludeJuce.cmake: Using local JUCE at ${_candidate_local}")
  CPMAddPackage(
    NAME juce
    SOURCE_DIR "${_candidate_local}"
    OPTIONS
      "JUCE_ENABLE_MODULE_SOURCE_GROUPS ON"
  )
  set(JUCE_SOURCE_IS_LOCAL TRUE)
  set(JUCE_USED_SOURCE "${_candidate_local}")
else()
  message(STATUS "IncludeJuce.cmake: Fetching JUCE from ${JUCE_GITHUB_REPOSITORY} @ ${JUCE_REF}")
  CPMAddPackage(
    NAME juce
    GITHUB_REPOSITORY ${JUCE_GITHUB_REPOSITORY}
    GIT_TAG ${JUCE_REF}
    OPTIONS
      "JUCE_ENABLE_MODULE_SOURCE_GROUPS ON"
  )
  set(JUCE_SOURCE_IS_LOCAL FALSE)
  if(DEFINED juce_SOURCE_DIR)
    set(JUCE_USED_SOURCE "${juce_SOURCE_DIR}")
  endif()
endif()

set(JUCE_SOURCE_IS_LOCAL "${JUCE_SOURCE_IS_LOCAL}" CACHE BOOL "True when local JUCE was used")
set(JUCE_USED_SOURCE "${JUCE_USED_SOURCE}" CACHE PATH "Path used as JUCE source")
mark_as_advanced(JUCE_SOURCE_IS_LOCAL JUCE_USED_SOURCE)
