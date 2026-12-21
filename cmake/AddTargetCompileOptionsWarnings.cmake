include_guard(GLOBAL)

function(add_target_compile_options_warnings target_name)
  if(NOT TARGET "${target_name}")
    message(FATA_ERROR "Target '${target_name}' does not exist.")
  endif()

  if(NOT TARGET target_compile_options_warnings)
    add_library(target_compile_options_warnings INTERFACE)
    target_compile_options(target_compile_options_warnings
      INTERFACE

      # REM: (GNU-style) gcc | clang | apple-clang | mingw
      $<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wconversion
      -Wsign-conversion
      -Wnon-virtual-dtor
      -Wuninitialized
      -Wold-style-cast
      -Wcast-align
      -Woverloaded-virtual
      -Wnull-dereference
      -Wdouble-promotion
      -Wformat=2
      -Wimplicit-fallthrough
      $<$<CXX_COMPILER_ID:GNU>:
      -Wmisleading-indentation 
      -Wduplicated-cond 
      -Wduplicated-branches 
      -Wlogical-op 
      -Wuseless-cast>
      >

      # REM: (MSVC-style) cl.exe | clang-cl.exe
      $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:
      /W4
      /permissive-
      /Zc:__cplusplus
      /wd4251 # REM: disable: 'type' needs to have dll-interface to be used by clients of class (safe for private STL members in same build)
      /w14242 # REM: 'identifier': conversion, possible loss of data
      /w14254 # REM: 'operator': conversion from 'type1' to 'type2', possible loss of data
      /w14263 # REM: member function does not override any base class virtual member function
      /w14265 # REM: class has virtual functions, but destructor is not virtual
      /w14287 # REM: unsigned/negative constant mismatch
      /we4289 # REM: nonstandard extension: loop control variable used outside the for-loop
      /w14296 # REM: expression is always 'boolean_value'
      /w14311 # REM: pointer truncation from 'type1' to 'type2'
      /w14545 # REM: expression before comma evaluates to a function which is missing an argument list
      /w14546 # REM: function call before comma missing argument list
      /w14547 # REM: operator before comma has no effect
      /w14549 # REM: operator before comma has no effect; did you intend 'operator'?
      /w14555 # REM: expression has no effect
      /w14619 # REM: pragma warning: there is no warning number 'number'
      /w14640 # REM: enable warning on thread-unsafe static member initialization
      /w14826 # REM: conversion from 'type1' to 'type2' is sign-extended
      /w14905 # REM: wide string literal cast to 'LPSTR'
      /w14906 # REM: string literal cast to 'LPWSTR'
      /w14928 # REM: illegal copy-initialization; more than one user-defined conversion has been implicitly applied
      >
    )
  endif()

  target_link_libraries(
    "${target_name}"
    PRIVATE
    $<BUILD_INTERFACE:target_compile_options_warnings>)
endfunction()