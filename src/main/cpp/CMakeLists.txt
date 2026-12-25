include(GenerateExportHeader)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# REM: Core
add_library(${PROJECT_NAME}_core
  ${${_PROJECT_NAME_UP}_CORE_TYPE})
add_library(${_PROJECT_GROUP}::${PROJECT_NAME}
  ALIAS ${PROJECT_NAME}_core)

target_compile_features(
  ${PROJECT_NAME}_core PUBLIC cxx_std_20)

if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "INTERFACE")
  set(_bundle_visibility PUBLIC)
  target_compile_definitions(
    ${PROJECT_NAME}_core INTERFACE
    ${_PROJECT_NAME_UP}_STATIC_DEFINE)
else()
  set(_bundle_visibility PRIVATE)

  if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "STATIC")
    set_property(TARGET ${PROJECT_NAME}_core
      PROPERTY OUTPUT_NAME
      "$<LOWER_CASE:${_PROJECT_GROUP}.${PROJECT_NAME}-${PROJECT_VERSION}-$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}>")
  else()
    set_target_properties(${PROJECT_NAME}_core
      PROPERTIES
      OUTPUT_NAME
      "$<LOWER_CASE:${_PROJECT_GROUP}.${PROJECT_NAME}>"
      VERSION "${PROJECT_VERSION}"
      SOVERSION "${PROJECT_VERSION_MAJOR}"
      DEBUG_POSTFIX "-d"
    )
  endif()

  cfg_target_common_properties(${PROJECT_NAME}_core)
  set_target_properties(${PROJECT_NAME}_core
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    LIBRARY_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    RUNTIME_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_BINDIR}")

  if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
    add_target_compile_options_warnings(
      ${PROJECT_NAME}_core)

    if(${_PROJECT_NAME_UP}_WARNING_AS_ERROR)
      target_compile_options(
        ${PROJECT_NAME}_core
        PRIVATE
        $<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:-Werror>
        $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/WX>)
    endif()
  endif()
endif()

add_target_compile_sanitizers(
  ${PROJECT_NAME}_core
  "${${_PROJECT_NAME_UP}_SAN_MODES}"
  "${${_PROJECT_NAME_UP}_SAN_RECOVER}")

set_target_properties(
  ${PROJECT_NAME}_core PROPERTIES
  EXPORT_NAME "${PROJECT_NAME}"
  LINKER_LANGUAGE CXX)

target_compile_definitions(
  ${PROJECT_NAME}_core
  ${_bundle_visibility}
  ${_PROJECT_NAME_UP}_BUNDLE_NAME="${_PROJECT_CXX_PRIMARY_MODULE_NAME}")

set(_generated_dir
  "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(_generated_cxx_main_header_export_filepath
  "${_generated_dir}/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.export.h")

if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "INTERFACE")
  file(WRITE "${_generated_cxx_main_header_export_filepath}"
    "#pragma once\n"
    "#define ${_PROJECT_NAME_UP}_EXPORT\n"
    "#define ${_PROJECT_NAME_UP}_NO_EXPORT\n"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED [[deprecated]]\n"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED\n"
    "#define ${_PROJECT_NAME_UP}_DEPRECATED_NO_EXPORT ${_PROJECT_NAME_UP}_DEPRECATED\n")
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

set(_public_cxx_main_modules
  "${CMAKE_CURRENT_SOURCE_DIR}/public/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.ixx"
  "${CMAKE_CURRENT_SOURCE_DIR}/public/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.IObject.ixx"
  "${CMAKE_CURRENT_SOURCE_DIR}/public/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.Object.ixx"
  "${CMAKE_CURRENT_SOURCE_DIR}/public/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.health.Metadata.ixx"
  "${CMAKE_CURRENT_SOURCE_DIR}/public/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.effect.EType.ixx")

