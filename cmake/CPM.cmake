# SPDX-License-Identifier: MIT
#
# SPDX-FileCopyrightText: Copyright (c) 2019-2023 Lars Melchior and contributors

set(CPM_DOWNLOAD_VERSION 0.40.2)
set(CPM_HASH_SUM "c8cdc32c03816538ce22781ed72964dc864b2a34a310d3b7104812a5ca2d835d")

if(CPM_SOURCE_CACHE)
  set(CPM_DOWNLOAD_LOCATION "${CPM_SOURCE_CACHE}/cpm/CPM_${CPM_DOWNLOAD_VERSION}.cmake")
elseif(DEFINED ENV{CPM_SOURCE_CACHE})
  set(CPM_DOWNLOAD_LOCATION "$ENV{CPM_SOURCE_CACHE}/cpm/CPM_${CPM_DOWNLOAD_VERSION}.cmake")
else()
  set(CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")
endif()

get_filename_component(CPM_DOWNLOAD_LOCATION ${CPM_DOWNLOAD_LOCATION} ABSOLUTE)
get_filename_component(_CPM_DOWNLOAD_DIRECTORY ${CPM_DOWNLOAD_LOCATION} DIRECTORY)

# BA_PluginScripts sets CPM_SOURCE_CACHE, while local manual builds may not.
# If the CPM cache location changes between runs in the same build directory,
# cached CPM_* variables can force an early return before CPMAddPackage is defined.
if(DEFINED CPM_DIRECTORY AND NOT CPM_DIRECTORY STREQUAL _CPM_DOWNLOAD_DIRECTORY)
  unset(CPM_DIRECTORY CACHE)
  unset(CPM_VERSION CACHE)
  unset(CPM_FILE CACHE)
  unset(CPM_PACKAGES CACHE)
endif()

file(
  DOWNLOAD
  https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
  ${CPM_DOWNLOAD_LOCATION}
  STATUS CPM_DOWNLOAD_STATUS
  EXPECTED_HASH SHA256=${CPM_HASH_SUM}
)

list(GET CPM_DOWNLOAD_STATUS 0 CPM_DOWNLOAD_STATUS_CODE)
if(NOT CPM_DOWNLOAD_STATUS_CODE EQUAL 0)
  list(GET CPM_DOWNLOAD_STATUS 1 CPM_DOWNLOAD_STATUS_MESSAGE)
  message(FATAL_ERROR "Failed to download CPM.cmake: ${CPM_DOWNLOAD_STATUS_MESSAGE}")
endif()

include(${CPM_DOWNLOAD_LOCATION})

if(NOT COMMAND CPMAddPackage)
  message(FATAL_ERROR "CPM.cmake loaded but CPMAddPackage is unavailable. Delete your build directory and retry.")
endif()
