cmake_minimum_required(VERSION 3.10)
project(FiguresProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск Google Test
find_package(GTest REQUIRED)

include_directories(include)

# Основная программа
add_executable(main src/main.cpp)

# Тесты
add_executable(tests tests/tests.cpp)
target_link_libraries(tests GTest::GTest GTest::Main)