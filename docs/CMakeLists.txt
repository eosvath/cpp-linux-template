# SPDX-License-Identifier: Apache-2.0
#
# `ninja docs` writes the reference to docs/html in the build directory. It is
# no part of the usual build, as it needs doxygen and nobody needs it to run.
find_package(Doxygen OPTIONAL_COMPONENTS dot)
if(NOT DOXYGEN_FOUND)
  message(STATUS "Doxygen is not installed: there will be no target \"docs\"")
  return()
endif()
if(TARGET Doxygen::dot)
  set(MYPROJECT_HAVE_DOT YES)
else()
  set(MYPROJECT_HAVE_DOT NO)
endif()
configure_file(Doxyfile.in Doxyfile @ONLY)
add_custom_target(docs
  COMMAND Doxygen::doxygen ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  COMMENT "Reference: ${CMAKE_CURRENT_BINARY_DIR}/html/index.html")
