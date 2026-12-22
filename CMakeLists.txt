cmake_minimum_required(VERSION 3.20)
project(MagicStep LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

file(GLOB BATTLE_SOURCES CONFIGURE_DEPENDS src/battle/*.cpp)
add_library(battle_lib ${BATTLE_SOURCES})
target_include_directories(battle_lib PUBLIC include)

add_executable(battle main.cpp)
target_link_libraries(battle PRIVATE battle_lib)

enable_testing()
add_executable(rules_tests tests/rules_tests.cpp)
target_link_libraries(rules_tests PRIVATE battle_lib)
add_test(NAME rules COMMAND rules_tests)
