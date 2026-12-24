cmake_minimum_required(VERSION 3.14)
project(laborator_work_4 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Интерфейсная библиотека для заголовков (в папке include)
add_library(list_lib INTERFACE)
target_include_directories(list_lib INTERFACE include)





# --- ПОДКЛЮЧЕНИЕ GOOGLE TEST ---
enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- СБОРКА ТЕСТОВ ---
add_executable(tests
    tests/test.cpp
)
target_link_libraries(tests
    PRIVATE
    list_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)