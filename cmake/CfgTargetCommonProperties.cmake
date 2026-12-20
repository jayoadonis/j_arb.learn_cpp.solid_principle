include_guard(GLOBAL)
include(GNUInstallDirs)

function(cfg_target_common_properties target_name)
  if(NOT TARGET "${target_name}")
    message(FATAL_ERROR
      "Target '${target_name}' does not exist.")
  endif()

  if(APPLE)
    set(_rpath_origin "@loader_path")
  else()
    set(_rpath_origin "\$ORIGIN")
  endif()

  set_target_properties("${target_name}" PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    POSITION_INDEPENDENT_CODE ON
    MACOSX_RPATH ON
    INSTALL_RPATH "${_rpath_origin}/../${CMAKE_INSTALL_LIBDIR}")
endfunction()