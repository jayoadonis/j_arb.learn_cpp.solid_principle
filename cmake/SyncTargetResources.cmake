include_guard(GLOBAL)
include(GNUInstallDirs)

#[[
-prepend_dest_res_dir: ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}
]]
function(sync_target_resources
  target_name src_res_dir prepend_dest_res_dir)
  if(NOT TARGET "${target_name}")
    message(FATAL_ERROR "Target '${target_name}' does not exist.")
  endif()

  if(EXISTS "${src_res_dir}")
    set(_dest_res_dir "$<TARGET_FILE_DIR:${target_name}>/../${prepend_dest_res_dir}")

    add_custom_command(
      TARGET "${target_name}" POST_BUILD
      COMMAND "${CMAKE_COMMAND}"
      -E make_directory "${_dest_res_dir}"
      COMMAND "${CMAKE_COMMAND}"
      -E copy_directory_if_different "${src_res_dir}" "${_dest_res_dir}"
      COMMAND "${CMAKE_COMMAND}"
      -E rm -f "${_dest_res_dir}/.keep" "${_dest_res_dir}/.gitkeep"
      COMMENT "Syncing read-only resources to ${_dest_res_dir}"
      VERBATIM
    )
  endif()
endfunction()
