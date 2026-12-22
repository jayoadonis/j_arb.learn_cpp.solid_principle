include(GenerateExportHeader)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(_primary_module
  ${_PROJECT_GROUP}.${PROJECT_NAME})

# REM: Core
add_library(${PROJECT_NAME}_core
  ${${_PROJECT_NAME_UP}_CORE_TYPE})
add_library(${_PROJECT_GROUP}::${PROJECT_NAME}
  ALIAS ${PROJECT_NAME}_core)

target_compile_features(
  ${PROJECT_NAME}_core PUBLIC cxx_std_20)

if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "INTERFACE")
  set(_bundle_visibility INTERFACE)
  set(_private_cxx_module_visibility PUBLIC)
  target_compile_definitions(
    ${PROJECT_NAME}_core INTERFACE
    ${_PROJECT_NAME_UP}_STATIC_DEFINE)
else()
  set(_bundle_visibility PRIVATE)
  set(_private_cxx_module_visibility PRIVATE)

  if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
    add_target_compile_options_warnings(
      ${PROJECT_NAME}_core)
  endif()

  if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "STATIC")
    set_property(TARGET ${PROJECT_NAME}_core
      PROPERTY OUTPUT_NAME
      "$<LOWER_CASE:${PROJECT_NAME}-${PROJECT_VERSION}-$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}>")
  else()
    set_property(TARGET ${PROJECT_NAME}_core
      PROPERTY OUTPUT_NAME
      "${_PROJECT_GROUP}.${PROJECT_NAME}")
  endif()

  cfg_target_common_properties(${PROJECT_NAME}_core)
  set_target_properties(${PROJECT_NAME}_core
    PROPERTIES
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    ARCHIVE_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    LIBRARY_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    RUNTIME_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_BINDIR}")
endif()

set_target_properties(
  ${PROJECT_NAME}_core PROPERTIES
  EXPORT_NAME "${PROJECT_NAME}"
  LINKER_LANGUAGE CXX)

target_compile_definitions(
  ${PROJECT_NAME}_core
  ${_bundle_visibility}
  ${_PROJECT_NAME_UP}_BUNDLE_NAME="${PROJECT_NAME}")

set(_generated_dir
  "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(_generated_cxx_main_header_export_filepath
  "${_generated_dir}/${_primary_module}.export.h")

if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "INTERFACE")
  file(WRITE "${_generated_cxx_main_header_export_filepath}"
    "#pragma once"
    "#define ${_PROJECT_NAME_UP}_EXPORT"
    "#define ${_PROJECT_NAME_UP}_NO_EXPORT"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED [[deprecated]]"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED_NO_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED")
else()
  generate_export_header(${PROJECT_NAME}_core
    BASE_NAME "${_PROJECT_NAME_UP}"
    EXPORT_FILE_NAME "${_generated_cxx_main_header_export_filepath}")
endif()

target_sources(${PROJECT_NAME}_core
  PUBLIC
  FILE_SET cxx_generated_headers TYPE HEADERS
  BASE_DIRS "${_generated_dir}"
  FILES "${_generated_cxx_main_header_export_filepath}")

unset(_generated_dir)
unset(_generated_cxx_main_header_export_filepath)

set(_public_cxx_main_headers "")
set(_public_cxx_main_modules
  public/${_primary_module}.ixx
  public/${_primary_module}.core.IObject.ixx
  public/${_primary_module}.core.Object.ixx
  public/${_primary_module}.core.health.Metadata.ixx
  public/${_primary_module}.core.effect.EType.ixx)

set(_private_cxx_main_headers "")
set(_private_cxx_main_modules
  private/${_primary_module}.core.internal.demangle.ixx)
set(_private_cxx_main_sources
  private/${_primary_module}.core.Object.cpp
  private/${_primary_module}.core.health.Metadata.cpp
  private/${_primary_module}.core.effect.EType.cpp)

target_sources(${PROJECT_NAME}_core
  PUBLIC
  FILE_SET public_cxx_main_modules TYPE CXX_MODULES
  BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/public"
  FILES
  ${_public_cxx_main_modules})

target_sources(${PROJECT_NAME}_core
  PRIVATE
  FILE_SET private_cxx_main_modules TYPE CXX_MODULES
  BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/private"
  FILES
  ${_private_cxx_main_modules})

target_sources(${PROJECT_NAME}_core
  PRIVATE
  ${_private_cxx_main_sources})

unset(_public_cxx_main_headers)
unset(_public_cxx_main_modules)
unset(_private_cxx_main_headers)
unset(_private_cxx_main_modules)
unset(_private_cxx_main_sources)

# REM: Core (END)

# REM: App
set(_private_cxx_main_start
  private/${_primary_module}.main.cpp)

add_executable(${PROJECT_NAME}_app
  ${_private_cxx_main_start})
target_compile_features(${PROJECT_NAME}_app
  PRIVATE cxx_std_20)

if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
  cfg_target_common_properties(${PROJECT_NAME}_app)
endif()

set_target_properties(${PROJECT_NAME}_app PROPERTIES
  OUTPUT_NAME "$<LOWER_CASE:${PROJECT_NAME}-${PROJECT_VERSION}-$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}>"
  ARCHIVE_OUTPUT_DIRECTORY
  "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
  LIBRARY_OUTPUT_DIRECTORY
  "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
  RUNTIME_OUTPUT_DIRECTORY
  "$<CONFIG>/${CMAKE_INSTALL_BINDIR}")

if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
  add_target_compile_options_warnings(
    ${PROJECT_NAME}_app)
endif()

target_link_libraries(${PROJECT_NAME}_app
  PRIVATE
  ${_PROJECT_GROUP}::${PROJECT_NAME})

set(_resources_main_dir
  "${CMAKE_CURRENT_SOURCE_DIR}/../resources")

if(${_PROJECT_NAME_UP}_SYNC_MAIN_RESOURCE)
  sync_target_resources(${PROJECT_NAME}_app
    "${_resources_main_dir}" "resources")
endif()

# REM: App (END)