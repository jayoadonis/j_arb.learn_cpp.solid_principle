# REM: app_test [WHITE_BOX]
include(GNUInstallDirs)

find_package(Catch2 3 REQUIRED)
include(Catch)
set(_private_cxx_test_start
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.test.main.cpp")

set(_private_cxx_unit_test_sources
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.test.unit.san.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.test.unit.core.health.metadata.cpp")

set(_private_cxx_integration_test_sources)

get_target_property(_core_public_modules ${_PROJECT_GROUP}::${PROJECT_NAME}
  ${_PROJECT_NAME_UP}_PUBLIC_CXX_MODULES)
get_target_property(_core_private_modules ${_PROJECT_GROUP}::${PROJECT_NAME}
  ${_PROJECT_NAME_UP}_PRIVATE_CXX_MODULES)
get_target_property(_core_private_sources ${_PROJECT_GROUP}::${PROJECT_NAME}
  ${_PROJECT_NAME_UP}_PRIVATE_CXX_SOURCES)

add_executable(${PROJECT_NAME}_app_test
  ${_private_cxx_test_start}
  ${_private_cxx_unit_test_sources}
  ${_private_cxx_integration_test_sources}
  ${_core_private_sources})

target_compile_features(${PROJECT_NAME}_app_test
  PRIVATE cxx_std_20)
cfg_target_common_properties(${PROJECT_NAME}_app_test)

# REM: Treat all module symbols as static inside the white-box test binary
target_compile_definitions(${PROJECT_NAME}_app_test
  PRIVATE
  ${_PROJECT_NAME_UP}_STATIC_DEFINE
  ${_PROJECT_NAME_UP}_BUNDLE_NAME="${_PROJECT_CXX_PRIMARY_MODULE_NAME}.test")

# REM: Generate an independent export header for the test target so there is
# REM: ZERO dependency or MSBuild <ProjectReference> to ${PROJECT_NAME}_core
set(_test_generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(WRITE "${_test_generated_dir}/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.export.h"
  "#pragma once\n"
  "#define ${_PROJECT_NAME_UP}_EXPORT\n"
  "#define ${_PROJECT_NAME_UP}_NO_EXPORT\n"
  "#define ${_PROJECT_NAME_UP}_DEPRECATED [[deprecated]]\n"
  "#define ${_PROJECT_NAME_UP}_DEPRECATED_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED\n"
  "#define ${_PROJECT_NAME_UP}_DEPRECATED_NO_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED\n")

target_include_directories(${PROJECT_NAME}_app_test
  PRIVATE
  "${_test_generated_dir}")

target_sources(${PROJECT_NAME}_app_test
  PRIVATE
  FILE_SET core_public_modules TYPE CXX_MODULES
  BASE_DIRS "${PROJECT_SOURCE_DIR}/src/main/cpp/public"
  FILES ${_core_public_modules}
  FILE_SET core_private_modules TYPE CXX_MODULES
  BASE_DIRS "${PROJECT_SOURCE_DIR}/src/main/cpp/private"
  FILES ${_core_private_modules})

set_target_properties(${PROJECT_NAME}_app_test
  PROPERTIES
  OUTPUT_NAME "$<LOWER_CASE:${PROJECT_NAME}-${PROJECT_VERSION}-test-$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}>"
  ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
  LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
  RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/${CMAKE_INSTALL_BINDIR}")

if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
  add_target_compile_options_warnings(${PROJECT_NAME}_app_test)

  if(${_PROJECT_NAME_UP}_WARNING_AS_ERROR)
    target_compile_options(
      ${PROJECT_NAME}_app_test
      PRIVATE
      $<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:-Werror>
      $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/WX>)
  endif()
endif()

add_target_compile_sanitizers(
  ${PROJECT_NAME}_app_test
  "${${_PROJECT_NAME_UP}_SAN_MODES}"
  "${${_PROJECT_NAME_UP}_SAN_RECOVER}")

target_link_libraries(${PROJECT_NAME}_app_test
  PRIVATE Catch2::Catch2)

target_compile_definitions(${PROJECT_NAME}_app_test
  PRIVATE CATCH_CONFIG_NO_COUNTER)

set(_read_only_resources_test_dir
  "${CMAKE_CURRENT_SOURCE_DIR}/../resources")

if(${_PROJECT_NAME_UP}_SYNC_TEST_RESOURCE)
  sync_target_resources(${PROJECT_NAME}_app_test
    "${_read_only_resources_test_dir}" "resources")
endif()

set(_test_dl_paths)
# if(${_PROJECT_NAME_UP}_CORE_TYPE STREQUAL "SHARED")
#   list(APPEND _test_dl_paths "$<TARGET_FILE_DIR:${PROJECT_NAME}_core>")
# endif()
if(WIN32 AND MSVC AND "${${_PROJECT_NAME_UP}_SAN_MODES}" MATCHES "address")
  cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH _msvc_bin_dir)
  list(APPEND _test_dl_paths "${_msvc_bin_dir}")
  unset(_msvc_bin_dir)
endif()

set(_test_env)
if(NOT "${${_PROJECT_NAME_UP}_SAN_MODES}" STREQUAL "none")
  list(APPEND _test_env "UBSAN_OPTIONS=print_stacktrace=1")
endif()

#REM: Shared discovery arguments across all test passes
set(_common_catch_args
  DISCOVERY_MODE PRE_TEST
  DL_PATHS ${_test_dl_paths})

#REM: Shared CTest properties (must be quoted/escaped carefully when passed via list)
set(_common_test_props TIMEOUT 30)
string(TOLOWER "${${_PROJECT_NAME_UP}_SAN_MODES}" _san_modeS_lower)
if(NOT _san_modeS_lower STREQUAL "" AND NOT _san_modeS_lower STREQUAL "none" AND
  NOT _san_modeS_lower STREQUAL "off" AND NOT _san_modeS_lower STREQUAL "false")
  list(APPEND _test_env "UBSAN_OPTIONS=print_stacktrace=1")
  list(APPEND _common_test_props
    FAIL_REGULAR_EXPRESSION "ERROR: (Address|Leak|Thread|UndefinedBehavior)Sanitizer|runtime error:")
endif()
unset(_san_modeS_lower)

if(_test_env)
  #REM: Escape semicolons if _test_env ever contains multiple KEY=VAL pairs
  string(REPLACE ";" "\\;" _escaped_env "${_test_env}")
  list(APPEND _common_test_props ENVIRONMENT "${_escaped_env}")
endif()

#REM: Discovers all visible (non-hidden) tests and maps normal tags to CTest labels
catch_discover_tests(${PROJECT_NAME}_app_test
  ADD_TAGS_AS_LABELS
  ${_common_catch_args}
  PROPERTIES
  ${_common_test_props})

#REM: Explicitly discovers hidden unit tests ([.unit])
catch_discover_tests(${PROJECT_NAME}_app_test
  TEST_SPEC "[.unit]"
  TEST_SUFFIX " [hidden_unit]"
  ${_common_catch_args}
  PROPERTIES
  LABELS ".unit"
  ${_common_test_props})

#REM: Explicitly discovers hidden integration tests ([.integration])
catch_discover_tests(${PROJECT_NAME}_app_test
  TEST_SPEC "[.integration]"
  TEST_SUFFIX " [hidden_integration]"
  ${_common_catch_args}
  PROPERTIES
  LABELS ".integration"
  ${_common_test_props})

unset(_test_dl_paths)
unset(_test_generated_dir)
unset(_read_only_resources_test_dir)
unset(_private_cxx_unit_test_sources)
unset(_private_cxx_test_start)

# REM: app_test [WHITE_BOX] (END)
