cmake_minimum_required(VERSION 3.16)
project(f1_stint_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(stint_lib
    src/csv_parser.cpp
    src/stint_analyser.cpp
)
target_include_directories(stint_lib PUBLIC include)

add_executable(f1-stint-core src/main.cpp)
target_link_libraries(f1-stint-core PRIVATE stint_lib)

enable_testing()
add_executable(test_analyser tests/test_analyser.cpp)
target_link_libraries(test_analyser PRIVATE stint_lib)
add_test(NAME StintAnalyserTests COMMAND test_analyser)
set_tests_properties(StintAnalyserTests PROPERTIES WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

foreach(target stint_lib f1-stint-core test_analyser)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endforeach()
