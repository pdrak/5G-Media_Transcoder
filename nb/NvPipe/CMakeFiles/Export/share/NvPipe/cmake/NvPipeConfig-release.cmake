#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "NvPipe" for configuration "Release"
set_property(TARGET NvPipe APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(NvPipe PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libNvPipe.so.1.0.0"
  IMPORTED_SONAME_RELEASE "libNvPipe.so.1"
  )

list(APPEND _IMPORT_CHECK_TARGETS NvPipe )
list(APPEND _IMPORT_CHECK_FILES_FOR_NvPipe "${_IMPORT_PREFIX}/lib/libNvPipe.so.1.0.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
