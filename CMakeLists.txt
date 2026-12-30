# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.25)
project(myproject VERSION 0.1.0 LANGUAGES CXX
        DESCRIPTION "Saves what it reads to a file, all of it or nothing")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# CMakePresets.json has a build directory for each of these.
option(MYPROJECT_WERROR "Treat warnings as errors" ON)
option(MYPROJECT_SANITIZE "Build with the address and undefined-behaviour sanitizers" OFF)
option(MYPROJECT_COVERAGE "Count which lines the tests run, with gcov; gives the target `coverage`" OFF)

include(GNUInstallDirs)

# --- Warnings and sanitizers, for our own code only -----------------------------
add_library(myproject_options INTERFACE)
target_compile_options(myproject_options INTERFACE
  -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor -Wold-style-cast
  $<$<BOOL:${MYPROJECT_WERROR}>:-Werror>)
if(MYPROJECT_SANITIZE)
  target_compile_options(myproject_options INTERFACE -fsanitize=address,undefined
                         -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
  target_link_options(myproject_options INTERFACE -fsanitize=address,undefined)
endif()
if(MYPROJECT_COVERAGE)
  # -O0: an optimised line may be folded into another, and be counted there.
  # The update must be atomic, as several threads may run the same lines.
  target_compile_options(myproject_options INTERFACE --coverage -O0 -fprofile-update=atomic)
  target_link_options(myproject_options INTERFACE --coverage)
endif()

# --- Our own code -----------------------------------------------------------------
# Every program is a library and a small main(), so that the tests can link all but main().
add_library(myproject_core STATIC src/myproject/files.cpp src/myproject/program.cpp)
target_include_directories(myproject_core PUBLIC src)
target_link_libraries(myproject_core PUBLIC myproject_options)
add_executable(myproject src/main.cpp)
target_link_libraries(myproject PRIVATE myproject_core)
install(TARGETS myproject RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# --- Tests and documentation ------------------------------------------------------
# For `ctest -T memcheck`: every test under valgrind.
set(MEMORYCHECK_COMMAND_OPTIONS "--leak-check=full --show-leak-kinds=definite,indirect,possible \
--errors-for-leak-kinds=definite,indirect,possible --track-origins=yes --track-fds=yes \
--num-callers=30 --error-exitcode=99")
set(MEMORYCHECK_SUPPRESSIONS_FILE ${CMAKE_CURRENT_SOURCE_DIR}/tests/valgrind.supp)
include(CTest)
if(BUILD_TESTING)
  find_package(CppUTest 4 REQUIRED)
  add_subdirectory(mocks)
  add_subdirectory(tests)
endif()
add_subdirectory(docs)
include(cmake/Analyze.cmake)
