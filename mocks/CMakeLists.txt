# SPDX-License-Identifier: Apache-2.0
#
# Every Linux system call, answered by CppUMock when a test asks for it. Link a test program with
# `syscall_mocks`, and see syscall_mocks.hpp. Nothing in src/ needs to know.
if(NOT TARGET CppUTest)
  find_package(CppUTest 4 REQUIRED)
endif()

# An object library: the calls are in all the others that the program links, and a static library
# would be looked through before they are known.
add_library(syscall_mocks OBJECT syscall_mocks.cpp)
target_compile_features(syscall_mocks PUBLIC cxx_std_20)
target_include_directories(syscall_mocks PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(syscall_mocks SYSTEM PUBLIC
                           $<TARGET_PROPERTY:CppUTest,INTERFACE_INCLUDE_DIRECTORIES>)
# The linker puts `__wrap_open` in the place of `open`, and so on for all in the list.
target_link_options(syscall_mocks INTERFACE @${CMAKE_CURRENT_SOURCE_DIR}/wrapped_calls.txt)
target_link_libraries(syscall_mocks PUBLIC CppUTestExt CppUTest)
# CppUTest would redefine `new` here, which the headers of many libraries do not survive.
target_compile_definitions(syscall_mocks PUBLIC CPPUTEST_MEM_LEAK_DETECTION_DISABLED)
