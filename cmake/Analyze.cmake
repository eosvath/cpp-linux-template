# SPDX-License-Identifier: Apache-2.0
#
# `ninja analyze` looks at our own code without running it, with two tools that
# find different things: clang-tidy (its checks are in .clang-tidy) and cppcheck.
# It fails when either has something to say.
find_program(CLANG_TIDY clang-tidy)
find_program(CPPCHECK cppcheck)
if(NOT CLANG_TIDY OR NOT CPPCHECK)
  message(STATUS "clang-tidy or cppcheck is not installed: there will be no target \"analyze\"")
  return()
endif()
file(GLOB_RECURSE own_sources CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE own_headers CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.hpp)
set(looked_at)
foreach(source ${own_sources})
  file(RELATIVE_PATH name ${CMAKE_SOURCE_DIR} ${source})
  set(stamp ${CMAKE_BINARY_DIR}/analyzed/${name}.ok)
  get_filename_component(directory ${stamp} DIRECTORY)
  file(MAKE_DIRECTORY ${directory})
  # One command for each file, so that Ninja runs them beside each other, and
  # after a change only those that it concerns.
  add_custom_command(OUTPUT ${stamp}
    COMMAND ${CLANG_TIDY} -p ${CMAKE_BINARY_DIR} --quiet --warnings-as-errors=* ${source}
    COMMAND ${CMAKE_COMMAND} -E touch ${stamp}
    DEPENDS ${source} ${own_headers} ${CMAKE_SOURCE_DIR}/.clang-tidy
    COMMENT "clang-tidy: ${name}" VERBATIM)
  list(APPEND looked_at ${stamp})
endforeach()
# Left out: that a raw loop could be a std:: algorithm, which is a matter of taste; and that
# functions are not used, which it cannot know for a library.
set(stamp ${CMAKE_BINARY_DIR}/analyzed/cppcheck.ok)
add_custom_command(OUTPUT ${stamp}
  COMMAND ${CPPCHECK} --std=c++23 --language=c++ --enable=all --inconclusive
          --check-level=exhaustive --quiet --error-exitcode=1 --inline-suppr --library=posix
          --suppress=missingIncludeSystem --suppress=missingInclude --suppress=unusedFunction
          --suppress=useStlAlgorithm --suppress=checkersReport --suppress=unmatchedSuppression
          -I ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src
  COMMAND ${CMAKE_COMMAND} -E touch ${stamp}
  DEPENDS ${own_sources} ${own_headers}
  COMMENT "cppcheck" VERBATIM)
add_custom_target(analyze DEPENDS ${looked_at} ${stamp})
