include_guard(GLOBAL)
include(CheckCXXSourceCompiles)
include(CMakePushCheckState)

function(add_target_compile_sanitizers TARGET_NAME SAN_MODES SAN_RECOVER)

  if(NOT TARGET "${TARGET_NAME}")
    message(FATAL_ERROR "Target '${TARGET_NAME}' does not exist.")
  endif()

  string(STRIP "${SAN_MODES}" _modes)
  string(TOLOWER "${_modes}" _modes)
  if(_modes STREQUAL "" OR _modes STREQUAL "none" OR
    _modes STREQUAL "off" OR _modes STREQUAL "false")
    return()
  endif()

  string(STRIP "${SAN_RECOVER}" _is_recover)
  string(TOUPPER "${_is_recover}" _is_recover)
  if("${_is_recover}" STREQUAL "" OR
    (NOT "${_is_recover}" STREQUAL "ON" AND
       NOT "${_is_recover}" STREQUAL "OFF" AND
       NOT "${_is_recover}" STREQUAL "TRUE" AND
       NOT "${_is_recover}" STREQUAL "FALSE"))
    message(FATAL_ERROR
      "Invalid sanitizer recovery setting '${SAN_RECOVER}'. Expected ON/OFF or TRUE/FALSE.")
  endif()

  get_target_property(_target_type "${TARGET_NAME}" TYPE)
  if(_target_type STREQUAL "INTERFACE_LIBRARY")
    set(_visibility INTERFACE)
  else()
    set(_visibility PRIVATE)
  endif()

  #REM: Determine frontend flag syntax (/fsanitize= vs -fsanitize=)
  if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set(_san_compile_flag "/fsanitize=${_modes}")
    set(_san_link_flags "")
    #REM: MSVC cl.exe requires /INCREMENTAL:NO with ASan (ignored/unneeded by clang-cl)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
      #REM: Prevent MSVC ABI mismatch when linking ASan targets against non-ASan prebuilt libraries.
      list(APPEND _san_compile_flag
        "/D_DISABLE_STRING_ANNOTATION"
        "/D_DISABLE_VECTOR_ANNOTATION")
      list(APPEND _san_link_flags "/INCREMENTAL:NO")
    else()
      list(APPEND _san_link_flags "/fsanitize=${_modes}")
    endif()
  else()
    set(_san_compile_flag "-fsanitize=${_modes}")
    set(_san_link_flags "-fsanitize=${_modes}")
  endif()

  #REM: Probe whether the active compiler + linker + OS combination actually supports the requested sanitizer(s)
  string(MAKE_C_IDENTIFIER "${CMAKE_CXX_COMPILER_ID}_${CMAKE_SYSTEM_NAME}_${_modes}" _cache_var)
  set(_cache_var "HAVE_SANITIZER_${_cache_var}")

  cmake_push_check_state(RESET)
  #REM: Strip /RTC1 during the probe if MSVC is used in Debug mode
  if(MSVC)
    string(REGEX REPLACE "/RTC[1su]" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    string(REGEX REPLACE "/RTC[1su]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
  endif()
  set(CMAKE_REQUIRED_FLAGS "${_san_compile_flag}")
  set(CMAKE_REQUIRED_LINK_OPTIONS "${_san_link_flags}")
  check_cxx_source_compiles("int main() { return 0; }" ${_cache_var})
  cmake_pop_check_state()

  if(NOT ${_cache_var})
    message(FATAL_ERROR
      "Sanitizer mode '${SAN_MODES}' is not supported by ${CMAKE_CXX_COMPILER_ID} on ${CMAKE_SYSTEM_NAME}.")
  endif()

  #REM: Apply primary sanitizer compile and link flags
  target_compile_options("${TARGET_NAME}" ${_visibility} "${_san_compile_flag}")
  if(_san_link_flags)
    target_link_options("${TARGET_NAME}" ${_visibility} ${_san_link_flags})
  endif()

  #REM: Add frame pointers on GNU-like frontends for readable stack traces
  if(NOT CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options("${TARGET_NAME}" 
      ${_visibility} "-fno-omit-frame-pointer")
  endif()

  #REM: Handle continue-on-error recovery flags portably
  if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    if(_is_recover)
      message(WARNING
        "MSVC cl.exe does not support continue-on-error sanitizer recovery; ignoring (SAN_RECOVER=${SAN_RECOVER}) in (SAN_MODES=${SAN_MODES}).")
    endif()
  else()
    #REM: Supported by GCC, Clang, AppleClang, and Clang-CL
    if(_is_recover)
      target_compile_options("${TARGET_NAME}" 
        ${_visibility} "-fsanitize-recover=${_modes}")
    else()
      target_compile_options("${TARGET_NAME}" 
        ${_visibility} "-fno-sanitize-recover=${_modes}")
    endif()
  endif()
endfunction()
