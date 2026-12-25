cmake_minimum_required(VERSION 3.28)

if(WIN32)
  set(CMAKE_OBJECT_PATH_MAX 1024)
endif()

project(
  "solid_principle"
  VERSION "0.1.0"
  DESCRIPTION "SOLID Principle with cxx20 module"
  LANGUAGES "CXX")

# string(STRIP "${PROJECT_NAME}" PROJECT_TARGET_PREFIX)
# string(TOLOWER
# "${PROJECT_TARGET_PREFIX}" PROJECT_TARGET_PREFIX)
# string(REGEX REPLACE "[ -]" "_"
# PROJECT_TARGET_PREFIX "${PROJECT_TARGET_PREFIX}")
# string(TOUPPER PROJECT_TARGET_PREFIX_UP
# "${PROJECT_TARGET_PREFIX}")
string(TOUPPER "${PROJECT_NAME}"
  _PROJECT_NAME_UP)
string(TOLOWER "j_arb.learn_cpp"
  _PROJECT_GROUP)

string(TOLOWER ${_PROJECT_GROUP}.${PROJECT_NAME}
  _PROJECT_CXX_PRIMARY_MODULE_NAME)

list(APPEND CMAKE_MODULE_PATH
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(GNUInstallDirs)
include(CTest)
include(CfgTargetCommonProperties)
include(AddTargetCompileOptionsWarnings)
include(AddTargetCompileSanitizers)
include(SyncTargetResources)

if(NOT CMAKE_BUILD_TYPE AND
  NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE "Debug" CACHE STRING
    "CMake build-type" FORCE)
endif()
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# REM: Project Options
option(${_PROJECT_NAME_UP}_BUILD_APP
  "Build app" ${PROJECT_IS_TOP_LEVEL})
option(${_PROJECT_NAME_UP}_BUILD_TESTING
  "Build testing" ${PROJECT_IS_TOP_LEVEL})
option(${_PROJECT_NAME_UP}_ENABLE_WARNING
  "Enable strict compiler warnings" ON)
option(${_PROJECT_NAME_UP}_WARNING_AS_ERROR
  "Enable compiler warnings as error" OFF)
option(${_PROJECT_NAME_UP}_INSTALL
  "Enable CMake install and CPack packaging rules"
  ${PROJECT_IS_TOP_LEVEL})
option(${_PROJECT_NAME_UP}_SYNC_MAIN_RESOURCE
  "Sync main read-only resources post-build" ON)
option(${_PROJECT_NAME_UP}_SYNC_TEST_RESOURCE
  "Sync test read-only resources post-build" ON)

set(${_PROJECT_NAME_UP}_SAN_MODES "none" CACHE STRING
  "Sanitizer mode (none, address, undefined, memory, thread, or a comma-separated combination)")
set_property(CACHE ${_PROJECT_NAME_UP}_SAN_MODES PROPERTY STRINGS
  "none" "address" "undefined" "memory" "thread" "address,undefined")

string(STRIP "${${_PROJECT_NAME_UP}_SAN_MODES}"
  _normalized_san_mode)
string(TOLOWER "${_normalized_san_mode}"
  _normalized_san_mode)
set(${_PROJECT_NAME_UP}_SAN_MODES
  "${_normalized_san_mode}" CACHE STRING
  "Sanitizer mode (none, address, undefined, memory, thread, or a comma-separated combination)" FORCE)
unset(_normalized_san_mode)

if(NOT "${${_PROJECT_NAME_UP}_SAN_MODES}" STREQUAL "none")
  string(REPLACE "," ";" _san_list "${${_PROJECT_NAME_UP}_SAN_MODES}")
  set(_invalid_tokens "${_san_list}")
  list(FILTER _invalid_tokens EXCLUDE REGEX "^(address|undefined|memory|thread|leak)$")

  #REM: Invalid if: unknown token, empty token (e.g. "address,"), >1 primary sanitizer, or leak + memory/thread
  if(_invalid_tokens OR "${${_PROJECT_NAME_UP}_SAN_MODES}" MATCHES "(^,|,,|,$)"
    OR ("${${_PROJECT_NAME_UP}_SAN_MODES}" MATCHES "(address|memory|thread).*(address|memory|thread)")
    OR ("leak" IN_LIST _san_list AND ("memory" IN_LIST _san_list OR "thread" IN_LIST _san_list)))
    message(FATAL_ERROR
      "Invalid ${_PROJECT_NAME_UP}_SAN_MODES='${${_PROJECT_NAME_UP}_SAN_MODES}'. "
      "Use 'none' or valid combinations (e.g., [address], [undefined], [memory], [thread], [leak], [address,undefined], [address,leak,undefined]).")
  endif()

  unset(_san_list)
  unset(_invalid_tokens)

  # REM: MSVC /fsanitize=address is incompatible with /RTC1 runtime checks
  if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    foreach(_cfg DEBUG RELWITHDEBINFO MINSIZEREL RELEASE)
      string(REGEX REPLACE "/RTC[1su]" "" CMAKE_CXX_FLAGS_${_cfg} 
        "${CMAKE_CXX_FLAGS_${_cfg}}")
    endforeach()
    string(REGEX REPLACE "/RTC[1su]" "" CMAKE_CXX_FLAGS 
      "${CMAKE_CXX_FLAGS}")
  endif()
endif()

option(${_PROJECT_NAME_UP}_SAN_RECOVER
  "Allow sanitizers to continue execution after detecting an error" OFF)

# REM: Library Type
if(BUILD_SHARED_LIBS)
  set(_default_core_type "SHARED")
else()
  set(_default_core_type "STATIC")
endif()

set(${_PROJECT_NAME_UP}_CORE_TYPE "${_default_core_type}"
  CACHE STRING "Library build mode: STATIC, SHARED, or INTERFACE")

set_property(CACHE ${_PROJECT_NAME_UP}_CORE_TYPE
  PROPERTY STRINGS "STATIC" "SHARED" "INTERFACE")

string(TOUPPER "${${_PROJECT_NAME_UP}_CORE_TYPE}"
  _normalized_core_type)
set(${_PROJECT_NAME_UP}_CORE_TYPE
  "${_normalized_core_type}" CACHE STRING
  "Library build mode: STATIC, SHARED, or INTERFACE" FORCE)
unset(_normalized_core_type)

if(NOT "${${_PROJECT_NAME_UP}_CORE_TYPE}" MATCHES
  "^(STATIC|SHARED|INTERFACE)$")
  message(FATAL_ERROR
    "Invalid ${_PROJECT_NAME_UP}_CORE_TYPE='${${_PROJECT_NAME_UP}_CORE_TYPE}'. Must be STATIC, SHARED, or INTERFACE.")
endif()

unset(_default_core_type)
# REM: Library Type (END)

# REM: Project Options (END)

# REM: Subdirectories
add_subdirectory("src/main/cpp")

if(BUILD_TESTING AND ${_PROJECT_NAME_UP}_BUILD_TESTING)
  enable_testing()
  add_subdirectory("src/test/cpp")
endif()

# REM: Subdirectories (END)

# REM: CPack Packaging Cfg (Top-Level Only)
if(${_PROJECT_NAME_UP}_INSTALL)
  if(NOT DEFINED _PROJECT_GROUP OR "${_PROJECT_GROUP}" STREQUAL "")
    message(FATAL_ERROR
      "_PROJECT_GROUP is not set! Define set(_PROJECT_GROUP \"...\") before CPack.")
  endif()

  set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
  set(CPACK_PACKAGE_VENDOR "${_PROJECT_GROUP}")
  set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
  set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
  set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")

  set(_license_path "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
  set(_PROJECT_LICENSE_YEAR "2026")
  set(_PROJECT_LICENSE_EMAIL "jayo.adonisraphael@gmail.com")

  if(EXISTS "${_license_path}")
    if(NOT IS_DIRECTORY "${_license_path}")
      set(CPACK_RESOURCE_FILE_LICENSE "${_license_path}")
    else()
      file(GLOB _license_files CONFIGURE_DEPENDS "${_license_path}/*.txt")
      set(_compound_license_filepath "${CMAKE_CURRENT_BINARY_DIR}/COMPOUND_LICENSE.txt")
      file(WRITE "${_compound_license_filepath}" "")

      foreach(_lic IN LISTS _license_files)
        file(READ "${_lic}" _lic_content)
        string(REPLACE "<holder>" "${CPACK_PACKAGE_VENDOR}" _lic_content "${_lic_content}")
        string(REPLACE "<year>" "${_PROJECT_LICENSE_YEAR}" _lic_content "${_lic_content}")
        string(REPLACE "<email>" "${_PROJECT_LICENSE_EMAIL}" _lic_content "${_lic_content}")
        file(APPEND "${_compound_license_filepath}" "${_lic_content}\n\n===\n\n")
      endforeach()

      set(CPACK_RESOURCE_FILE_LICENSE "${_compound_license_filepath}")
      unset(_compound_license_filepath)
    endif()
  endif()

  if(WIN32)
    set(CPACK_GENERATOR "ZIP")
  else()
    set(CPACK_GENERATOR "TGZ")
  endif()

  include(CPack)
  unset(_license_path)
endif()

# REM: CPack Packaging Cfg (Top-Level Only) (END)