set(_private_cxx_main_modules
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.internal.demangle.ixx")

set(_private_cxx_main_sources
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.Object.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.health.Metadata.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.core.effect.EType.cpp")

if("${${_PROJECT_NAME_UP}_CORE_TYPE}" STREQUAL "INTERFACE")
  target_sources(${PROJECT_NAME}_core
    INTERFACE
    FILE_SET public_cxx_main_modules TYPE CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/public"
    FILES ${_public_cxx_main_modules}
    FILE_SET private_cxx_main_modules TYPE CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/private"
    FILES ${_private_cxx_main_modules})
  target_sources(${PROJECT_NAME}_core
    INTERFACE ${_private_cxx_main_sources})
else()
  target_sources(${PROJECT_NAME}_core
    PUBLIC
    FILE_SET public_cxx_main_modules TYPE CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/public"
    FILES ${_public_cxx_main_modules})

  target_sources(${PROJECT_NAME}_core
    PRIVATE
    FILE_SET private_cxx_main_modules TYPE CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/private"
    FILES ${_private_cxx_main_modules})

  target_sources(${PROJECT_NAME}_core
    PRIVATE ${_private_cxx_main_sources})
endif()

# REM: Store full paths for white-box test targets
set_target_properties(${PROJECT_NAME}_core PROPERTIES
  ${_PROJECT_NAME_UP}_PUBLIC_CXX_MODULES "${_public_cxx_main_modules}"
  ${_PROJECT_NAME_UP}_PRIVATE_CXX_MODULES "${_private_cxx_main_modules}"
  ${_PROJECT_NAME_UP}_PRIVATE_CXX_SOURCES "${_private_cxx_main_sources}"
  ${_PROJECT_NAME_UP}_GENERATED_HEADER_DIR "${_generated_dir}")

unset(_generated_dir)
unset(_generated_cxx_main_header_export_filepath)
unset(_public_cxx_main_modules)
unset(_private_cxx_main_modules)
unset(_private_cxx_main_sources)

# REM: Core (END)

# REM: App
if(${_PROJECT_NAME_UP}_BUILD_APP)
  set(_private_cxx_main_start
    "private/${_PROJECT_CXX_PRIMARY_MODULE_NAME}.main.cpp")

  add_executable(${PROJECT_NAME}_app
    ${_private_cxx_main_start})
  target_compile_features(${PROJECT_NAME}_app
    PRIVATE cxx_std_20)

  cfg_target_common_properties(${PROJECT_NAME}_app)

  set_target_properties(${PROJECT_NAME}_app PROPERTIES
    OUTPUT_NAME "$<LOWER_CASE:${_PROJECT_GROUP}.${PROJECT_NAME}-${PROJECT_VERSION}-$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}>"
    ARCHIVE_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    LIBRARY_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_LIBDIR}"
    RUNTIME_OUTPUT_DIRECTORY
    "$<CONFIG>/${CMAKE_INSTALL_BINDIR}")

  if(${_PROJECT_NAME_UP}_ENABLE_WARNING)
    add_target_compile_options_warnings(
      ${PROJECT_NAME}_app)

    if(${_PROJECT_NAME_UP}_WARNING_AS_ERROR)
      target_compile_options(
        ${PROJECT_NAME}_app
        PRIVATE
        $<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:-Werror>
        $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/WX>)
    endif()
  endif()

  add_target_compile_sanitizers(
    ${PROJECT_NAME}_app
    "${${_PROJECT_NAME_UP}_SAN_MODES}"
    "${${_PROJECT_NAME_UP}_SAN_RECOVER}")

  target_link_libraries(${PROJECT_NAME}_app
    PRIVATE
    ${_PROJECT_GROUP}::${PROJECT_NAME})

  set(_read_only_resources_main_dir
    "${CMAKE_CURRENT_SOURCE_DIR}/../resources")

  if(${_PROJECT_NAME_UP}_SYNC_MAIN_RESOURCE)
    sync_target_resources(${PROJECT_NAME}_app
      "${_read_only_resources_main_dir}" "resources")
  endif()

  unset(_read_only_resources_main_dir)
  unset(_private_cxx_main_start)
endif()

# REM: App (END)