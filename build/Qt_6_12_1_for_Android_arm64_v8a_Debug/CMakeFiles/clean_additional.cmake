# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/appControllerHandler_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/appControllerHandler_autogen.dir/ParseCache.txt"
  "appControllerHandler_autogen"
  )
endif()
