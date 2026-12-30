# SPDX-License-Identifier: Apache-2.0
#
# unit:     what the code does, with the real system.
# syscalls: what it does when a system call fails, is interrupted, or must come before another.
# crash:    the program is killed before each of its system calls.
# mocks:    the mocks themselves, every one of them.
add_library(test_support INTERFACE)
target_include_directories(test_support INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(test_support SYSTEM INTERFACE
                           $<TARGET_PROPERTY:CppUTest,INTERFACE_INCLUDE_DIRECTORIES>)
target_link_libraries(test_support INTERFACE myproject_core CppUTest)
target_compile_definitions(test_support INTERFACE CPPUTEST_MEM_LEAK_DETECTION_DISABLED)

add_executable(unit_tests support/main.cpp unit/files_test.cpp unit/program_test.cpp)
target_link_libraries(unit_tests PRIVATE test_support)
target_compile_definitions(unit_tests PRIVATE MYPROJECT="$<TARGET_FILE:myproject>")
add_dependencies(unit_tests myproject)
# One entry for each group, so that ctest names what failed and runs them beside each other.
foreach(group Files Program)
  add_test(NAME unit.${group} COMMAND unit_tests -sg ${group} -v)
endforeach()

add_executable(syscall_tests support/main.cpp syscalls/files_test.cpp)
target_link_libraries(syscall_tests PRIVATE test_support syscall_mocks)
add_test(NAME syscalls COMMAND syscall_tests -v)

add_executable(careless crash/careless.cpp)
target_link_libraries(careless PRIVATE myproject_options)
add_executable(crash_tests support/main.cpp crash/crash_test.cpp)
target_link_libraries(crash_tests PRIVATE test_support)
target_compile_definitions(crash_tests PRIVATE MYPROJECT="$<TARGET_FILE:myproject>"
                                               CARELESS="$<TARGET_FILE:careless>")
add_dependencies(crash_tests myproject careless)
add_test(NAME crash COMMAND crash_tests -v)

add_executable(mock_tests support/main.cpp mocks/mocks_test.cpp mocks/functions_test.cpp
                          mocks/syscalls_test.cpp)
target_link_libraries(mock_tests PRIVATE myproject_options syscall_mocks)
add_test(NAME mocks COMMAND mock_tests)
find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
  add_test(NAME mocks.up_to_date
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/make_syscall_mocks.py --check)
endif()
# Leaks cannot be looked for in a program that is being traced.
set_tests_properties(crash PROPERTIES ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0")

# How much of src/ the tests run, by gcov and gcovr:
#   cmake --preset coverage && cmake --build --preset coverage --target coverage
# Without the crash test, as one who is killed cannot write down what it ran.
# It fails below the shares given here. The pages are in build-coverage/coverage.
#
# Branches: gcov sees one at every call that might throw, into clean-up code
# that no source line shows. Those are left out; the ones a programmer wrote are not.
if(MYPROJECT_COVERAGE)
  find_program(GCOVR gcovr REQUIRED)
  set(coverage_pages ${CMAKE_BINARY_DIR}/coverage)
  add_custom_target(coverage
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.gcda" -delete
    COMMAND ${CMAKE_COMMAND} -E make_directory ${coverage_pages}
    COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure -E crash
    COMMAND ${GCOVR} --root ${CMAKE_SOURCE_DIR} --object-directory ${CMAKE_BINARY_DIR}
            --filter "${CMAKE_SOURCE_DIR}/src/" --exclude-throw-branches
            --exclude-unreachable-branches --print-summary
            --txt ${coverage_pages}/coverage.txt
            --html-details ${coverage_pages}/index.html --html-title "${PROJECT_NAME}"
            --fail-under-line 90 --fail-under-branch 80 --fail-under-function 100
            ${CMAKE_BINARY_DIR}
    DEPENDS unit_tests syscall_tests mock_tests myproject
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR} USES_TERMINAL VERBATIM)
endif()
