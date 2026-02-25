cmake_minimum_required(VERSION 3.10.0)
project(
    Leonor VERSION 0.0.1 
    LANGUAGES C CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS on)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED on)
set(CMAKE_C_EXTENSIONS off)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED on)
set(CMAKE_CXX_EXTENSIONS off)

add_subdirectory(libleon-utils)
add_subdirectory(libleon-debug)
add_subdirectory(libleon-backend-linux)

add_executable(test_backend tests/test_backend.c)
target_link_libraries(test_backend PRIVATE leon-backend-linux)

add_executable(test_utils_allocator tests/test_utils_allocator.c)
target_link_libraries(test_utils_allocator PRIVATE leon-utils)

include(CTest)
enable_testing()
add_test(NAME test_backend COMMAND test_backend)
add_test(NAME test_utils_allocator COMMAND test_utils_allocator)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
