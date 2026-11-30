#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "tr_dt35_pointlio::tr_dt35_pointlio__rosidl_generator_py" for configuration "Release"
set_property(TARGET tr_dt35_pointlio::tr_dt35_pointlio__rosidl_generator_py APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(tr_dt35_pointlio::tr_dt35_pointlio__rosidl_generator_py PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libtr_dt35_pointlio__rosidl_generator_py.so"
  IMPORTED_SONAME_RELEASE "libtr_dt35_pointlio__rosidl_generator_py.so"
  )

list(APPEND _IMPORT_CHECK_TARGETS tr_dt35_pointlio::tr_dt35_pointlio__rosidl_generator_py )
list(APPEND _IMPORT_CHECK_FILES_FOR_tr_dt35_pointlio::tr_dt35_pointlio__rosidl_generator_py "${_IMPORT_PREFIX}/lib/libtr_dt35_pointlio__rosidl_generator_py.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
