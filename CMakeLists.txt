cmake_minimum_required(VERSION 3.16)
project(multithreaded_search LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(search_core src/search.cpp)
target_include_directories(search_core PUBLIC include)
target_link_libraries(search_core PUBLIC Threads::Threads)

add_executable(multithreaded-search src/main.cpp src/loader.cpp)
target_link_libraries(multithreaded-search PRIVATE search_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(search_tests tests/search_tests.cpp)
    target_link_libraries(search_tests PRIVATE search_core)
    foreach(case_name IN ITEMS
        empty_array empty_substring no_matches all_match different_chunks
        more_threads_than_lines single_thread single_line uneven_chunks
        empty_lines repeated_occurrences case_sensitive longer_target
        sequential_range sequential_equivalence)
        add_test(NAME ${case_name} COMMAND search_tests ${case_name})
    endforeach()
endif()
