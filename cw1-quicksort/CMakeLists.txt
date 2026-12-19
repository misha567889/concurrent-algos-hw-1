# я честно признаюсь что не умею в CMakeLists и этот файл мне написал гпт
cmake_minimum_required(VERSION 3.14)
project(concurrent_algos LANGUAGES CXX)

add_subdirectory(../parlaylib parlaylib EXCLUDE_FROM_ALL)

add_library(quicksort STATIC quicksort.cpp)
target_link_libraries(quicksort PUBLIC parlay)

file(GLOB programs CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(REMOVE_ITEM programs "${CMAKE_CURRENT_SOURCE_DIR}/quicksort.cpp")

foreach(source IN LISTS programs)
    get_filename_component(name "${source}" NAME_WLE)
    add_executable(${name} "${source}")
    target_link_libraries(${name} PRIVATE quicksort)
endforeach()
