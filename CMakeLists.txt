cmake_minimum_required(VERSION 3.20)

project(QuickSort
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)

add_library(QuickSort INTERFACE)

target_include_directories(QuickSort INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(QuickSort INTERFACE cxx_std_20)

add_library(DynamicArrayHeaders INTERFACE)

target_include_directories(DynamicArrayHeaders INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/../DynamicArray/include"
)

target_compile_features(DynamicArrayHeaders INTERFACE cxx_std_20)

add_executable(QuickSortExample examples/main.cpp)

target_link_libraries(QuickSortExample PRIVATE
    QuickSort
    DynamicArrayHeaders
)

#add_executable(ThresholdBenchmark
#    benchmarks/ThresholdBenchmark.cpp
#)
#
#target_link_libraries(ThresholdBenchmark PRIVATE
#    QuickSort
#    DynamicArrayHeaders
#)

if(MSVC)
    target_compile_options(QuickSortExample PRIVATE
        /W4
        /permissive-
        /utf-8
    )
endif()

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()